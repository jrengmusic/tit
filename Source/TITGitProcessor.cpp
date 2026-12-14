#include "TITGitProcessor.h"
#include "ConfigModel.h"
#include <future>

static constexpr int nullTerminatorBytes { 1 };

jam::String TITGitProcessor::formatText (std::string_view pattern, std::initializer_list<std::string_view> args)
{
    static constexpr std::string_view placeholder { "%s" };
    jam::String result;
    result.reserve (pattern.size());
    size_t offset { 0 };

    for (const auto arg : args)
    {
        if (const auto pos { pattern.find (placeholder, offset) }; pos != std::string_view::npos)
        {
            result.append (pattern.substr (offset, pos - offset));
            result.append (arg);
            offset = pos + placeholder.size();
        }
    }

    result.append (pattern.substr (offset));
    return result;
}

static jam::String getLineAt (const jam::Strings& lines, int index)
{
    return index >= 0 and index < lines.size() ? lines.at (index).trim() : jam::String {};
}

TITGitProcessor::TITGitProcessor()
    : console (*TITModel::getInstance(), Id::console)
    , patch (*TITModel::getInstance(), Id::patch)
    , versions { { { *TITModel::getInstance(), Id::base }, { *TITModel::getInstance(), Id::ours }, { *TITModel::getInstance(), Id::theirs } } }
    , model (*TITModel::getInstance())
{
    records.prepare (recordsCapacity);
    registerFeedCompletion();
}

TITGitProcessor::~TITGitProcessor()
{
    fetchPool.removeAllJobs (true, shutdownTimeoutMs);
    pool.removeAllJobs (true, shutdownTimeoutMs);
    cancelPendingUpdate();
}

void TITGitProcessor::handleAsyncUpdate()
{
    setRecords();
}

void TITGitProcessor::prepare()
{
    records.prepare (recordsCapacity);
    console.prepare();

    directoryAttachment.emplace (model.getParameters(), titTag, Id::directory, [this] (const jam::PropertyValue&) { addJob(); });
}

void TITGitProcessor::run (const jam::Strings& commandLines, const jam::Strings& fallbackCommandLines)
{
    pendingCommandLines = commandLines;
    pendingFallbackCommandLines = fallbackCommandLines;
    activeCommandLine = jam::ConsoleView::noCommandLine;
    console.clearHistory();
    model.storeValue (titTag, Id::exitCode, 0);
    model.storeValue (titTag, Id::isRunning, 1);
    model.flush();
    runNextCommandLine();
}

void TITGitProcessor::update()
{
    const auto generation { directoryGeneration.load (std::memory_order_acquire) };

    model.storeValue (titTag, Id::isUpdating, 1);
    model.flush();
    fetchPool.addJob ([this, generation, directory = juce::File { jam::PropertyConvert::toString (model.getProperties().getProperty (Id::directory)).toJuceString() }]
    {
        const auto hasRemote { getOutput (directory, jam::ChildProcess::getArguments (text::Git::remote)).value_or (jam::String {}).isNotEmpty() };
        const auto isReachable { not hasRemote or getOutput (directory, jam::ChildProcess::getArguments (text::Git::fetchQuiet)).has_value() ? 1 : 0 };

        if (directoryGeneration.load (std::memory_order_acquire) == generation)
        {
            model.storeValue (titTag, Id::isRemoteReachable, isReachable);
            pool.addJob ([this, generation, directory]
            {
                if (directoryGeneration.load (std::memory_order_acquire) == generation)
                {
                    if (directory.getChildFile (files::gitDirectory.toString().toJuceString()).exists())
                        setRepositoryGit (directory);

                    model.storeValue (titTag, Id::isUpdating, 0);
                }
            });
        }
    });
}

void TITGitProcessor::setShellExit()
{
    if (model.getParameters().load<int> (titTag, Id::isRunning) != 0)
    {
        const auto exitCode { console.close() };

        model.storeValue (titTag, Id::exitCode, exitCode);

        if (activeCommandLine >= 0)
        {
            console.setCommandStatus (activeCommandLine, static_cast<int> (exitCode == 0 ? jam::ConsoleView::CommandStatus::succeeded
                                                                                         : jam::ConsoleView::CommandStatus::failed));
            activeCommandLine = jam::ConsoleView::noCommandLine;
        }

        if (exitCode != 0)
            pendingCommandLines = std::exchange (pendingFallbackCommandLines, {});

        runNextCommandLine();
    }
}

static constexpr std::string_view consoleLineBreak { Chars::carriageReturnNewline };

void TITGitProcessor::runNextCommandLine()
{
    if (pendingCommandLines.isEmpty())
    {
        const auto exitCode { model.getParameters().load<int> (titTag, Id::exitCode) };
        const auto finishText { exitCode == 0
                                    ? jam::String { text::Footer::consoleDone }
                                    : formatText (text::Footer::consoleFailed, { jam::String { exitCode } }) };
        const auto finishLine { jam::String { consoleLineBreak } + finishText + consoleLineBreak };

        console.addOutput (finishLine);
        model.storeValue (titTag, Id::message, "", 0);
        model.storeValue (titTag, Id::isRunning, 0);
        addJob();
    }
    else
    {
        const auto commandLine { pendingCommandLines.at (0) };
        const auto echoLine { jam::String { jam::ConsoleDocument::promptPrefix } + commandLine + consoleLineBreak };

        pendingCommandLines.remove (0);
        activeCommandLine = console.addOutput (echoLine);
        console.setCommandStatus (activeCommandLine, static_cast<int> (jam::ConsoleView::CommandStatus::running));
        model.storeValue (titTag, Id::message, commandLine.c_str(), commandLine.length());
        console.run (commandLine, jam::PropertyConvert::toString (model.getProperties().getProperty (Id::directory)));
    }
}

void TITGitProcessor::cancel()
{
    pendingCommandLines.clear();
    pendingFallbackCommandLines.clear();
    console.close();

    if (activeCommandLine >= 0)
    {
        console.setCommandStatus (activeCommandLine, static_cast<int> (jam::ConsoleView::CommandStatus::failed));
        activeCommandLine = jam::ConsoleView::noCommandLine;
    }

    const auto abortLine { jam::String { consoleLineBreak } + text::Footer::consoleAborted + consoleLineBreak };
    const std::string_view abortedText { text::Footer::aborted };

    console.addOutput (abortLine);
    model.storeValue (titTag, Id::isRunning, 0);
    model.storeValue (titTag, Id::message, abortedText.data(), static_cast<int> (abortedText.size()));
    model.flush();
}

void TITGitProcessor::setCommitMessage (std::string_view message)
{
    juce::File { jam::PropertyConvert::toString (model.getProperties().getProperty (Id::directory)).toJuceString() }.getChildFile (files::gitDirectory.toString().toJuceString()).getChildFile (files::commitMessage.toString().toJuceString()).replaceWithText (jam::String { message }.toJuceString(), false, false, lineEnding);
}

jam::String TITGitProcessor::getHeadCommitMessage() const
{
    const juce::File directory { jam::PropertyConvert::toString (model.getProperties().getProperty (Id::directory)).toJuceString() };

    return getOutputText (directory, jam::ChildProcess::getArguments (text::Git::headCommitMessage)).trimEnd();
}

void TITGitProcessor::addJob()
{
    directoryGeneration.fetch_add (1, std::memory_order_acq_rel);
    model.storeValue (titTag, Id::isCacheReady, 0);
    model.storeValue (jam::Identifier::toType (Id::history), Id::numCommits, 0);
    const auto generation { directoryGeneration.load (std::memory_order_acquire) };
    pool.addJob ([this, generation, directory = juce::File { jam::PropertyConvert::toString (model.getProperties().getProperty (Id::directory)).toJuceString() }, count = jam::PropertyConvert::toString (ConfigModel::getInstance()->getPreference (Id::historyCount))]
    {
        const bool hasGitDirectory { directory.getChildFile (files::gitDirectory.toString().toJuceString()).exists() };
        auto historyFuture { std::async (std::launch::async, [this, directory, count, hasGitDirectory]
        {
            return hasGitDirectory ? getHistoryText (directory, count) : jam::String {};
        }) };

        setGit (directory);

        const auto historyText { historyFuture.get() };

        if (directoryGeneration.load (std::memory_order_acquire) == generation)
        {
            if (model.getParameters().load<int> (gitTag, Id::operation) != map::Operation::notRepo)
            {
                if (model.getParameters().load<int> (gitTag, Id::workingTree) == map::WorkingTree::dirty)
                    addUnsavedChanges (directory);

                addCommits (historyText, {}, text::Git::showPatch, {});
            }

            addRecord (recordLevel, jam::Identifier::toType (Id::history), {});
        }
    });
}

jam::String TITGitProcessor::getHistoryText (const juce::File& directory, std::string_view count)
{
    const auto recordSeparator { getSeparator (text::Git::recordSeparator) };
    int numCommits { 0 };

    [[maybe_unused]] auto [exitCode, output] { getResult (directory, getArguments (text::Git::historyLog, count), [this, recordSeparator, &numCommits] (std::string_view chunk)
    {
        numCommits += static_cast<int> (std::count (chunk.begin(), chunk.end(), recordSeparator));
        model.storeValue (jam::Identifier::toType (Id::history), Id::numCommits, numCommits);
    }) };

    return output;
}

void TITGitProcessor::read (std::string_view commandLine, std::string_view argument, std::string_view path)
{
    pool.addJob ([this, commandLine = jam::String { commandLine }, argument = jam::String { argument }, path = jam::String { path }, directory = juce::File { jam::PropertyConvert::toString (model.getProperties().getProperty (Id::directory)).toJuceString() }]
    {
        const auto space { jam::String::charToString (Chars::space) };

        addCommits (getOutputText (directory, getArguments (commandLine, argument)), {},
                    path.isEmpty() ? jam::String { text::Git::showPatch } : jam::String { text::Git::functionPatch } + space + argument.quoted(), path);
        addRecord (recordLevel, jam::Identifier::toType (Id::reading), {});
    });
}

void TITGitProcessor::readIncomingOutgoing (std::string_view upstream)
{
    pool.addJob ([this, upstream = jam::String { upstream }, directory = juce::File { jam::PropertyConvert::toString (model.getProperties().getProperty (Id::directory)).toJuceString() }]
    {
        const auto space { jam::String::charToString (Chars::space) };

        addCommits (getOutputText (directory, getArguments (text::Git::rangeLog, jam::String { text::Git::incomingPrefix } + upstream)), jam::String { text::Header::behindMark } + space, text::Git::showPatch, {});
        addCommits (getOutputText (directory, getArguments (text::Git::rangeLog, upstream + text::Git::outgoingSuffix)), jam::String { text::Header::aheadMark } + space, text::Git::showPatch, {});
        addRecord (recordLevel, jam::Identifier::toType (Id::reading), {});
    });
}

void TITGitProcessor::readConflicts (const jam::Strings& labels)
{
    pool.addJob ([this, labels, directory = juce::File { jam::PropertyConvert::toString (model.getProperties().getProperty (Id::directory)).toJuceString() }]
    {
        for (const auto record : jam::Strings::fromLines (getOutput (directory, jam::ChildProcess::getArguments (text::Git::status)).value_or (jam::String {})))
            if (record.startsWith (text::Git::unmergedRecordTypes))
                addConflictFile (record, labels);

        addRecord (recordLevel, jam::Identifier::toType (Id::conflict), {});
    });
}

void TITGitProcessor::readBranches()
{
    pool.addJob ([this, directory = juce::File { jam::PropertyConvert::toString (model.getProperties().getProperty (Id::directory)).toJuceString() }]
    {
        const auto tab { jam::String::charToString (Chars::tab) };
        const auto base { getOutput (directory, jam::ChildProcess::getArguments (text::Git::mergeBase)).value_or (jam::String {}) };
        const auto lines { jam::Strings::fromLines (getOutput (directory, jam::ChildProcess::getArguments (text::Git::branches)).value_or (jam::String {})) };
        jam::Strings otherLines;

        for (int index { 0 }; index < lines.size(); ++index)
        {
            const auto line { lines.at (index) };

            if (getLineAt (jam::Strings::fromTokens (line, tab, {}), currentField).isNotEmpty())
                addBranch (directory, line, base);
            else
                otherLines.add (line);
        }

        for (int index { 0 }; index < otherLines.size(); ++index)
            addBranch (directory, otherLines.at (index), base);

        addRecord (recordLevel, jam::Identifier::toType (Id::branches), {});
    });
}

void TITGitProcessor::readRebase (std::string_view range)
{
    pool.addJob ([this, range = jam::String { range }, directory = juce::File { jam::PropertyConvert::toString (model.getProperties().getProperty (Id::directory)).toJuceString() }]
    {
        const auto output { getOutputText (directory, getArguments (text::Git::rebaseLog, range)) };

        for (const auto record : getRecords (output))
        {
            const auto fields { getFields (record) };

            addRecord (recordLevel, jam::Identifier::toType (Id::commit),
                       { { Id::id, fields.at (hashField) },
                         { Id::shortHash, getShortHash (fields.getView (hashField)) },
                         { Id::value, fields.at (valueField) },
                         { Id::attribute, jam::String { text::Rebase::pick } },
                         { Id::text, fields.at (messageField) } });
        }

        addRecord (recordLevel, jam::Identifier::toType (Id::rebase), {});
    });
}

void TITGitProcessor::readVersions (const jam::Strings& patchLines)
{
    for (size_t index { 0 }; index < versions.size(); ++index)
    {
        versions.at (index).clearHistory();

        if (not patchLines.getView (static_cast<int> (index)).empty())
            versions.at (index).run (patchLines.getView (static_cast<int> (index)), jam::PropertyConvert::toString (model.getProperties().getProperty (Id::directory)));
    }
}

void TITGitProcessor::setRecords()
{
    jam::Strings names;
    bool hasMoreRecords { false };

    records.applyPendingData ([this, &names, &hasMoreRecords] (const char* data, int size)
    {
        const char* const end { data + size };
        const char* cursor { data };
        const char* consumedEnd { data };
        int recordsProcessed { 0 };

        while (cursor < end)
        {
            const char* const terminator { std::find (cursor, end, static_cast<char> (Chars::nullCharacter)) };

            assert (terminator != end and "TITGitProcessor::setRecords: every record ends with a null terminator");

            const jam::String name { cursor, static_cast<size_t> (terminator - cursor) };
            const auto isRowName { names.size() >= firstRowName and (names.size() - firstRowName) % namesPerRow == 0 };

            cursor = terminator + nullTerminatorBytes;

            if (isRowName and name.isEmpty())
            {
                const auto record { getRecord (names) };

                const jam::Identifier recordType { record.getType() };
                if (feedCompletion.contains (recordType))
                {
                    if (record.getNumProperties() > 0)
                        pendingRecords.appendChild (record, nullptr);

                    feedCompletion.get (recordType);
                }
                else if (names.at (levelName).getIntValue() == childLevel)
                {
                    pendingRecords.getChild (pendingRecords.getNumChildren() - 1).appendChild (record, nullptr);
                }
                else
                {
                    pendingRecords.appendChild (record, nullptr);
                }

                names.clear();
                consumedEnd = cursor;
                ++recordsProcessed;

                if (recordsProcessed >= maxRecordsPerTick and cursor < end)
                {
                    hasMoreRecords = true;
                    break;
                }
            }
            else
            {
                names.add (name);
            }
        }

        return static_cast<int> (consumedEnd - data);
    });

    if (hasMoreRecords)
        triggerAsyncUpdate();
}

void TITGitProcessor::registerFeedCompletion()
{
    for (const auto& type : { Id::reading, Id::conflict, Id::branches, Id::rebase, Id::allFiles })
        feedCompletion.add (jam::Identifier::toType (type), [this] (const jam::Identifier& id)
        {
            setChildren (model.getProperties().getChildWithName (id), pendingRecords);
        });

    feedCompletion.add (jam::Identifier::toType (Id::history), [this] (const jam::Identifier& id)
    {
        setChildren (model.getProperties().getChildWithName (id), pendingRecords);
        model.storeValue (titTag, Id::isCacheReady, 1);
        model.flush();
    });

    feedCompletion.add (jam::Identifier::toType (Id::metadataStub), [this] (const jam::Identifier&)
    {
        if (pendingRecords.getNumChildren() > 0)
        {
            const auto record { pendingRecords.getChild (0) };
            auto stub { model.getProperties().getChildWithName (jam::Identifier::toType (Id::metadataStub)) };

            pendingRecords.removeAllChildren (nullptr);
            stub.setProperty (Id::badge, record.getProperty (Id::badge), nullptr);
            stub.setProperty (Id::path, record.getProperty (Id::path), nullptr);
            stub.setProperty (Id::fileType, record.getProperty (Id::fileType), nullptr);
            stub.setProperty (Id::sizeInfo, record.getProperty (Id::sizeInfo), nullptr);
            stub.setProperty (Id::isActive, true, nullptr);
            patch.clearHistory();
        }
    });

    feedCompletion.add (jam::Identifier::toType (Id::splitPreviewText), [this] (const jam::Identifier&)
    {
        if (pendingRecords.getNumChildren() > 0)
        {
            const auto text { jam::PropertyConvert::toString (pendingRecords.getChild (0).getProperty (Id::text)) };

            pendingRecords.removeAllChildren (nullptr);
            model.getProperties().getChildWithName (jam::Identifier::toType (Id::metadataStub)).setProperty (Id::isActive, false, nullptr);
            model.getProperties().setProperty (Id::splitPreviewText, text, nullptr);
        }
    });

    feedCompletion.add (jam::Identifier::toType (Id::previewCommand), [this] (const jam::Identifier&)
    {
        if (pendingRecords.getNumChildren() > 0)
        {
            const jam::String cmd { jam::PropertyConvert::toString (pendingRecords.getChild (0).getProperty (Id::command)) };

            pendingRecords.removeAllChildren (nullptr);
            model.getProperties().getChildWithName (jam::Identifier::toType (Id::metadataStub)).setProperty (Id::isActive, false, nullptr);
            model.getProperties().setProperty (Id::splitPreviewText, jam::String {}, nullptr);
            patch.clearHistory();
            patch.run (cmd, jam::PropertyConvert::toString (model.getProperties().getProperty (Id::directory)));
        }
    });

    feedCompletion.add (jam::Identifier::toType (Id::commitFiles), [this] (const jam::Identifier&)
    {
        if (pendingRecords.getNumChildren() > 0)
        {
            auto loaded { pendingRecords.getChild (0) };
            const jam::String hash { jam::PropertyConvert::toString (loaded.getProperty (Id::id)) };

            pendingRecords.removeAllChildren (nullptr);

            for (const auto& sourceId : { Id::history, Id::reading })
            {
                auto source { model.getProperties().getChildWithName (jam::Identifier::toType (sourceId)) };

                for (int index { 0 }; index < source.getNumChildren(); ++index)
                {
                    auto commit { source.getChild (index) };

                    if (jam::String { jam::PropertyConvert::toString (commit.getProperty (Id::id)) }.compare (hash) == 0)
                    {
                        commit.removeAllChildren (nullptr);

                        for (int childIndex { 0 }; childIndex < loaded.getNumChildren(); ++childIndex)
                            commit.appendChild (loaded.getChild (childIndex).createCopy(), nullptr);

                        commit.setProperty (Id::filesChanged, loaded.getProperty (Id::filesChanged), nullptr);
                        commit.setProperty (Id::insertions, loaded.getProperty (Id::insertions), nullptr);
                        commit.setProperty (Id::deletions, loaded.getProperty (Id::deletions), nullptr);
                        commit.setProperty (Id::isLoaded, 1, nullptr);
                        commit.setProperty (Id::selectedIndex, 0, nullptr);
                        source.sendPropertyChangeMessage (Id::selectedIndex);
                    }
                }
            }
        }
    });
}

void TITGitProcessor::setChildren (jam::Properties target, jam::Properties source)
{
    target.removeAllChildren (nullptr);

    while (source.getNumChildren() > 0)
    {
        const auto child { source.getChild (0) };

        source.removeChild (0, nullptr);
        target.appendChild (child, nullptr);
    }

    target.setProperty (Id::selectedIndex, 0, nullptr);
    target.sendPropertyChangeMessage (Id::selectedIndex);
}

void TITGitProcessor::addRecord (int level, const jam::Identifier& type, std::initializer_list<std::pair<jam::Identifier, jam::PropertyValue>> rows)
{
    const auto levelText { jam::String { level } };
    int numBytes { static_cast<int> (levelText.size() + type.toString().size()) + (namesPerRow + 1) * nullTerminatorBytes };

    for (const auto& [name, value] : rows)
        numBytes += static_cast<int> (name.toString().size() + jam::PropertyConvert::toString (value).size()) + namesPerRow * nullTerminatorBytes;

    assert (numBytes <= records.getFreeSpace() and "TITGitProcessor::addRecord: the record fits the free space of the records buffer");

    if (numBytes <= records.getFreeSpace())
    {
        records.writeString (levelText.toJuceString());
        records.writeString (type.toString().toJuceString());
        for (const auto& [name, value] : rows)
        {
            records.writeString (name.toString().toJuceString());
            records.writeString (jam::PropertyConvert::toString (value).toJuceString());
        }

        records.writeString ({});

        if (feedCompletion.contains (type))
            flushRecords();
    }
}

void TITGitProcessor::flushRecords()
{
    records.flush();
    model.storeValue (titTag, Id::numRecords, model.getParameters().load<int> (titTag, Id::numRecords) + 1);
}

void TITGitProcessor::addUnsavedChanges (const juce::File& directory)
{
    const auto emptyFile { directory.getChildFile (files::gitDirectory.toString().toJuceString()).getChildFile (files::emptyFile.toString().toJuceString()) };
    auto untrackedFuture { std::async (std::launch::async, [directory]
    {
        return jam::Strings::fromLines (getOutputText (directory, jam::ChildProcess::getArguments (text::Git::untrackedFiles)).trim());
    }) };
    auto entries { getFileEntries (getOutputText (directory, jam::ChildProcess::getArguments (text::Git::changesCounts))) };
    const auto untracked { untrackedFuture.get() };

    emptyFile.create();

    for (const auto path : untracked)
    {
        if (path.isNotEmpty())
            entries.push_back ({ jam::String { text::Git::statusAdded }, path, {}, jam::String { text::Reading::addedMark }, "0", false });
    }

    if (not entries.empty())
    {
        const auto [insertions, deletions] { getDiffTotals (entries) };

        addRecord (recordLevel, jam::Identifier::toType (Id::commit),
                   { { Id::id, jam::String {} },
                     { Id::shortHash, jam::String { text::Reading::unsavedBadge } },
                     { Id::parents, jam::String {} },
                     { Id::author, jam::String {} },
                     { Id::email, jam::String {} },
                     { Id::isoDate, jam::String {} },
                     { Id::relativeDate, jam::String { "now" } },
                     { Id::refs, jam::String {} },
                     { Id::subject, jam::String { text::Reading::unsavedChanges } },
                     { Id::body, jam::String {} },
                     { Id::hasBody, 0 },
                     { Id::filesChanged, static_cast<int> (entries.size()) },
                     { Id::insertions, insertions },
                     { Id::deletions, deletions },
                     { Id::isUnsaved, 1 },
                     { Id::attribute, jam::String { "now" } },
                     { Id::value, jam::String { text::Reading::unsavedChanges } },
                     { Id::patch, jam::String { text::Git::changes } },
                     { Id::selectedIndex, 0 } });
        addFileEntries (entries, text::Git::changes);
    }
}

void TITGitProcessor::addCommits (std::string_view output, std::string_view attributePrefix, std::string_view patchLine, std::string_view path)
{
    const auto space { jam::String::charToString (Chars::space) };

    for (const auto record : getRecords (output))
    {
        const auto fields { getFields (record) };

        if (fields.size() >= numCommitFields)
        {
            const auto commitLine { jam::String { patchLine } + space + fields.getView (hashField) };
            const auto entries { path.empty() ? getFileEntries (getBody (record)) : std::vector<FileEntry> {} };
            const auto [insertions, deletions] { getDiffTotals (entries) };
            const auto bodyText { fields.at (bodyField).trim() };
            const jam::String formattedDate { juce::Time::fromISO8601 (fields.at (dateField).toJuceString()).formatted (text::Reading::dateFormat) };

            addRecord (recordLevel, jam::Identifier::toType (Id::commit),
                       { { Id::id, fields.at (hashField) },
                         { Id::shortHash, fields.at (shortHashLogField) },
                         { Id::parents, fields.at (parentsField) },
                         { Id::author, fields.at (authorLogField) },
                         { Id::email, fields.at (emailField) },
                         { Id::isoDate, fields.at (dateField) },
                         { Id::relativeDate, fields.at (relativeDateField) },
                         { Id::refs, fields.at (refsField) },
                         { Id::subject, fields.at (subjectLogField) },
                         { Id::body, bodyText },
                         { Id::hasBody, bodyText.isNotEmpty() ? 1 : 0 },
                         { Id::filesChanged, static_cast<int> (entries.size()) },
                         { Id::insertions, insertions },
                         { Id::deletions, deletions },
                         { Id::isUnsaved, 0 },
                         { Id::attribute, jam::String { attributePrefix } + formattedDate },
                         { Id::value, (fields.at (shortHashLogField) + space + fields.getView (subjectLogField)) },
                         { Id::patch, commitLine },
                         { Id::selectedIndex, 0 } });

            if (path.empty())
                addFileEntries (entries, commitLine);
            else
                addRecord (childLevel, jam::Identifier::toType (Id::file),
                           { { Id::id, jam::String { path } }, { Id::value, jam::String { path } }, { Id::status, jam::String { text::Git::statusModified } }, { Id::patch, commitLine } });
        }
    }
}

void TITGitProcessor::addFiles (std::string_view counts, std::string_view patchLine)
{
    addFileEntries (getFileEntries (counts), patchLine);
}

std::pair<int, int> TITGitProcessor::getDiffTotals (const std::vector<FileEntry>& entries)
{
    int insertions { 0 };
    int deletions { 0 };

    for (const auto& entry : entries)
    {
        insertions += entry.added.getIntValue();
        deletions += entry.deleted.getIntValue();
    }

    return { insertions, deletions };
}

void TITGitProcessor::addFileEntries (const std::vector<FileEntry>& entries, std::string_view patchLine)
{
    const auto space { jam::String::charToString (Chars::space) };

    for (const auto& entry : entries)
    {
        const auto stats { entry.isBinary ? jam::String { text::Reading::binaryFileBadge }
                                          : jam::String { text::Reading::addedMark } + entry.added + space + text::Reading::deletedMark + entry.deleted };

        addRecord (childLevel, jam::Identifier::toType (Id::file),
                   { { Id::id, entry.path },
                     { Id::value, entry.path },
                     { Id::status, entry.status },
                     { Id::oldPath, entry.oldPath },
                     { Id::added, entry.added },
                     { Id::deleted, entry.deleted },
                     { Id::isBinary, entry.isBinary ? 1 : 0 },
                     { Id::attribute, stats },
                     { Id::patch, jam::Strings { patchLine, text::Git::pathOption, entry.path.quoted() }.joinIntoString (space) } });
    }
}

std::vector<TITGitProcessor::FileEntry> TITGitProcessor::getFileEntries (std::string_view body)
{
    static constexpr int statusMetaIndex { 4 };
    static constexpr char binaryCountMarker[] { static_cast<char> (Chars::dash), '\0' };
    static constexpr char zeroCount[] { static_cast<char> (Chars::zero), '\0' };
    static constexpr const char* renameArrow { " => " };
    static constexpr int renameArrowLength { static_cast<int> (std::string_view { renameArrow }.size()) };
    std::vector<FileEntry> entries;
    jam::HashMap<jam::String, size_t> indexByPath;
    const auto tab { jam::String::charToString (Chars::tab) };

    for (const auto line : jam::Strings::fromLines (jam::String { body }.trim()))
    {
        if (line.startsWith (Chars::colon))
        {
            const auto parts { jam::Strings::fromTokens (line, tab, {}) };

            if (parts.size() >= 2)
            {
                const auto meta { jam::Strings::fromTokens (parts.getView (0), false) };
                const auto rawStatus { meta.size() > statusMetaIndex ? meta.at (statusMetaIndex) : jam::String { text::Git::statusModified } };
                const auto status { rawStatus.substring (0, 1) };
                const auto isRename { status.compare (text::Git::statusRenamed) == 0 and parts.size() >= 3 };
                const auto filePath { isRename ? parts.at (2) : parts.at (1) };
                const auto oldFilePath { isRename ? parts.at (1) : jam::String {} };

                indexByPath[filePath] = entries.size();
                entries.push_back ({ status, filePath, oldFilePath, zeroCount, zeroCount, false });
            }
        }
        else
        {
            const auto fields { jam::Strings::fromTokens (line, tab, {}) };

            if (fields.size() == numCountFields)
            {
                const auto isBin { fields.at (addedField).compare (binaryCountMarker) == 0 and fields.at (deletedField).compare (binaryCountMarker) == 0 };
                auto filePath { fields.at (pathField) };
                const auto arrowIdx { filePath.indexOf (renameArrow) };

                if (arrowIdx >= 0)
                {
                    const auto braceOpen { filePath.indexOf (Chars::openBrace) };
                    const auto braceClose { filePath.indexOf (Chars::closeBrace) };

                    if (braceOpen >= 0 and braceClose > braceOpen)
                        filePath = filePath.substring (0, static_cast<size_t> (braceOpen)) + filePath.substring (static_cast<size_t> (arrowIdx + renameArrowLength), static_cast<size_t> (braceClose)) + filePath.substring (static_cast<size_t> (braceClose + 1));
                    else
                        filePath = filePath.substring (static_cast<size_t> (arrowIdx + renameArrowLength));
                }

                if (const auto existingEntry { indexByPath.find (filePath) }; existingEntry != indexByPath.end())
                {
                    const auto& [matchedPath, entryIndex] { *existingEntry };

                    entries.at (entryIndex).added = isBin ? zeroCount : fields.at (addedField);
                    entries.at (entryIndex).deleted = isBin ? zeroCount : fields.at (deletedField);
                    entries.at (entryIndex).isBinary = isBin;
                }
                else
                {
                    indexByPath[filePath] = entries.size();
                    entries.push_back ({ text::Git::statusModified, filePath, {}, isBin ? zeroCount : fields.at (addedField), isBin ? zeroCount : fields.at (deletedField), isBin });
                }
            }
        }
    }

    return entries;
}

void TITGitProcessor::readCommitFiles (std::string_view hash)
{
    if (not hash.empty())
    {
        pool.addJob ([this, hash = jam::String { hash }, directory = juce::File { jam::PropertyConvert::toString (model.getProperties().getProperty (Id::directory)).toJuceString() }]
        {
            const auto space { jam::String::charToString (Chars::space) };
            const auto entries { getFileEntries (getOutputText (directory, getArguments (text::Git::commitFiles, hash))) };
            const auto [insertions, deletions] { getDiffTotals (entries) };
            const auto commitLine { jam::String { text::Git::showPatch } + space + hash };

            addRecord (recordLevel, jam::Identifier::toType (Id::commit),
                       { { Id::id, hash },
                         { Id::filesChanged, static_cast<int> (entries.size()) },
                         { Id::insertions, insertions },
                         { Id::deletions, deletions } });
            addFileEntries (entries, commitLine);
            addRecord (recordLevel, jam::Identifier::toType (Id::commitFiles), {});
        });
    }
}

void TITGitProcessor::readAllFiles (std::string_view rev)
{
    pool.addJob ([this, rev = jam::String { rev }, directory = juce::File { jam::PropertyConvert::toString (model.getProperties().getProperty (Id::directory)).toJuceString() }]
    {
        const auto target { rev.isEmpty() ? jam::String { text::Git::headName } : rev };
        const auto output { getOutputText (directory, getArguments (text::Git::lsTree, target)) };

        for (const auto path : jam::Strings::fromLines (output.trim()))
        {
            if (path.isNotEmpty())
                addRecord (recordLevel, jam::Identifier::toType (Id::file),
                           { { Id::id, path }, { Id::value, path }, { Id::status, jam::String {} } });
        }

        addRecord (recordLevel, jam::Identifier::toType (Id::allFiles), {});
    });
}

void TITGitProcessor::readFileHistory (std::string_view path)
{
    pool.addJob ([this, path = jam::String { path }, count = jam::PropertyConvert::toString (ConfigModel::getInstance()->getPreference (Id::historyCount)), directory = juce::File { jam::PropertyConvert::toString (model.getProperties().getProperty (Id::directory)).toJuceString() }]
    {
        auto args { getArguments (text::Git::fileHistoryLog, count) };

        args.add (text::Git::pathOption);
        args.add (path);
        addCommits (getOutputText (directory, args), {}, text::Git::showPatch, {});
        addRecord (recordLevel, jam::Identifier::toType (Id::reading), {});
    });
}

void TITGitProcessor::readCompare (std::string_view hash, bool isDirty)
{
    pool.addJob ([this, hash = jam::String { hash }, isDirty, directory = juce::File { jam::PropertyConvert::toString (model.getProperties().getProperty (Id::directory)).toJuceString() }]
    {
        const auto space { jam::String::charToString (Chars::space) };
        auto args { getArguments (text::Git::compareCounts, hash) };

        if (not isDirty)
            args.add (text::Git::headName);

        const auto entries { getFileEntries (getOutputText (directory, args)) };
        const auto [insertions, deletions] { getDiffTotals (entries) };
        const auto diffBase { isDirty ? jam::String { text::Git::compareDiff } + space + hash
                                      : jam::String { text::Git::compareDiff } + space + hash + space + text::Git::headName };

        addRecord (recordLevel, jam::Identifier::toType (Id::commit),
                   { { Id::id, hash },
                     { Id::shortHash, getShortHash (hash) },
                     { Id::subject, formatText (text::Reading::compareBadge,
                                                { getShortHash (hash),
                                                  isDirty ? text::Reading::unsavedBadge : text::Git::headName }) },
                     { Id::filesChanged, static_cast<int> (entries.size()) },
                     { Id::insertions, insertions },
                     { Id::deletions, deletions },
                     { Id::isUnsaved, isDirty ? 1 : 0 },
                     { Id::patch, diffBase },
                     { Id::selectedIndex, 0 } });
        addFileEntries (entries, diffBase);
        addRecord (recordLevel, jam::Identifier::toType (Id::reading), {});
    });
}

void TITGitProcessor::readFilePreview (int minSplitDiffWidth)
{
    const auto commit { TITModel::getActiveCommit (model.getProperties()) };
    const auto file { TITModel::getActiveFile (model.getProperties()) };

    if (commit.isValid() and file.isValid())
    {
        const jam::String hash { jam::PropertyConvert::toString (commit.getProperty (Id::id)) };
        const jam::String path { jam::PropertyConvert::toString (file.getProperty (Id::id)) };
        const auto isUnsaved { jam::PropertyConvert::toInt (commit.getProperty (Id::isUnsaved, 0)) != 0 };
        const auto isUntracked { isUnsaved and jam::String { jam::PropertyConvert::toString (file.getProperty (Id::added)) }.compare (text::Reading::addedMark) == 0 };
        const auto isCompare { jam::PropertyConvert::toBool (model.getProperties().getProperty (Id::isCompareMode, false)) };
        const auto isDirty { jam::PropertyConvert::toInt (model.getProperties().getChildWithName (jam::Identifier::toType (Id::git)).getProperty (Id::workingTree)) == map::WorkingTree::dirty };
        const auto isFullFile { jam::PropertyConvert::toBool (model.getProperties().getProperty (Id::isFullFileMode, false)) };
        const auto isIgnoreWhitespace { jam::PropertyConvert::toBool (model.getProperties().getProperty (Id::isIgnoreWhitespace, false)) };
        const auto isBinary { jam::PropertyConvert::toInt (file.getProperty (Id::isBinary, 0)) != 0 };
        const auto viewerWidth { jam::PropertyConvert::toInt (model.getProperties().getProperty (Id::viewerWidth, 0)) };
        const auto isSplit { not isFullFile and jam::PropertyConvert::toBool (model.getProperties().getProperty (Id::isSplitDiff, true)) and viewerWidth >= minSplitDiffWidth };
        const auto directory { juce::File { jam::PropertyConvert::toString (model.getProperties().getProperty (Id::directory)).toJuceString() } };
        const auto myId { ++previewRequestId };

        pool.addJob ([this, myId, directory, hash, path, isUnsaved, isUntracked, isCompare, isDirty, isFullFile, isIgnoreWhitespace, isBinary, isSplit, viewerWidth]
        {
            if (previewRequestId.load() == myId)
            {
                int64_t fileBytes { 0 };

                if (isUnsaved or isUntracked)
                    fileBytes = directory.getChildFile (path.toJuceString()).getSize();
                else if (hash.isNotEmpty() and path.isNotEmpty())
                    fileBytes = getOutput (directory, getArguments (text::Git::catFileSize, hash + ":" + path)).value_or ("0").getLargeIntValue();

                const auto isLarge { fileBytes > maxPreviewBytes };

                const auto addMetadataStub { [this, &path, fileBytes] (const char* badge)
                {
                    const jam::String ext { juce::File { path.toJuceString() }.getFileExtension().toUpperCase() };

                    addRecord (recordLevel, jam::Identifier::toType (Id::metadataStub),
                               { { Id::badge, jam::String { badge } },
                                 { Id::path, path },
                                 { Id::fileType, ext.isEmpty() ? jam::String { "FILE" } : ext },
                                 { Id::sizeInfo, getSizeText (fileBytes) } });
                } };

                if (isBinary or isLarge)
                {
                    addMetadataStub (isBinary ? text::Reading::binaryFileBadge : text::Reading::largeFileBadge);
                }
                else if (isFullFile and (isUnsaved or isUntracked))
                {
                    const jam::String content { directory.getChildFile (path.toJuceString()).loadFileAsString() };
                    const auto lineCount { jam::Strings::fromLines (content).size() };

                    if (lineCount > maxPreviewLines)
                    {
                        addMetadataStub (text::Reading::largeFileBadge);
                    }
                    else
                    {
                        addRecord (recordLevel, jam::Identifier::toType (Id::splitPreviewText), { { Id::text, content } });
                    }
                }
                else if (isSplit and not isFullFile)
                {
                    const auto cmd { getPreviewLine (directory, hash, path, isUnsaved, isUntracked, isCompare, isDirty, isFullFile, isIgnoreWhitespace) };
                    const auto output { getOutputText (directory, jam::ChildProcess::getArguments (cmd)) };
                    const auto lineCount { static_cast<int> (std::count (output.c_str(), output.c_str() + output.size(), static_cast<char> (Chars::newline))) };

                    if (lineCount > maxPreviewLines)
                    {
                        addMetadataStub (text::Reading::largeFileBadge);
                    }
                    else
                    {
                        addRecord (recordLevel, jam::Identifier::toType (Id::splitPreviewText),
                                   { { Id::text, getSplitDiff (output, viewerWidth) } });
                    }
                }
                else
                {
                    const auto cmd { getPreviewLine (directory, hash, path, isUnsaved, isUntracked, isCompare, isDirty, isFullFile, isIgnoreWhitespace) };

                    addRecord (recordLevel, jam::Identifier::toType (Id::previewCommand), { { Id::command, cmd } });
                }
            }
        });
    }
}

jam::String TITGitProcessor::getPreviewLine (const juce::File& directory, std::string_view hash, std::string_view path,
                                             bool isUnsaved, bool isUntracked, bool isCompare, bool isDirty,
                                             bool isFullFile, bool isIgnoreWhitespace)
{
    const auto space { jam::String::charToString (Chars::space) };
    const auto ws { isIgnoreWhitespace ? space + text::Git::ignoreWhitespaceOption : jam::String {} };
    const jam::String hashString { hash };
    const jam::String pathString { path };

    if (isFullFile)
        return jam::String { text::Git::showStage } + space + (hashString + ":" + pathString).quoted();

    if (isCompare)
    {
        const auto target { isDirty ? jam::String {} : space + text::Git::headName };

        return jam::String { text::Git::compareDiff } + ws + space + hashString + target + space + text::Git::pathOption + space + pathString.quoted();
    }

    if (isUntracked)
    {
        const auto emptyFile { directory.getChildFile (files::gitDirectory.toString().toJuceString()).getChildFile (files::emptyFile.toString().toJuceString()) };

        return jam::Strings { text::Git::untrackedPatch, jam::String { emptyFile.getRelativePathFrom (directory).quoted() }, pathString.quoted() }.joinIntoString (space);
    }

    if (isUnsaved)
        return jam::String { text::Git::changes } + ws + space + text::Git::pathOption + space + pathString.quoted();

    return jam::String { text::Git::showPatch } + ws + space + hashString + space + text::Git::pathOption + space + pathString.quoted();
}

jam::String TITGitProcessor::getSizeText (int64_t bytes)
{
    static constexpr int64_t kibibyte { 1024 };
    static constexpr int64_t mebibyte { kibibyte * kibibyte };

    if (bytes >= mebibyte)
        return jam::String { static_cast<double> (bytes) / static_cast<double> (mebibyte), 2 } + " MB";

    if (bytes >= kibibyte)
        return jam::String { static_cast<double> (bytes) / static_cast<double> (kibibyte), 1 } + " KB";

    return jam::String { bytes } + " B";
}

jam::String TITGitProcessor::getSplitDiff (std::string_view unifiedDiff, int totalWidth)
{
    static constexpr int minSplitColumnWidth { 20 };
    static constexpr int splitSeparatorWidth { 3 };

    const int colWidth { std::max (minSplitColumnWidth, (totalWidth - splitSeparatorWidth) / 2) };
    const jam::String csi { Chars::csiIntroducer };
    const auto resetSeq { csi + "0m" };
    const auto redSeq { csi + "31m" };
    const auto greenSeq { csi + "32m" };
    const auto cyanSeq { csi + "36m" };
    const auto boldSeq { csi + "1m" };
    const auto sep { jam::String::charToString (Chars::space) + Chars::boxVertical + static_cast<char> (Chars::space) };

    jam::String blankColumn;
    blankColumn.reserve (static_cast<size_t> (colWidth));
    for (int index { 0 }; index < colWidth; ++index)
        blankColumn.pushBack (static_cast<char> (Chars::space));

    jam::String result;
    jam::Strings removed;
    jam::Strings added;

    auto stripAnsi = [] (std::string_view line) -> jam::String
    {
        jam::String clean;
        clean.reserve (line.size());

        for (size_t index { 0 }; index < line.size(); ++index)
        {
            if (line.at (index) == Chars::csiIntroducer[0] and index + 1 < line.size() and line.at (index + 1) == Chars::csiIntroducer[1])
            {
                index += 2;

                while (index < line.size() and line.at (index) != static_cast<char> (Chars::lowerM))
                    ++index;
            }
            else
            {
                clean.pushBack (line.at (index));
            }
        }

        return clean;
    };

    auto padOrClip = [colWidth] (std::string_view text) -> jam::String
    {
        jam::String out { text.substr (0, static_cast<size_t> (colWidth)) };

        while (out.length() < colWidth)
            out.pushBack (static_cast<char> (Chars::space));

        return out;
    };

    auto flushPair = [&removed, &added, &result, &padOrClip, &redSeq, &greenSeq, &resetSeq, &sep, &blankColumn]
    {
        const auto count { std::max (removed.size(), added.size()) };

        for (int index { 0 }; index < count; ++index)
        {
            const auto left { index < removed.size() ? padOrClip (removed.getView (index)) : blankColumn };
            const auto right { index < added.size() ? padOrClip (added.getView (index)) : blankColumn };

            if (index < removed.size())
                result += redSeq + left + resetSeq;
            else
                result += left;

            result += sep;

            if (index < added.size())
                result += greenSeq + right + resetSeq;
            else
                result += right;

            result.pushBack (static_cast<char> (Chars::newline));
        }

        removed.clear();
        added.clear();
    };

    size_t pos { 0 };

    while (pos < unifiedDiff.size())
    {
        const auto end { unifiedDiff.find (static_cast<char> (Chars::newline), pos) };
        const auto rawLine { end == std::string_view::npos ? unifiedDiff.substr (pos) : unifiedDiff.substr (pos, end - pos) };
        const auto line { stripAnsi (rawLine) };

        if (line.isNotEmpty() and line.at (0) == static_cast<char> (Chars::dash) and not (line.size() >= 3 and line.at (1) == static_cast<char> (Chars::dash) and line.at (2) == static_cast<char> (Chars::dash)))
            removed.add (line);
        else if (line.isNotEmpty() and line.at (0) == static_cast<char> (Chars::plus) and not (line.size() >= 3 and line.at (1) == static_cast<char> (Chars::plus) and line.at (2) == static_cast<char> (Chars::plus)))
            added.add (line);
        else
        {
            flushPair();

            if (line.size() >= 2 and line.at (0) == static_cast<char> (Chars::at) and line.at (1) == static_cast<char> (Chars::at))
                result += cyanSeq + line + resetSeq + static_cast<char> (Chars::newline);
            else if (line.startsWith ("diff ") or line.startsWith ("--- ") or line.startsWith ("+++ "))
                result += boldSeq + line + resetSeq + static_cast<char> (Chars::newline);
        }

        pos = end == std::string_view::npos ? unifiedDiff.size() : end + 1;
    }

    flushPair();
    return result;
}

void TITGitProcessor::addConflictFile (std::string_view record, const jam::Strings& labels)
{
    const auto space { jam::String::charToString (Chars::space) };
    const auto colon { jam::String::charToString (Chars::colon) };
    const auto newline { jam::String::charToString (Chars::newline) };
    const auto fields { jam::Strings::fromTokens (record, false) };
    const auto path { fields.joinIntoString (space, unmergedPathField) };

    addRecord (recordLevel, jam::Identifier::toType (Id::file), { { Id::id, path }, { Id::value, path }, { Id::attribute, jam::String { text::Conflict::unmarked } }, { Id::selectedIndex, noVersion } });

    for (int version { 0 }; version < numVersions; ++version)
    {
        const jam::String stage { version + firstStage };
        const auto stageHash { fields.getView (firstStageHashField + version) };
        const auto isPresent { stageHash.find_first_not_of (text::Git::zeroHash) != std::string_view::npos };

        addRecord (childLevel, jam::Identifier::toType (Id::version),
                   { { Id::value, isPresent ? labels.at (version) : formatText (text::Conflict::deleted, { labels.getView (version) }) },
                     { Id::patch, isPresent ? jam::String { text::Git::showStage } + space + (colon + stage + colon + path).quoted() : jam::String {} },
                     { Id::commandLines, isPresent ? jam::String { text::Git::checkoutStage } + stage + space + text::Git::pathOption + space + path.quoted() + newline + text::Git::add + space + path.quoted()
                                                   : jam::String { text::Git::remove } + space + path.quoted() } });
    }
}

void TITGitProcessor::addBranch (const juce::File& directory, std::string_view record, std::string_view base)
{
    const auto space { jam::String::charToString (Chars::space) };
    const auto fields { jam::Strings::fromTokens (record, jam::String::charToString (Chars::tab), {}) };
    const auto isCurrent { getLineAt (fields, currentField).isNotEmpty() };
    const auto upstreamValue { getLineAt (fields, upstreamField) };
    const auto trackValue { getLineAt (fields, trackField) };
    const auto tracking { upstreamValue.isEmpty() ? jam::String { text::Branch::local }
                                                  : trackValue.isEmpty() ? jam::String { text::Branch::synced } : trackValue };
    const auto pushedCount { base.empty() ? 0
                                          : getOutput (directory, getArguments (text::Git::countCommits, getLineAt (fields, nameField) + text::Git::rangeSeparator + base)).value_or (jam::String {}).getIntValue() };

    addRecord (recordLevel, jam::Identifier::toType (Id::branch),
               { { Id::id, getLineAt (fields, nameField) },
                 { Id::value, getLineAt (fields, nameField) },
                 { Id::attribute, isCurrent ? jam::String { text::Branch::currentMark } + space + tracking : tracking },
                 { Id::text, getBranchDetails (fields, isCurrent) },
                 { Id::isCurrent, isCurrent ? 1 : 0 },
                 { Id::pushedCount, pushedCount } });
}

jam::String TITGitProcessor::getBranchDetails (const jam::Strings& fields, bool isCurrent)
{
    const auto upstreamValue { getLineAt (fields, upstreamField) };
    const auto trackValue { getLineAt (fields, trackField) };
    const auto upstream { upstreamValue.isEmpty() ? jam::String { text::Branch::upstreamNone }
                                                  : formatText (text::Branch::upstream, { upstreamValue, trackValue.isEmpty() ? std::string_view { text::Branch::synced } : std::string_view { trackValue } }) };
    const jam::Strings lines {
        jam::String { text::Branch::heading },
        formatText (text::Branch::name, { getLineAt (fields, nameField) }),
        jam::String { isCurrent ? text::Branch::statusCurrent : text::Branch::statusOther },
        upstream,
        jam::String {},
        jam::String { text::Branch::tipHeading },
        formatText (text::Branch::hash, { getLineAt (fields, shortHashField) }),
        formatText (text::Branch::author, { getLineAt (fields, authorField) }),
        formatText (text::Branch::date, { getLineAt (fields, commitDateField) }),
        jam::String {},
        getLineAt (fields, subjectField),
    };
    return lines.joinIntoString (jam::String::charToString (Chars::newline));
}

void TITGitProcessor::storeValue (const jam::Identifier& id, int value) const
{
    model.storeValue (gitTag, id, value);
}

void TITGitProcessor::storeValue (const jam::Identifier& id, std::string_view text) const
{
    model.storeValue (gitTag, id, text.data(), static_cast<int> (text.size()));
}

juce::File TITGitProcessor::getRepositoryDirectory (const juce::File& directory)
{
    for (auto folder { directory };; folder = folder.getParentDirectory())
    {
        if (folder.getChildFile (files::gitDirectory.toString().toJuceString()).exists()) return folder;
        if (folder.isRoot()) return directory;
    }
}

void TITGitProcessor::setGit (const juce::File& directory) const
{
    const auto gitEnvironment { getGitEnvironment() };
    const auto isRepository { gitEnvironment == map::GitEnvironment::ready and directory.getChildFile (files::gitDirectory.toString().toJuceString()).exists() };

    storeValue (Id::gitEnvironment, gitEnvironment);

    if (isRepository)
    {
        setRepositoryGit (directory);
    }
    else
    {
        model.resetGit();
    }
}

int TITGitProcessor::getGitEnvironment()
{
    static const std::pair<bool, bool> binaries ([]
    {
        const auto home { juce::File::getSpecialLocation (juce::File::userHomeDirectory) };
        auto sshFuture { std::async (std::launch::async, [home]
        {
            return getOutput (home, jam::ChildProcess::getArguments (text::Git::sshVersion)).has_value();
        }) };
        const auto hasGit { getOutput (home, jam::ChildProcess::getArguments (text::Git::gitVersion)).has_value() };

        return std::pair<bool, bool> { hasGit, sshFuture.get() };
    }());
    const auto [hasGit, hasSsh] { binaries };
    const auto isTestSetup { juce::SystemStats::getEnvironmentVariable (text::Git::testSetupVariable, {}).compare (text::Git::testSetupValue) == 0 };
    const std::array<std::pair<bool, int>, 4> gitEnvironments { {
        { isTestSetup, map::GitEnvironment::needsSetup },
        { not hasGit, map::GitEnvironment::missingGit },
        { not hasSsh, map::GitEnvironment::missingSsh },
        { not hasSshKey(), map::GitEnvironment::needsSetup },
    } };

    return getFirstMatch (gitEnvironments, map::GitEnvironment::ready);
}

bool TITGitProcessor::hasSshKey()
{
    const auto keyTypes { jam::Strings::fromTokens (text::Git::sshKeyTypes, false) };
    const auto keys (juce::File::getSpecialLocation (juce::File::userHomeDirectory).getChildFile (files::sshDirectory.toString().toJuceString()).findChildFiles (juce::File::findFiles, false));

    return std::any_of (keys.begin(), keys.end(), [&keyTypes] (const juce::File& key)
    {
        const jam::String fileName { key.getFileName() };

        return not key.hasFileExtension (text::Git::publicKeyExtension)
           and std::any_of (keyTypes.begin(), keyTypes.end(), [&fileName] (const jam::String& keyType) { return fileName.contains (keyType); });
    });
}

static std::optional<jam::String> getStatusHeader (const jam::Strings& records, std::string_view prefix)
{
    for (const auto record : records)
        if (record.startsWith (prefix))
            return record.substring (prefix.size()).trim();

    return std::nullopt;
}

static std::optional<std::pair<int, int>> getStatusAheadBehind (const jam::Strings& records)
{
    static constexpr std::string_view abPrefix { "# branch.ab " };
    static constexpr int numCounts { 2 };

    if (const auto value { getStatusHeader (records, abPrefix) }; value.has_value())
    {
        const auto tokens { jam::Strings::fromTokens (*value, false) };

        if (tokens.size() == numCounts)
            return std::pair<int, int> { std::abs (tokens.at (0).getIntValue()), std::abs (tokens.at (1).getIntValue()) };
    }

    return std::nullopt;
}

void TITGitProcessor::setRepositoryGit (const juce::File& directory) const
{
    static constexpr std::string_view oidPrefix { "# branch.oid " };
    static constexpr std::string_view headPrefix { "# branch.head " };
    static constexpr std::string_view upstreamPrefix { "# branch.upstream " };
    static constexpr std::string_view initialHead { "(initial)" };
    static constexpr std::string_view detachedHead { "(detached)" };

    const jam::String changedRecordTypes { text::Git::changedRecordTypes };
    const auto gitDirectory { directory.getChildFile (files::gitDirectory.toString().toJuceString()) };
    const bool hasStashRef { not gitDirectory.isDirectory()
                             or gitDirectory.getChildFile ("refs/stash").exists()
                             or gitDirectory.getChildFile ("logs/refs/stash").exists() };

    auto remoteFuture { std::async (std::launch::async, [directory]
    {
        const auto hasRemote { getOutput (directory, jam::ChildProcess::getArguments (text::Git::remote)).value_or (jam::String {}).isNotEmpty() };

        if (not hasRemote)
            return std::tuple<bool, jam::String, jam::String> { false, {}, {} };

        const auto url { getOutput (directory, jam::ChildProcess::getArguments (text::Git::remoteUrl)).value_or (jam::String {}) };
        const auto remoteHead { getOutput (directory, jam::ChildProcess::getArguments (text::Git::remoteHead)).value_or (jam::String {}).trim() };

        return std::tuple<bool, jam::String, jam::String> { true, url, remoteHead };
    }) };

    auto stashFuture { std::async (std::launch::async, [directory, hasStashRef]
    {
        return hasStashRef ? getOutput (directory, getArguments (text::Git::stashLog, jam::String { text::Git::grepOption } + text::Git::stashLabel)).value_or (jam::String {})
                           : jam::String {};
    }) };

    const auto records { jam::Strings::fromLines (getOutput (directory, jam::ChildProcess::getArguments (text::Git::status)).value_or (jam::String {})) };
    const auto rawOid { getStatusHeader (records, oidPrefix) };
    const auto head { rawOid.has_value() and rawOid->compare (initialHead) != 0 ? rawOid : std::nullopt };
    const auto rawBranch { getStatusHeader (records, headPrefix) };
    const auto branch { rawBranch.has_value() and rawBranch->compare (detachedHead) != 0 ? rawBranch : std::nullopt };
    const auto hasUpstreamBranch { getStatusHeader (records, upstreamPrefix).has_value() };
    const auto [hasRemote, remoteUrl, remoteHead] { remoteFuture.get() };
    const auto titStash { stashFuture.get() };
    const auto modifiedCount { static_cast<int> (std::count_if (records.begin(), records.end(), [&changedRecordTypes] (const jam::String& record) { return record.isNotEmpty() and changedRecordTypes.indexOf (record.at (0)) >= 0; })) };

    removeStaleMarkers (gitDirectory, branch, head, titStash.isNotEmpty());

    const auto operation { getOperation (gitDirectory, records, branch.has_value(), titStash.isNotEmpty()) };
    const auto hasTimeline { operation == map::Operation::normal and hasRemote and head.has_value() };
    const auto statusCounts { getStatusAheadBehind (records) };
    const auto [commitsAhead, commitsBehind] { hasTimeline ? (statusCounts.has_value() ? *statusCounts : getCommitCounts (directory, *branch))
                                                           : std::pair<int, int> {} };

    storeValue (Id::operation, operation);
    storeValue (Id::workingTree, modifiedCount > 0 ? map::WorkingTree::dirty : map::WorkingTree::clean);
    storeValue (Id::modifiedCount, modifiedCount);
    storeValue (Id::remote, hasRemote ? map::Remote::hasRemote : map::Remote::noRemote);
    setBranchRows (directory, branch, hasRemote, hasUpstreamBranch, remoteUrl, remoteHead);
    setCommitRows (directory, head, not branch.has_value());
    setLfsRows (directory);
    setProtocolRows (directory, titStash);
    setTimeline (commitsAhead, commitsBehind, hasTimeline);
}

void TITGitProcessor::setBranchRows (const juce::File& directory, const std::optional<jam::String>& branch, bool hasRemote, bool hasUpstreamBranch, std::string_view remoteUrl, std::string_view remoteHead) const
{
    const auto gitDirectory { directory.getChildFile (files::gitDirectory.toString().toJuceString()) };

    storeValue (Id::currentBranch, getCurrentBranch (gitDirectory, branch));
    storeValue (Id::hasUpstream, hasRemote and branch.has_value() and hasUpstreamBranch);
    storeValue (Id::isDetached, not branch.has_value());
    storeValue (Id::isTitTimeTravel, not branch.has_value() and gitDirectory.getChildFile (files::timeTravelMarker.toString().toJuceString()).exists());
    storeValue (Id::remoteUrl, remoteUrl);
    storeValue (Id::remoteHead, remoteHead);
}

void TITGitProcessor::setCommitRows (const juce::File& directory, const std::optional<jam::String>& head, bool isDetached) const
{
    storeValue (Id::currentHash, head.has_value() ? getShortHash (*head) : jam::String {});
    storeValue (Id::headHash, head.value_or (jam::String {}));
    storeValue (Id::commitDate, isDetached ? getOutput (directory, jam::ChildProcess::getArguments (text::Git::commitDate)).value_or (jam::String {}) : jam::String {});
}

void TITGitProcessor::setLfsRows (const juce::File& directory) const
{
    const auto isUsingLfs { jam::String { directory.getChildFile (files::gitAttributes.toString().toJuceString()).loadFileAsString() }.contains (text::Git::lfsFilter) };
    const auto hasLfsBinary { isUsingLfs and getOutput (directory, jam::ChildProcess::getArguments (text::Git::lfsVersion)).has_value() };

    storeValue (Id::isUsingLfs, isUsingLfs);
    storeValue (Id::isLfsReady, hasLfsBinary and getOutput (directory, jam::ChildProcess::getArguments (text::Git::lfsFilterProcess)).value_or (jam::String {}).isNotEmpty());
    storeValue (Id::isLfsBinaryAvailable, hasLfsBinary);
}

void TITGitProcessor::setProtocolRows (const juce::File& directory, std::string_view titStash) const
{
    const auto gitDirectory { directory.getChildFile (files::gitDirectory.toString().toJuceString()) };
    const auto dirtyMarker { jam::Strings::fromLines (jam::String { gitDirectory.getChildFile (files::dirtyOperationMarker.toString().toJuceString()).loadFileAsString() }.trim()) };
    const auto pinMarker { jam::Strings::fromLines (jam::String { gitDirectory.getChildFile (files::pinMarker.toString().toJuceString()).loadFileAsString() }.trim()) };
    const auto timeTravelMarker { jam::Strings::fromLines (jam::String { gitDirectory.getChildFile (files::timeTravelMarker.toString().toJuceString()).loadFileAsString() }) };
    const auto isMerging { gitDirectory.getChildFile (files::mergeHead.toString().toJuceString()).exists() };

    storeValue (Id::titStash, titStash);
    storeValue (Id::originalBranch, getLineAt (dirtyMarker, branchLine));
    storeValue (Id::originalHead, getLineAt (dirtyMarker, originalHeadLine));
    storeValue (Id::pinOriginalHead, getLineAt (pinMarker, originalHeadLine));
    storeValue (Id::hasOriginalStash, getLineAt (timeTravelMarker, stashLine).isNotEmpty());
    storeValue (Id::isMerging, isMerging);
    storeValue (Id::isRebasing, gitDirectory.getChildFile (files::rebaseMerge.toString().toJuceString()).exists() or gitDirectory.getChildFile (files::rebaseApply.toString().toJuceString()).exists());
    storeValue (Id::mergeName, isMerging ? getOutput (directory, jam::ChildProcess::getArguments (text::Git::mergeName)).value_or (jam::String {}) : jam::String {});
}

int TITGitProcessor::getOperation (const juce::File& gitDirectory, const jam::Strings& records, bool isOnBranch, bool hasTitStash)
{
    const jam::String unmergedRecordTypes { text::Git::unmergedRecordTypes };
    const auto isConflicted { std::any_of (records.begin(), records.end(), [&unmergedRecordTypes] (const jam::String& record) { return record.isNotEmpty() and unmergedRecordTypes.indexOf (record.at (0)) >= 0; }) };
    const std::array<std::pair<bool, int>, 6> operations { {
        { isConflicted, map::Operation::conflicted },
        { gitDirectory.getChildFile (files::mergeHead.toString().toJuceString()).exists(), map::Operation::merging },
        { gitDirectory.getChildFile (files::rebaseMerge.toString().toJuceString()).exists() or gitDirectory.getChildFile (files::rebaseApply.toString().toJuceString()).exists(), map::Operation::rebasing },
        { not isOnBranch, map::Operation::timeTraveling },
        { hasTitStash, map::Operation::dirtyOperation },
        { gitDirectory.getChildFile (files::pinMarker.toString().toJuceString()).exists(), map::Operation::pinned },
    } };

    return getFirstMatch (operations, map::Operation::normal);
}

void TITGitProcessor::removeStaleMarkers (const juce::File& gitDirectory, const std::optional<jam::String>& branch, const std::optional<jam::String>& head, bool hasTitStash)
{
    const auto pinMarker { gitDirectory.getChildFile (files::pinMarker.toString().toJuceString()) };
    const auto pin { jam::Strings::fromLines (jam::String { pinMarker.loadFileAsString() }.trim()) };
    const auto isPinStale { not (branch.has_value() and head.has_value()
                                 and getLineAt (pin, branchLine).compare (*branch) == 0
                                 and getLineAt (pin, pinnedHashLine).compare (*head) == 0) };

    if (branch.has_value())
        gitDirectory.getChildFile (files::timeTravelMarker.toString().toJuceString()).deleteFile();

    if (isPinStale)
        pinMarker.deleteFile();

    if (not hasTitStash)
        gitDirectory.getChildFile (files::dirtyOperationMarker.toString().toJuceString()).deleteFile();
}

jam::String TITGitProcessor::getCurrentBranch (const juce::File& gitDirectory, const std::optional<jam::String>& branch)
{
    if (branch.has_value()) return *branch;

    const auto markerLines { jam::Strings::fromLines (jam::String { gitDirectory.getChildFile (files::timeTravelMarker.toString().toJuceString()).loadFileAsString() }.trim()) };
    const auto markerBranch { getLineAt (markerLines, branchLine) };

    if (markerBranch.isNotEmpty()) return markerBranch;
    return jam::String { text::Git::detachedBranch };
}

void TITGitProcessor::setTimeline (int commitsAhead, int commitsBehind, bool hasTimeline) const
{
    static constexpr int aheadBit { 1 };
    static constexpr int behindBit { 2 };
    static constexpr std::array timelines { map::Timeline::inSync, map::Timeline::ahead, map::Timeline::behind, map::Timeline::diverged };

    storeValue (Id::timeline, hasTimeline ? timelines.at (static_cast<size_t> ((commitsAhead > 0 ? aheadBit : 0) + (commitsBehind > 0 ? behindBit : 0))) : map::Timeline::none);
    storeValue (Id::commitsAhead, commitsAhead);
    storeValue (Id::commitsBehind, commitsBehind);
}

std::pair<int, int> TITGitProcessor::getCommitCounts (const juce::File& directory, std::string_view branch)
{
    const auto remoteBranch { jam::String { text::Git::remoteBranchPrefix } + branch };

    if (getOutput (directory, jam::ChildProcess::getArguments (text::Git::upstream)).has_value())
        return getLeftRightCounts (directory, text::Git::upstreamRange);

    if (getOutput (directory, getArguments (text::Git::revParse, remoteBranch)).has_value())
        return getLeftRightCounts (directory, jam::String { text::Git::headRange } + remoteBranch);

    return { getOutput (directory, jam::ChildProcess::getArguments (text::Git::countHead)).value_or (jam::String {}).getIntValue(), 0 };
}

std::pair<int, int> TITGitProcessor::getLeftRightCounts (const juce::File& directory, std::string_view range)
{
    static constexpr int numCounts { 2 };
    static constexpr int aheadIndex { 0 };
    static constexpr int behindIndex { 1 };

    const auto counts { jam::Strings::fromTokens (getOutput (directory, getArguments (text::Git::countLeftRight, range)).value_or (jam::String {}), false) };

    if (counts.size() == numCounts)
        return { counts.at (aheadIndex).getIntValue(), counts.at (behindIndex).getIntValue() };

    return {};
}

std::pair<int, jam::String> TITGitProcessor::getResult (const juce::File& directory, const jam::Strings& arguments, const std::function<void (std::string_view)>& onChunk)
{
    juce::WaitableEvent finished;
    int exitCode { EXIT_FAILURE };
    jam::String output;
    jam::Subprocess subprocess;

    subprocess.launch (arguments,
                       directory,
                       [&finished, &exitCode] (int processExitCode, const jam::String&)
                       {
                           exitCode = processExitCode;
                           finished.signal();
                       },
                       [&output, &onChunk] (std::string_view chunk, bool)
                       {
                           output.append (chunk);

                           if (onChunk != nullptr)
                               onChunk (chunk);
                       });

    finished.wait();
    return { exitCode, output };
}

std::optional<jam::String> TITGitProcessor::getOutput (const juce::File& directory, const jam::Strings& arguments)
{
    auto [exitCode, output] { getResult (directory, arguments) };

    if (exitCode == 0) return output.trim();
    return std::nullopt;
}

jam::String TITGitProcessor::getOutputText (const juce::File& directory, const jam::Strings& arguments)
{
    auto [exitCode, output] { getResult (directory, arguments) };

    if (exitCode == 0) return output;
    return {};
}

jam::Strings TITGitProcessor::getArguments (std::string_view commandLine, std::string_view argument)
{
    auto arguments { jam::ChildProcess::getArguments (commandLine) };

    arguments.add (argument);
    return arguments;
}

char TITGitProcessor::getSeparator (const char* hexadecimal)
{
    static constexpr int hexBase { 16 };
    unsigned int code { 0 };
    std::from_chars (hexadecimal, hexadecimal + std::char_traits<char>::length (hexadecimal), code, hexBase);
    return static_cast<char> (code);
}

std::vector<std::string_view> TITGitProcessor::getRecords (std::string_view output)
{
    const auto recordSeparator { getSeparator (text::Git::recordSeparator) };
    std::vector<std::string_view> result;

    for (auto rest { output.substr (std::min (output.find (recordSeparator), output.size())) }; not rest.empty();)
    {
        const auto end { std::min (rest.find (recordSeparator, sizeof (char)), rest.size()) };

        result.push_back (rest.substr (sizeof (char), end - sizeof (char)));
        rest.remove_prefix (end);
    }

    return result;
}

jam::Strings TITGitProcessor::getFields (std::string_view record)
{
    const auto headEnd { std::min (record.find (getSeparator (text::Git::headSeparator)), record.size()) };

    return jam::Strings::fromTokens (record.substr (0, headEnd),
                                     jam::String::charToString (static_cast<juce::juce_wchar> (getSeparator (text::Git::fieldSeparator))),
                                     {});
}

std::string_view TITGitProcessor::getBody (std::string_view record)
{
    const auto headEnd { std::min (record.find (getSeparator (text::Git::headSeparator)), record.size()) };

    return record.substr (std::min (headEnd + sizeof (char), record.size()));
}

jam::Properties TITGitProcessor::getRecord (const jam::Strings& names)
{
    jam::Properties record { jam::Identifier { names.at (typeName) } };

    for (int index { firstRowName }; index + 1 < names.size(); index += namesPerRow)
        record.setProperty (jam::Identifier { names.at (index) }, names.at (index + 1));

    return record;
}

jam::String TITGitProcessor::getPushLine (const jam::Properties& git)
{
    if (jam::PropertyConvert::toBool (git.getProperty (Id::hasUpstream))) return jam::String { text::Git::push };
    return jam::String { text::Git::pushUpstream } + jam::String::charToString (Chars::space) + jam::String { jam::PropertyConvert::toString (git.getProperty (Id::currentBranch)) };
}

jam::String TITGitProcessor::getForcePushLine (const jam::Properties& git)
{
    return getPushLine (git) + jam::String::charToString (Chars::space) + text::Git::force;
}

jam::String TITGitProcessor::getForceWithLeasePushLine (const jam::Properties& git)
{
    return getPushLine (git) + jam::String::charToString (Chars::space) + text::Git::forceWithLease;
}

jam::Strings TITGitProcessor::getReplaceLocalLines (const jam::Properties& git)
{
    jam::Strings lines { text::Git::fetchOrigin };

    lines.addArray (getResetLines (git, jam::String { text::Git::resetHardOrigin } + jam::String { jam::PropertyConvert::toString (git.getProperty (Id::currentBranch)) }));
    lines.add (text::Git::clean);
    return lines;
}

jam::String TITGitProcessor::getUpstream (const jam::Properties& git)
{
    if (jam::PropertyConvert::toBool (git.getProperty (Id::hasUpstream))) return jam::String { text::Git::upstreamName };
    return jam::String { text::Git::remoteBranchPrefix } + jam::String { jam::PropertyConvert::toString (git.getProperty (Id::currentBranch)) };
}

jam::Strings TITGitProcessor::getRewindLines (const jam::Properties& git, std::string_view hash)
{
    const jam::String currentHash { jam::PropertyConvert::toString (git.getProperty (Id::currentHash)) };
    const jam::String hashString { hash };
    auto commandLines { getResetLines (git, getLine ({ text::Git::resetHard, hash })) };

    if (currentHash.isNotEmpty() and hashString.startsWith (currentHash))
        commandLines.add (text::Git::clean);

    return commandLines;
}

jam::String TITGitProcessor::getLine (const jam::Strings& words)
{
    return words.joinIntoString (jam::String::charToString (Chars::space));
}

jam::Strings TITGitProcessor::getStashLines (const jam::Properties& git)
{
    const jam::String titStash { jam::PropertyConvert::toString (git.getProperty (Id::titStash)) };

    if (titStash.isNotEmpty()) return { getLine ({ text::Git::stashApply, titStash }), getLine ({ text::Git::stashDrop, titStash }) };
    return {};
}

jam::Strings TITGitProcessor::getDirtyLines (const jam::Strings& changeSet)
{
    jam::Strings lines { getLine ({ text::Git::stashPush, jam::String { text::Git::stashLabel }.quoted() }) };

    lines.addArray (changeSet);
    lines.add (text::Git::stashApply);
    lines.add (text::Git::stashDrop);
    return lines;
}

jam::Strings TITGitProcessor::getDiscardLines (const jam::Properties& git, const jam::Strings& changeSet)
{
    auto lines { getResetLines (git, text::Git::resetHardHead) };

    lines.add (text::Git::clean);
    lines.addArray (changeSet);
    return lines;
}

jam::Strings TITGitProcessor::getReturnLines (const jam::Properties& git, std::string_view branch)
{
    jam::Strings lines { getLine ({ text::Git::checkout, branch }) };

    lines.addArray (getStashLines (git));
    return lines;
}

jam::Strings TITGitProcessor::getReturnMergeLines (const jam::Properties& git, std::string_view branch)
{
    jam::Strings lines { getLine ({ text::Git::stashPush, jam::String { text::Git::stashLabel }.quoted() }),
                         getLine ({ text::Git::checkout, branch }),
                         getLine ({ text::Git::merge, jam::String { jam::PropertyConvert::toString (git.getProperty (Id::headHash)) } }),
                         text::Git::stashApply,
                         text::Git::stashDrop };

    lines.addArray (getStashLines (git));
    return lines;
}

jam::Strings TITGitProcessor::getDirtyAbortLines (const jam::Properties& git)
{
    jam::Strings lines { getLine ({ text::Git::checkout, jam::String { jam::PropertyConvert::toString (git.getProperty (Id::originalBranch)) } }) };

    lines.addArray (getResetLines (git, getLine ({ text::Git::resetHard, jam::String { jam::PropertyConvert::toString (git.getProperty (Id::originalHead)) } })));
    lines.addArray (getStashLines (git));
    return lines;
}

jam::Strings TITGitProcessor::getTimeTravelLines (const jam::Properties& git, std::string_view hash)
{
    const auto isTravelling { jam::PropertyConvert::toInt (git.getProperty (Id::operation)) == map::Operation::timeTraveling };
    const auto isDirty { jam::PropertyConvert::toInt (git.getProperty (Id::workingTree)) == map::WorkingTree::dirty };
    jam::Strings lines { getLine ({ text::Git::checkout, hash }) };

    if (isDirty and not isTravelling)
        lines.insert (0, getLine ({ text::Git::stashPush, jam::String { text::Git::stashLabel }.quoted() }));

    return lines;
}

jam::Strings TITGitProcessor::getConflictLines (const jam::Properties& git, const jam::Properties& conflict)
{
    const jam::String titStash { jam::PropertyConvert::toString (git.getProperty (Id::titStash)) };
    jam::Strings lines;

    for (const auto& file : conflict)
        lines.addArray (jam::Strings::fromLines (jam::PropertyConvert::toString (file.getChild (jam::PropertyConvert::toInt (file.getProperty (Id::selectedIndex))).getProperty (Id::commandLines))));

    if (jam::PropertyConvert::toBool (git.getProperty (Id::isMerging)))
        lines.add (text::Git::commitNoEdit);
    else if (jam::PropertyConvert::toBool (git.getProperty (Id::isRebasing)))
        lines.add (text::Git::rebaseContinue);
    else if (titStash.isNotEmpty())
        lines.add (getLine ({ text::Git::stashDrop, titStash }));

    return lines;
}

jam::Strings TITGitProcessor::getConflictAbortLines (const jam::Properties& git)
{
    if (jam::PropertyConvert::toBool (git.getProperty (Id::isMerging))) return getMergeAbortLines (git);
    if (jam::PropertyConvert::toBool (git.getProperty (Id::isRebasing))) return { text::Git::rebaseAbort };
    return getResetLines (git, text::Git::resetHardHead);
}

jam::String TITGitProcessor::getRebaseRange (const jam::Properties& git)
{
    if (jam::PropertyConvert::toBool (git.getProperty (Id::hasUpstream))) return jam::String { text::Git::upstreamName } + text::Git::outgoingSuffix;
    return jam::String { text::Git::headName };
}

jam::String TITGitProcessor::getRebaseLine (const jam::Properties& git)
{
    return getLine ({ text::Git::rebaseInteractive, jam::PropertyConvert::toBool (git.getProperty (Id::hasUpstream)) ? text::Git::keepBaseUpstream : text::Git::rootOption });
}

jam::Strings TITGitProcessor::getDirtyMarkerLines (const jam::Properties& git)
{
    return { jam::String { jam::PropertyConvert::toString (git.getProperty (Id::currentBranch)) }, jam::String { jam::PropertyConvert::toString (git.getProperty (Id::headHash)) } };
}

jam::Strings TITGitProcessor::getTimeTravelMarkerLines (const jam::Properties& git)
{
    const auto isDirty { jam::PropertyConvert::toInt (git.getProperty (Id::workingTree)) == map::WorkingTree::dirty };

    return { jam::String { jam::PropertyConvert::toString (git.getProperty (Id::currentBranch)) }, isDirty ? jam::String { text::Git::stashLabel } : jam::String {} };
}

jam::Strings TITGitProcessor::getPinMarkerLines (const jam::Properties& git, std::string_view hash)
{
    const auto isPinned { jam::PropertyConvert::toInt (git.getProperty (Id::operation)) == map::Operation::pinned };

    return { jam::String { jam::PropertyConvert::toString (git.getProperty (Id::currentBranch)) }, jam::PropertyConvert::toString (git.getProperty (isPinned ? Id::pinOriginalHead : Id::headHash)), hash };
}

void TITGitProcessor::setMarker (std::string_view fileName, std::string_view text)
{
    juce::File { jam::PropertyConvert::toString (model.getProperties().getProperty (Id::directory)).toJuceString() }.getChildFile (files::gitDirectory.toString().toJuceString()).getChildFile (jam::String { fileName }.toJuceString()).replaceWithText (jam::String { text }.toJuceString(), false, false, lineEnding);
}

void TITGitProcessor::setRebaseAction (const char* action)
{
    const auto rebase { model.getProperties().getChildWithName (jam::Identifier::toType (Id::rebase)) };
    auto commit { rebase.getChild (jam::PropertyConvert::toInt (rebase.getProperty (Id::selectedIndex))) };

    if (commit.isValid())
        commit.setProperty (Id::attribute, jam::String { jam::PropertyConvert::toString (commit.getProperty (Id::attribute)).compare (action) == 0 ? text::Rebase::pick : action }, nullptr);
}

void TITGitProcessor::setRebaseMessage (std::string_view message)
{
    const auto rebase { model.getProperties().getChildWithName (jam::Identifier::toType (Id::rebase)) };
    auto commit { rebase.getChild (jam::PropertyConvert::toInt (rebase.getProperty (Id::selectedIndex))) };

    commit.setProperty (Id::text, jam::String { message }, nullptr);
    commit.setProperty (Id::attribute, jam::String { text::Rebase::reword }, nullptr);
}

void TITGitProcessor::moveRebaseCommit (int delta)
{
    auto rebase { model.getProperties().getChildWithName (jam::Identifier::toType (Id::rebase)) };
    const auto index { jam::PropertyConvert::toInt (rebase.getProperty (Id::selectedIndex)) };
    const auto target { jam::clip (index + delta, 0, std::max (0, rebase.getNumChildren() - 1)) };

    if (rebase.getNumChildren() > 0)
    {
        rebase.moveChild (index, target, nullptr);
        rebase.setProperty (Id::selectedIndex, target, nullptr);
    }
}

void TITGitProcessor::setRebaseFiles()
{
    const auto newline { jam::String::charToString (Chars::newline) };
    const auto folder { juce::File { jam::PropertyConvert::toString (model.getProperties().getProperty (Id::directory)).toJuceString() }.getChildFile (files::gitDirectory.toString().toJuceString()).getChildFile (files::rebaseDirectory.toString().toJuceString()) };
    jam::Strings todo;

    folder.deleteRecursively();
    folder.createDirectory();

    for (const auto& commit : model.getProperties().getChildWithName (jam::Identifier::toType (Id::rebase)))
    {
        const jam::String action { jam::PropertyConvert::toString (commit.getProperty (Id::attribute)) };
        const jam::String hash { jam::PropertyConvert::toString (commit.getProperty (Id::id)) };
        const auto isReword { action.compare (text::Rebase::reword) == 0 };

        todo.add (getLine ({ isReword ? jam::String { text::Rebase::pick } : action, hash }));

        if (isReword)
        {
            folder.getChildFile (hash.toJuceString()).replaceWithText ((jam::String { jam::PropertyConvert::toString (commit.getProperty (Id::text)) } + newline).toJuceString(), false, false, lineEnding);
            todo.add (jam::String { text::Git::amendFile } + hash);
        }
    }

    folder.getChildFile (files::rebaseTodo.toString().toJuceString()).replaceWithText ((todo.joinIntoString (newline) + newline).toJuceString(), false, false, lineEnding);
}

bool TITGitProcessor::isValidUrl (std::string_view url)
{
    static constexpr std::array<std::string_view, 4> schemePrefixes { {
        text::Repository::httpPrefix, text::Repository::httpsPrefix,
        text::Repository::sshSchemePrefix, text::Repository::gitSchemePrefix
    } };
    static constexpr std::array<std::string_view, 4> pathPrefixes { {
        text::Repository::homePathPrefix, text::Repository::relativePathPrefix,
        text::Repository::parentPathPrefix, text::Repository::pathPrefix
    } };

    const auto trimmed { jam::String { url }.trim() };
    const auto hasWhitespace { std::any_of (trimmed.c_str(), trimmed.c_str() + trimmed.length(),
                                            [] (char ch) { return juce::CharacterFunctions::isWhitespace (static_cast<juce::juce_wchar> (static_cast<unsigned char> (ch))); }) };

    if (trimmed.isEmpty() or hasWhitespace)
        return false;

    const auto matchesScheme { std::any_of (schemePrefixes.begin(), schemePrefixes.end(), [&trimmed] (std::string_view p) { return trimmed.startsWith (p); }) };

    if (matchesScheme)
    {
        const auto rest { trimmed.from (text::Repository::schemeSeparator, false) };
        const auto slash { rest.indexOf (text::Repository::pathSeparator) };
        return slash > 0 and slash + 1 < rest.length();
    }

    if (trimmed.startsWith (text::Repository::fileSchemePrefix))
    {
        const auto rest { trimmed.from (text::Repository::schemeSeparator, false) };
        return rest.startsWith (text::Repository::pathPrefix) and rest.length() > 1;
    }

    const auto matchesLocal { std::any_of (pathPrefixes.begin(), pathPrefixes.end(), [&trimmed] (std::string_view p)
                                           { return trimmed.startsWith (p) and trimmed.length() > static_cast<int> (p.size()); }) };

    const auto at { trimmed.indexOf (text::Repository::userSeparator) };
    const auto colon { trimmed.indexOf (Chars::colon) };
    const auto slash { trimmed.indexOf (text::Repository::pathSeparator) };
    const auto matchesScp { at > 0 and colon > at + 1 and colon + 1 < trimmed.length() and (slash < 0 or slash > colon) };

    return matchesLocal or matchesScp;
}

bool TITGitProcessor::isValidBranchName (std::string_view name)
{
    const auto trimmed { jam::String { name }.trim() };

    if (trimmed.isEmpty())
        return false;

    return getOutput (juce::File::getCurrentWorkingDirectory(), getArguments (text::Git::checkBranchName, trimmed)).has_value();
}

jam::String TITGitProcessor::getRepositoryName (std::string_view url)
{
    const jam::String urlString { url };
    const jam::String suffix { text::Repository::repositorySuffix };
    const auto address { urlString.endsWith (suffix) ? urlString.dropLastBytes (suffix.size()) : urlString };

    return address.fromLast (text::Repository::pathSeparator, false).fromLast (text::Repository::userSeparator, false);
}

void TITGitProcessor::setRepositoryDirectory (std::string_view name)
{
    const auto folder { juce::File { jam::PropertyConvert::toString (model.getProperties().getProperty (Id::directory)).toJuceString() }.getChildFile (jam::String { name }.toJuceString()) };

    folder.createDirectory();
    setDirectory (folder);
}

void TITGitProcessor::setDirectory (const juce::File& folder)
{
    const jam::String path { folder.getFullPathName() };

    model.storeValue (titTag, Id::directory, path.c_str(), path.length());
    model.flush();
    addJob();
}

void TITGitProcessor::setGitIgnore() const
{
    const auto ignoreFile { juce::File { jam::PropertyConvert::toString (model.getProperties().getProperty (Id::directory)).toJuceString() }.getChildFile (files::gitIgnore.toString().toJuceString()) };

    if (not ignoreFile.existsAsFile())
        ignoreFile.replaceWithText (BinaryData::getString (files::defaultGitIgnore).toJuceString(), false, false, lineEnding);
}

jam::Strings TITGitProcessor::getInitLines (std::string_view branch, std::string_view remoteUrl)
{
    jam::Strings lines { text::Git::init, getLine ({ text::Git::createBranch, branch }), getLine ({ text::Git::add, files::gitIgnore }), text::Git::commitInitial };

    if (not remoteUrl.empty())
    {
        lines.add (getLine ({ text::Git::remoteAdd, remoteUrl }));
        lines.add (text::Git::fetchAll);
    }

    return lines;
}

void TITGitProcessor::setCloneDirectory (std::string_view url)
{
    const jam::String clonePath { jam::PropertyConvert::toString (model.getProperties().getProperty (Id::clonePath)) };
    const auto folder { clonePath.isNotEmpty() ? juce::File { clonePath.toJuceString() }
                                               : juce::File { jam::PropertyConvert::toString (model.getProperties().getProperty (Id::directory)).toJuceString() }.getChildFile (getRepositoryName (url).toJuceString()) };

    folder.getChildFile (files::dsStore.toString().toJuceString()).deleteFile();
    folder.getChildFile (files::appleDouble.toString().toJuceString()).deleteRecursively();
    folder.createDirectory();
    setDirectory (folder);
}

jam::Strings TITGitProcessor::getCloneLines (std::string_view url)
{
    return jam::Strings { getLine ({ text::Git::clone, url, text::Git::currentFolder }) };
}

jam::Strings TITGitProcessor::getRemoteLines (const jam::Properties& git, std::string_view remoteLine, std::string_view url)
{
    jam::Strings lines { getLine ({ remoteLine, url }), text::Git::fetchAll };

    if (jam::PropertyConvert::toBool (git.getProperty (Id::isUsingLfs)))
        lines.add (text::Git::lfsFetch);

    if (jam::PropertyConvert::toString (git.getProperty (Id::headHash)).isNotEmpty())
    {
        lines.add (text::Git::setHeadAuto);
        lines.add (jam::String { text::Git::setUpstreamOrigin } + jam::String { jam::PropertyConvert::toString (git.getProperty (Id::currentBranch)) });
    }

    return lines;
}

jam::Strings TITGitProcessor::getResetLines (const jam::Properties& git, std::string_view resetLine)
{
    if (jam::PropertyConvert::toBool (git.getProperty (Id::isLfsReady))) return { resetLine, text::Git::lfsCheckout };
    return jam::Strings { resetLine };
}

jam::Strings TITGitProcessor::getMergeAbortLines (const jam::Properties& git)
{
    jam::Strings lines { text::Git::mergeAbort };

    lines.addArray (getResetLines (git, text::Git::resetHard));
    return lines;
}

juce::File TITGitProcessor::getSshKey()
{
    return juce::File::getSpecialLocation (juce::File::userHomeDirectory).getChildFile (files::sshDirectory.toString().toJuceString()).getChildFile (files::sshKey.toString().toJuceString());
}

jam::String TITGitProcessor::getPublicKey()
{
    return jam::String { getSshKey().withFileExtension (text::Git::publicKeyExtension).loadFileAsString() }.trim();
}

bool TITGitProcessor::addSshConfig()
{
    const auto config { getSshKey().getSiblingFile (files::sshConfig.toString().toJuceString()) };
    const jam::String text { config.loadFileAsString() };
    const auto newline { jam::String::charToString (Chars::newline) };

    if (text.contains (text::Setup::addKeysToAgent) and text.contains (text::Setup::identityFile)) return true;
    return config.appendText ((newline + text::Setup::sshConfigBlock + newline).toJuceString(), false, false, lineEnding);
}

void TITGitProcessor::addSshKey (std::string_view email)
{
    const auto key { getSshKey() };
    const jam::String emailString { email };
    const jam::String keyPath { key.getFullPathName() };
    jam::Strings lines { getLine ({ text::Git::sshAdd, keyPath.quoted() }) };

    key.getParentDirectory().createDirectory();

    if (not key.existsAsFile())
        lines.insert (0, getLine ({ text::Git::sshKeygen, emailString.quoted(), text::Git::keyFileOption, keyPath.quoted(), text::Git::emptyPassphrase }));

    run (lines, {});
}

jam::String TITGitProcessor::getShortHash (std::string_view hash)
{
    static constexpr int shortHashLength { 7 };

    return jam::String { hash }.substring (0, static_cast<size_t> (shortHashLength));
}
