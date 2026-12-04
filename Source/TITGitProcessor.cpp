#include "TITGitProcessor.h"
#include "ConfigModel.h"
#include <future>

static constexpr int nullTerminatorBytes { 1 };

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

    directoryAttachment.emplace (*model.getParameter<jam::ParameterText> (titTag, Id::directory), [this] (const juce::var&) { addJob(); });
}

void TITGitProcessor::run (const juce::StringArray& commandLines, const juce::StringArray& fallbackCommandLines)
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
    fetchPool.addJob ([this, generation, directory = juce::File { model.state[Id::directory].toString() }]
    {
        const auto hasRemote { getOutput (directory, jam::ChildProcess::getArguments (text::Git::remote)).value_or (juce::String {}).isNotEmpty() };
        const auto isReachable { not hasRemote or getOutput (directory, jam::ChildProcess::getArguments (text::Git::fetchQuiet)).has_value() ? 1 : 0 };

        if (directoryGeneration.load (std::memory_order_acquire) == generation)
        {
            model.storeValue (titTag, Id::isRemoteReachable, isReachable);
            pool.addJob ([this, generation, directory]
            {
                if (directoryGeneration.load (std::memory_order_acquire) == generation)
                {
                    if (directory.getChildFile (files::gitDirectory).exists())
                        setRepositoryGit (directory);

                    model.storeValue (titTag, Id::isUpdating, 0);
                }
            });
        }
    });
}

void TITGitProcessor::setShellExit()
{
    if (model.getParameter<jam::Parameter<int>> (titTag, Id::isRunning)->getValue() != 0)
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
    static constexpr const char* formatPlaceholder { "%s" };

    if (pendingCommandLines.isEmpty())
    {
        const auto exitCode { model.getParameter<jam::Parameter<int>> (titTag, Id::exitCode)->getValue() };
        const auto finishText { exitCode == 0
                                    ? juce::String::fromUTF8 (text::Footer::consoleDone)
                                    : juce::String::fromUTF8 (text::Footer::consoleFailed).replace (formatPlaceholder, juce::String { exitCode }) };
        const std::string finishLine { std::string { consoleLineBreak } + finishText.toStdString() + std::string { consoleLineBreak } };

        console.addOutput (finishLine);
        model.storeValue (titTag, Id::message, "", 0);
        model.storeValue (titTag, Id::isRunning, 0);
        addJob();
    }
    else
    {
        const auto commandLine { pendingCommandLines[0] };
        const std::string echoLine { std::string { jam::ConsoleDocument::promptPrefix } + commandLine.toStdString() + std::string { consoleLineBreak } };

        pendingCommandLines.remove (0);
        activeCommandLine = console.addOutput (echoLine);
        console.setCommandStatus (activeCommandLine, static_cast<int> (jam::ConsoleView::CommandStatus::running));
        model.storeValue (titTag, Id::message, commandLine.toRawUTF8(), static_cast<int> (commandLine.getNumBytesAsUTF8()));
        console.run (commandLine, model.state[Id::directory].toString());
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

    const std::string abortLine { std::string { consoleLineBreak } + std::string { text::Footer::consoleAborted } + std::string { consoleLineBreak } };

    console.addOutput (abortLine);
    model.storeValue (titTag, Id::isRunning, 0);
    model.storeValue (titTag, Id::message, text::Footer::aborted, static_cast<int> (juce::String { text::Footer::aborted }.getNumBytesAsUTF8()));
    model.flush();
}
void TITGitProcessor::setCommitMessage (const juce::String& message)
{
    juce::File { model.state[Id::directory].toString() }.getChildFile (files::gitDirectory).getChildFile (files::commitMessage).replaceWithText (message, false, false, lineEnding);
}

void TITGitProcessor::addJob()
{
    directoryGeneration.fetch_add (1, std::memory_order_acq_rel);
    model.storeValue (titTag, Id::isCacheReady, 0);
    model.storeValue (jam::Format::toType (Id::history), Id::numCommits, 0);
    pool.addJob ([this, directory = juce::File { model.state[Id::directory].toString() }, count = ConfigModel::getInstance()->getPreference (Id::historyCount).toString()]
    {
        const bool hasGitDirectory { directory.getChildFile (files::gitDirectory).exists() };
        auto historyFuture { std::async (std::launch::async, [this, directory, count, hasGitDirectory]
        {
            return hasGitDirectory ? getHistoryText (directory, count) : std::string {};
        }) };

        setGit (directory);

        const auto historyText { historyFuture.get() };

        if (model.getParameter<jam::Parameter<int>> (gitTag, Id::operation)->getValue() != map::Operation::notRepo)
        {
            if (model.getParameter<jam::Parameter<int>> (gitTag, Id::workingTree)->getValue() == map::WorkingTree::dirty)
                addUnsavedChanges (directory);

            addCommits (historyText, {}, text::Git::showPatch, {});
        }

        addRecord (recordLevel, jam::Format::toType (Id::history), {});
    });
}

std::string TITGitProcessor::getHistoryText (const juce::File& directory, const juce::String& count)
{
    const auto recordSeparator { getSeparator (text::Git::recordSeparator) };
    int numCommits { 0 };

    [[maybe_unused]] auto [exitCode, output] { getResult (directory, getArguments (text::Git::historyLog, count), [this, recordSeparator, &numCommits] (std::string_view chunk)
    {
        numCommits += static_cast<int> (std::count (chunk.begin(), chunk.end(), recordSeparator));
        model.storeValue (jam::Format::toType (Id::history), Id::numCommits, numCommits);
    }) };

    return output;
}

void TITGitProcessor::read (const juce::String& commandLine, const juce::String& argument, const juce::String& path)
{
    pool.addJob ([this, commandLine, argument, path, directory = juce::File { model.state[Id::directory].toString() }]
    {
        const auto space { juce::String::charToString (Chars::space) };

        addCommits (getOutputText (directory, getArguments (jam::Strings::getView (commandLine), argument)), {},
                    path.isEmpty() ? juce::String { text::Git::showPatch } : text::Git::functionPatch + space + argument.quoted(), path);
        addRecord (recordLevel, jam::Format::toType (Id::reading), {});
    });
}

void TITGitProcessor::readIncomingOutgoing (const juce::String& upstream)
{
    pool.addJob ([this, upstream, directory = juce::File { model.state[Id::directory].toString() }]
    {
        const auto space { juce::String::charToString (Chars::space) };

        addCommits (getOutputText (directory, getArguments (text::Git::rangeLog, text::Git::incomingPrefix + upstream)), text::Header::behindMark + space, text::Git::showPatch, {});
        addCommits (getOutputText (directory, getArguments (text::Git::rangeLog, upstream + text::Git::outgoingSuffix)), text::Header::aheadMark + space, text::Git::showPatch, {});
        addRecord (recordLevel, jam::Format::toType (Id::reading), {});
    });
}

void TITGitProcessor::readChanges()
{
    pool.addJob ([this, directory = juce::File { model.state[Id::directory].toString() }]
    {
        addUnsavedChanges (directory);
        addRecord (recordLevel, jam::Format::toType (Id::reading), {});
    });
}
void TITGitProcessor::readConflicts (const juce::StringArray& labels)
{
    pool.addJob ([this, labels, directory = juce::File { model.state[Id::directory].toString() }]
    {
        for (const auto& record : juce::StringArray::fromLines (getOutput (directory, jam::ChildProcess::getArguments (text::Git::status)).value_or (juce::String {})))
            if (record.startsWith (text::Git::unmergedRecordTypes))
                addConflictFile (record, labels);

        addRecord (recordLevel, jam::Format::toType (Id::conflict), {});
    });
}

void TITGitProcessor::readBranches()
{
    pool.addJob ([this, directory = juce::File { model.state[Id::directory].toString() }]
    {
        const auto tab { juce::String::charToString (Chars::tab) };
        const auto base { getOutput (directory, jam::ChildProcess::getArguments (text::Git::mergeBase)).value_or (juce::String {}) };
        auto lines (juce::StringArray::fromLines (getOutput (directory, jam::ChildProcess::getArguments (text::Git::branches)).value_or (juce::String {})));

        std::stable_partition (lines.begin(), lines.end(), [&tab] (const juce::String& line) { return juce::StringArray::fromTokens (line, tab, {})[currentField].trim().isNotEmpty(); });

        for (const auto& line : lines)
            addBranch (directory, line, base);

        addRecord (recordLevel, jam::Format::toType (Id::branches), {});
    });
}

void TITGitProcessor::readRebase (const juce::String& range)
{
    pool.addJob ([this, range, directory = juce::File { model.state[Id::directory].toString() }]
    {
        const auto output { getOutputText (directory, getArguments (text::Git::rebaseLog, range)) };

        for (const auto record : getRecords (output))
        {
            const auto fields (getFields (record));

            addRecord (recordLevel, jam::Format::toType (Id::commit),
                       { { Id::id, fields[hashField] }, { Id::shortHash, getShortHash (fields[hashField]) }, { Id::value, fields[valueField] }, { Id::attribute, text::Rebase::pick }, { Id::text, fields[messageField] } });
        }

        addRecord (recordLevel, jam::Format::toType (Id::rebase), {});
    });
}

void TITGitProcessor::readVersions (const juce::StringArray& patchLines)
{
    for (size_t index { 0 }; index < versions.size(); ++index)
    {
        versions.at (index).clearHistory();

        if (patchLines[static_cast<int> (index)].isNotEmpty())
            versions.at (index).run (patchLines[static_cast<int> (index)], model.state[Id::directory].toString());
    }
}

void TITGitProcessor::setRecords()
{
    juce::StringArray names;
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

            jassert (terminator != end);

            if (terminator == end)
                break;

            const juce::String name { juce::String::CharPointerType (cursor), juce::String::CharPointerType (terminator) };
            const auto isRowName { names.size() >= firstRowName and (names.size() - firstRowName) % namesPerRow == 0 };

            cursor = terminator + nullTerminatorBytes;

            if (isRowName and name.isEmpty())
            {
                const auto record { getRecord (names) };

                if (feedCompletion.contains (record.getType()))
                {
                    if (record.getNumProperties() > 0)
                        pendingRecords.appendChild (record, nullptr);

                    feedCompletion.get (record.getType());
                }
                else if (names[levelName].getIntValue() == childLevel)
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
        feedCompletion.add (jam::Format::toType (type), [this] (const juce::Identifier& id)
        {
            setChildren (model.state.getChildWithName (id), pendingRecords);
        });

    feedCompletion.add (jam::Format::toType (Id::history), [this] (const juce::Identifier& id)
    {
        setChildren (model.state.getChildWithName (id), pendingRecords);
        model.storeValue (titTag, Id::isCacheReady, 1);
    });

    feedCompletion.add (jam::Format::toType (Id::metadataStub), [this] (const juce::Identifier&)
    {
        if (pendingRecords.getNumChildren() > 0)
        {
            const auto record { pendingRecords.getChild (0) };
            auto stub { model.state.getChildWithName (jam::Format::toType (Id::metadataStub)) };

            pendingRecords.removeAllChildren (nullptr);
            stub.setProperty (Id::badge, record.getProperty (Id::badge), nullptr);
            stub.setProperty (Id::path, record.getProperty (Id::path), nullptr);
            stub.setProperty (Id::fileType, record.getProperty (Id::fileType), nullptr);
            stub.setProperty (Id::sizeInfo, record.getProperty (Id::sizeInfo), nullptr);
            stub.setProperty (Id::isActive, true, nullptr);
            patch.clearHistory();
        }
    });

    feedCompletion.add (jam::Format::toType (Id::splitPreviewText), [this] (const juce::Identifier&)
    {
        if (pendingRecords.getNumChildren() > 0)
        {
            const auto text { pendingRecords.getChild (0).getProperty (Id::text).toString() };

            pendingRecords.removeAllChildren (nullptr);
            model.state.getChildWithName (jam::Format::toType (Id::metadataStub)).setProperty (Id::isActive, false, nullptr);
            model.state.setProperty (Id::splitPreviewText, text, nullptr);
        }
    });

    feedCompletion.add (jam::Format::toType (Id::previewCommand), [this] (const juce::Identifier&)
    {
        if (pendingRecords.getNumChildren() > 0)
        {
            const auto cmd { pendingRecords.getChild (0).getProperty (Id::command).toString() };

            pendingRecords.removeAllChildren (nullptr);
            model.state.getChildWithName (jam::Format::toType (Id::metadataStub)).setProperty (Id::isActive, false, nullptr);
            model.state.setProperty (Id::splitPreviewText, juce::String {}, nullptr);
            patch.clearHistory();
            patch.run (cmd, model.state[Id::directory].toString());
        }
    });

    feedCompletion.add (jam::Format::toType (Id::commitFiles), [this] (const juce::Identifier&)
    {
        if (pendingRecords.getNumChildren() > 0)
        {
            auto loaded { pendingRecords.getChild (0) };
            const auto hash { loaded.getProperty (Id::id).toString() };

            pendingRecords.removeAllChildren (nullptr);

            for (const auto& sourceId : { Id::history, Id::reading })
            {
                auto source { model.state.getChildWithName (jam::Format::toType (sourceId)) };

                for (int index { 0 }; index < source.getNumChildren(); ++index)
                {
                    auto commit { source.getChild (index) };

                    if (commit.getProperty (Id::id).toString().compare (hash) == 0)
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

void TITGitProcessor::setChildren (juce::ValueTree target, juce::ValueTree source)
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

void TITGitProcessor::addRecord (int level, const juce::Identifier& type, const juce::NamedValueSet& rows)
{
    int numBytes { static_cast<int> (juce::String { level }.getNumBytesAsUTF8() + type.toString().getNumBytesAsUTF8()) + (namesPerRow + 1) * nullTerminatorBytes };

    for (const auto& row : rows)
        numBytes += static_cast<int> (row.name.toString().getNumBytesAsUTF8() + row.value.toString().getNumBytesAsUTF8()) + namesPerRow * nullTerminatorBytes;

    jassert (numBytes <= records.getFreeSpace());

    if (numBytes <= records.getFreeSpace())
    {
        records.writeString (juce::String { level });
        records.writeString (type.toString());

        for (const auto& row : rows)
        {
            records.writeString (row.name.toString());
            records.writeString (row.value.toString());
        }

        records.writeString ({});

        if (feedCompletion.contains (type))
            flushRecords();
    }
}

void TITGitProcessor::flushRecords()
{
    records.flush();
    model.storeValue (titTag, Id::numRecords, model.getParameter<jam::Parameter<int>> (titTag, Id::numRecords)->getValue() + 1);
}

void TITGitProcessor::addUnsavedChanges (const juce::File& directory)
{
    const auto emptyFile { directory.getChildFile (files::gitDirectory).getChildFile (files::emptyFile) };
    auto untrackedFuture { std::async (std::launch::async, [directory]
    {
        return juce::StringArray::fromLines (juce::String { getOutputText (directory, jam::ChildProcess::getArguments (text::Git::untrackedFiles)) }.trim());
    }) };
    auto entries { getFileEntries (getOutputText (directory, jam::ChildProcess::getArguments (text::Git::changesCounts))) };
    const auto untracked (untrackedFuture.get());

    emptyFile.create();

    for (const auto& path : untracked)
    {
        if (path.isNotEmpty())
            entries.push_back ({ text::Git::statusAdded, path, {}, text::Reading::addedMark, "0", false });
    }

    if (not entries.empty())
    {
        const auto [insertions, deletions] { getDiffTotals (entries) };

        addRecord (recordLevel, jam::Format::toType (Id::commit),
                   { { Id::id, juce::String {} },
                     { Id::shortHash, text::Reading::unsavedBadge },
                     { Id::parents, juce::String {} },
                     { Id::author, juce::String {} },
                     { Id::email, juce::String {} },
                     { Id::isoDate, juce::String {} },
                     { Id::relativeDate, "now" },
                     { Id::refs, juce::String {} },
                     { Id::subject, text::Reading::unsavedChanges },
                     { Id::body, juce::String {} },
                     { Id::hasBody, 0 },
                     { Id::filesChanged, static_cast<int> (entries.size()) },
                     { Id::insertions, insertions },
                     { Id::deletions, deletions },
                     { Id::isUnsaved, 1 },
                     { Id::attribute, "now" },
                     { Id::value, text::Reading::unsavedChanges },
                     { Id::patch, text::Git::changes },
                     { Id::selectedIndex, 0 } });
        addFileEntries (entries, text::Git::changes);
    }
}

void TITGitProcessor::addCommits (std::string_view output, const juce::String& attributePrefix, const juce::String& patchLine, const juce::String& path)
{
    const auto space { juce::String::charToString (Chars::space) };

    for (const auto record : getRecords (output))
    {
        const auto fields (getFields (record));

        if (fields.size() >= numCommitFields)
        {
            const auto commitLine { patchLine + space + fields[hashField] };
            const auto entries { path.isEmpty() ? getFileEntries (getBody (record)) : std::vector<FileEntry> {} };
            const auto [insertions, deletions] { getDiffTotals (entries) };
            const auto bodyText { fields[bodyField].trim() };

            addRecord (recordLevel, jam::Format::toType (Id::commit),
                       { { Id::id, fields[hashField] },
                         { Id::shortHash, fields[shortHashLogField] },
                         { Id::parents, fields[parentsField] },
                         { Id::author, fields[authorLogField] },
                         { Id::email, fields[emailField] },
                         { Id::isoDate, fields[dateField] },
                         { Id::relativeDate, fields[relativeDateField] },
                         { Id::refs, fields[refsField] },
                         { Id::subject, fields[subjectLogField] },
                         { Id::body, bodyText },
                         { Id::hasBody, bodyText.isNotEmpty() ? 1 : 0 },
                         { Id::filesChanged, static_cast<int> (entries.size()) },
                         { Id::insertions, insertions },
                         { Id::deletions, deletions },
                         { Id::isUnsaved, 0 },
                         { Id::attribute, attributePrefix + juce::Time::fromISO8601 (fields[dateField]).formatted (text::Reading::dateFormat) },
                         { Id::value, fields[shortHashLogField] + space + fields[subjectLogField] },
                         { Id::patch, commitLine },
                         { Id::selectedIndex, 0 } });

            if (path.isEmpty())
                addFileEntries (entries, commitLine);
            else
                addRecord (childLevel, jam::Format::toType (Id::file),
                           { { Id::id, path }, { Id::value, path }, { Id::status, text::Git::statusModified }, { Id::patch, commitLine } });
        }
    }
}
void TITGitProcessor::addFiles (std::string_view counts, const juce::String& patchLine)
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

void TITGitProcessor::addFileEntries (const std::vector<FileEntry>& entries, const juce::String& patchLine)
{
    const auto space { juce::String::charToString (Chars::space) };

    for (const auto& entry : entries)
    {
        const auto stats { entry.isBinary ? juce::String { text::Reading::binaryFileBadge }
                                          : text::Reading::addedMark + entry.added + space + text::Reading::deletedMark + entry.deleted };

        addRecord (childLevel, jam::Format::toType (Id::file),
                   { { Id::id, entry.path },
                     { Id::value, entry.path },
                     { Id::status, entry.status },
                     { Id::oldPath, entry.oldPath },
                     { Id::added, entry.added },
                     { Id::deleted, entry.deleted },
                     { Id::isBinary, entry.isBinary ? 1 : 0 },
                     { Id::attribute, stats },
                     { Id::patch, juce::StringArray { patchLine, text::Git::pathOption, entry.path.quoted() }.joinIntoString (space) } });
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
    std::unordered_map<std::string, size_t> indexByPath;
    const auto tab { juce::String::charToString (Chars::tab) };

    for (const auto& line : juce::StringArray::fromLines (jam::Strings::fromView (body).trim()))
    {
        if (line.startsWithChar (Chars::colon))
        {
            const auto parts (juce::StringArray::fromTokens (line, tab, {}));

            if (parts.size() >= 2)
            {
                const auto meta (juce::StringArray::fromTokens (parts[0], false));
                const auto rawStatus { meta.size() > statusMetaIndex ? meta[statusMetaIndex] : juce::String { text::Git::statusModified } };
                const auto status { rawStatus.substring (0, 1) };
                const auto isRename { status.compare (text::Git::statusRenamed) == 0 and parts.size() >= 3 };
                const auto filePath { isRename ? parts[2] : parts[1] };
                const auto oldFilePath { isRename ? parts[1] : juce::String {} };

                indexByPath[filePath.toStdString()] = entries.size();
                entries.push_back ({ status, filePath, oldFilePath, zeroCount, zeroCount, false });
            }
        }
        else
        {
            const auto fields (juce::StringArray::fromTokens (line, tab, {}));

            if (fields.size() == numCountFields)
            {
                const auto isBin { fields[addedField].compare (binaryCountMarker) == 0 and fields[deletedField].compare (binaryCountMarker) == 0 };
                auto filePath { fields[pathField] };
                const auto arrowIdx { filePath.indexOf (renameArrow) };

                if (arrowIdx >= 0)
                {
                    const auto braceOpen { filePath.indexOfChar (Chars::openBrace) };
                    const auto braceClose { filePath.indexOfChar (Chars::closeBrace) };

                    if (braceOpen >= 0 and braceClose > braceOpen)
                        filePath = filePath.substring (0, braceOpen) + filePath.substring (arrowIdx + renameArrowLength, braceClose) + filePath.substring (braceClose + 1);
                    else
                        filePath = filePath.substring (arrowIdx + renameArrowLength);
                }

                if (const auto existingEntry { indexByPath.find (filePath.toStdString()) }; existingEntry != indexByPath.end())
                {
                    const auto& [matchedPath, entryIndex] { *existingEntry };

                    entries.at (entryIndex).added = isBin ? zeroCount : fields[addedField];
                    entries.at (entryIndex).deleted = isBin ? zeroCount : fields[deletedField];
                    entries.at (entryIndex).isBinary = isBin;
                }
                else
                {
                    indexByPath[filePath.toStdString()] = entries.size();
                    entries.push_back ({ text::Git::statusModified, filePath, {}, isBin ? zeroCount : fields[addedField], isBin ? zeroCount : fields[deletedField], isBin });
                }
            }
        }
    }

    return entries;
}

void TITGitProcessor::readCommitFiles (const juce::String& hash)
{
    if (hash.isNotEmpty())
    {
        pool.addJob ([this, hash, directory = juce::File { model.state[Id::directory].toString() }]
        {
            const auto space { juce::String::charToString (Chars::space) };
            const auto entries { getFileEntries (getOutputText (directory, getArguments (text::Git::commitFiles, hash))) };
            const auto [insertions, deletions] { getDiffTotals (entries) };
            const auto commitLine { juce::String { text::Git::showPatch } + space + hash };

            addRecord (recordLevel, jam::Format::toType (Id::commit),
                       { { Id::id, hash },
                         { Id::filesChanged, static_cast<int> (entries.size()) },
                         { Id::insertions, insertions },
                         { Id::deletions, deletions } });
            addFileEntries (entries, commitLine);
            addRecord (recordLevel, jam::Format::toType (Id::commitFiles), {});
        });
    }
}

void TITGitProcessor::readAllFiles (const juce::String& rev)
{
    pool.addJob ([this, rev, directory = juce::File { model.state[Id::directory].toString() }]
    {
        const auto target { rev.isEmpty() ? juce::String { text::Git::headName } : rev };
        const auto output { getOutputText (directory, getArguments (text::Git::lsTree, target)) };

        for (const auto& path : juce::StringArray::fromLines (jam::Strings::fromView (output).trim()))
        {
            if (path.isNotEmpty())
                addRecord (recordLevel, jam::Format::toType (Id::file),
                           { { Id::id, path }, { Id::value, path }, { Id::status, juce::String {} } });
        }

        addRecord (recordLevel, jam::Format::toType (Id::allFiles), {});
    });
}

void TITGitProcessor::readFileHistory (const juce::String& path)
{
    pool.addJob ([this, path, count = ConfigModel::getInstance()->getPreference (Id::historyCount).toString(), directory = juce::File { model.state[Id::directory].toString() }]
    {
        auto args { getArguments (text::Git::fileHistoryLog, count) };

        args.add (std::string_view { text::Git::pathOption });
        args.add (path.toStdString());
        addCommits (getOutputText (directory, args), {}, text::Git::showPatch, {});
        addRecord (recordLevel, jam::Format::toType (Id::reading), {});
    });
}

void TITGitProcessor::readCompare (const juce::String& hash, bool isDirty)
{
    pool.addJob ([this, hash, isDirty, directory = juce::File { model.state[Id::directory].toString() }]
    {
        const auto space { juce::String::charToString (Chars::space) };
        auto args { getArguments (text::Git::compareCounts, hash) };

        if (not isDirty)
            args.add (std::string_view { text::Git::headName });

        const auto entries { getFileEntries (getOutputText (directory, args)) };
        const auto [insertions, deletions] { getDiffTotals (entries) };
        const auto diffBase { isDirty ? juce::String { text::Git::compareDiff } + space + hash
                                      : juce::String { text::Git::compareDiff } + space + hash + space + text::Git::headName };

        addRecord (recordLevel, jam::Format::toType (Id::commit),
                   { { Id::id, hash },
                     { Id::shortHash, getShortHash (hash) },
                     { Id::subject, juce::String { text::Reading::compareBadge }
                                        .replaceFirstOccurrenceOf (text::Reading::hashPlaceholder, getShortHash (hash))
                                        .replaceFirstOccurrenceOf (text::Reading::hashPlaceholder, isDirty ? text::Reading::unsavedBadge : text::Git::headName) },
                     { Id::filesChanged, static_cast<int> (entries.size()) },
                     { Id::insertions, insertions },
                     { Id::deletions, deletions },
                     { Id::isUnsaved, isDirty ? 1 : 0 },
                     { Id::patch, diffBase },
                     { Id::selectedIndex, 0 } });
        addFileEntries (entries, diffBase);
        addRecord (recordLevel, jam::Format::toType (Id::reading), {});
    });
}

void TITGitProcessor::readFilePreview (int minSplitDiffWidth)
{
    const auto commit { TITModel::getActiveCommit (model.state) };
    const auto file { TITModel::getActiveFile (model.state) };

    if (commit.isValid() and file.isValid())
    {
        const auto hash { commit.getProperty (Id::id).toString() };
        const auto path { file.getProperty (Id::id).toString() };
        const auto isUnsaved { static_cast<int> (commit.getProperty (Id::isUnsaved, 0)) != 0 };
        const auto isUntracked { isUnsaved and file.getProperty (Id::added).toString().compare (text::Reading::addedMark) == 0 };
        const auto isCompare { static_cast<bool> (model.state.getProperty (Id::isCompareMode, false)) };
        const auto isDirty { static_cast<int> (model.state.getChildWithName (jam::Format::toType (Id::git)).getProperty (Id::workingTree)) == map::WorkingTree::dirty };
        const auto isFullFile { static_cast<bool> (model.state.getProperty (Id::isFullFileMode, false)) };
        const auto isIgnoreWhitespace { static_cast<bool> (model.state.getProperty (Id::isIgnoreWhitespace, false)) };
        const auto isBinary { static_cast<int> (file.getProperty (Id::isBinary, 0)) != 0 };
        const auto viewerWidth { static_cast<int> (model.state.getProperty (Id::viewerWidth, 0)) };
        const auto isSplit { not isFullFile and static_cast<bool> (model.state.getProperty (Id::isSplitDiff, true)) and viewerWidth >= minSplitDiffWidth };
        const auto directory { juce::File { model.state[Id::directory].toString() } };
        const auto myId { ++previewRequestId };

        pool.addJob ([this, myId, directory, hash, path, isUnsaved, isUntracked, isCompare, isDirty, isFullFile, isIgnoreWhitespace, isBinary, isSplit, viewerWidth]
        {
            if (previewRequestId.load() == myId)
            {
                juce::int64 fileBytes { 0 };

                if (isUnsaved or isUntracked)
                    fileBytes = directory.getChildFile (path).getSize();
                else if (hash.isNotEmpty() and path.isNotEmpty())
                    fileBytes = getOutput (directory, getArguments (text::Git::catFileSize, hash + ":" + path)).value_or ("0").getLargeIntValue();

                const auto isLarge { fileBytes > maxPreviewBytes };

                if (isBinary or isLarge)
                {
                    const auto badge { isBinary ? juce::String { text::Reading::binaryFileBadge } : juce::String { text::Reading::largeFileBadge } };
                    const auto ext { juce::File { path }.getFileExtension().toUpperCase() };

                    addRecord (recordLevel, jam::Format::toType (Id::metadataStub),
                               { { Id::badge, badge },
                                 { Id::path, path },
                                 { Id::fileType, ext.isEmpty() ? juce::String { "FILE" } : ext },
                                 { Id::sizeInfo, getSizeText (fileBytes) } });
                }
                else if (isFullFile and (isUnsaved or isUntracked))
                {
                    const auto content { directory.getChildFile (path).loadFileAsString() };
                    const auto lineCount { juce::StringArray::fromLines (content).size() };

                    if (lineCount > maxPreviewLines)
                    {
                        const auto ext { juce::File { path }.getFileExtension().toUpperCase() };

                        addRecord (recordLevel, jam::Format::toType (Id::metadataStub),
                                   { { Id::badge, juce::String { text::Reading::largeFileBadge } },
                                     { Id::path, path },
                                     { Id::fileType, ext.isEmpty() ? juce::String { "FILE" } : ext },
                                     { Id::sizeInfo, getSizeText (fileBytes) } });
                    }
                    else
                    {
                        addRecord (recordLevel, jam::Format::toType (Id::splitPreviewText), { { Id::text, content } });
                    }
                }
                else if (isSplit and not isFullFile)
                {
                    const auto cmd { getPreviewLine (directory, hash, path, isUnsaved, isUntracked, isCompare, isDirty, isFullFile, isIgnoreWhitespace) };
                    const auto output { getOutputText (directory, jam::ChildProcess::getArguments (jam::Strings::getView (cmd))) };
                    const auto lineCount { static_cast<int> (std::count (output.begin(), output.end(), static_cast<char> (Chars::newline))) };

                    if (lineCount > maxPreviewLines)
                    {
                        const auto ext { juce::File { path }.getFileExtension().toUpperCase() };

                        addRecord (recordLevel, jam::Format::toType (Id::metadataStub),
                                   { { Id::badge, juce::String { text::Reading::largeFileBadge } },
                                     { Id::path, path },
                                     { Id::fileType, ext.isEmpty() ? juce::String { "FILE" } : ext },
                                     { Id::sizeInfo, getSizeText (fileBytes) } });
                    }
                    else
                    {
                        addRecord (recordLevel, jam::Format::toType (Id::splitPreviewText),
                                   { { Id::text, jam::Strings::fromView (getSplitDiff (output, viewerWidth)) } });
                    }
                }
                else
                {
                    const auto cmd { getPreviewLine (directory, hash, path, isUnsaved, isUntracked, isCompare, isDirty, isFullFile, isIgnoreWhitespace) };

                    addRecord (recordLevel, jam::Format::toType (Id::previewCommand), { { Id::command, cmd } });
                }
            }
        });
    }
}

juce::String TITGitProcessor::getPreviewLine (const juce::File& directory, const juce::String& hash, const juce::String& path,
                                              bool isUnsaved, bool isUntracked, bool isCompare, bool isDirty,
                                              bool isFullFile, bool isIgnoreWhitespace)
{
    const auto space { juce::String::charToString (Chars::space) };
    const auto ws { isIgnoreWhitespace ? space + text::Git::ignoreWhitespaceOption : juce::String {} };

    if (isFullFile)
        return juce::String { text::Git::showStage } + space + (hash + ":" + path).quoted();

    if (isCompare)
    {
        const auto target { isDirty ? juce::String {} : space + text::Git::headName };

        return juce::String { text::Git::compareDiff } + ws + space + hash + target + space + text::Git::pathOption + space + path.quoted();
    }

    if (isUntracked)
    {
        const auto emptyFile { directory.getChildFile (files::gitDirectory).getChildFile (files::emptyFile) };

        return juce::StringArray { text::Git::untrackedPatch, emptyFile.getRelativePathFrom (directory).quoted(), path.quoted() }.joinIntoString (space);
    }

    if (isUnsaved)
        return juce::String { text::Git::changes } + ws + space + text::Git::pathOption + space + path.quoted();

    return juce::String { text::Git::showPatch } + ws + space + hash + space + text::Git::pathOption + space + path.quoted();
}

juce::String TITGitProcessor::getSizeText (juce::int64 bytes)
{
    static constexpr juce::int64 kibibyte { 1024 };
    static constexpr juce::int64 mebibyte { kibibyte * kibibyte };

    if (bytes >= mebibyte)
        return juce::String (static_cast<double> (bytes) / static_cast<double> (mebibyte), 2) + " MB";

    if (bytes >= kibibyte)
        return juce::String (static_cast<double> (bytes) / static_cast<double> (kibibyte), 1) + " KB";

    return juce::String { bytes } + " B";
}

std::string TITGitProcessor::getSplitDiff (std::string_view unifiedDiff, int totalWidth)
{
    static constexpr int minSplitColumnWidth { 20 };
    static constexpr int splitSeparatorWidth { 3 };

    const int colWidth { juce::jmax (minSplitColumnWidth, (totalWidth - splitSeparatorWidth) / 2) };
    const std::string csi { Chars::csiIntroducer };
    const std::string resetSeq { csi + "0m" };
    const std::string redSeq { csi + "31m" };
    const std::string greenSeq { csi + "32m" };
    const std::string cyanSeq { csi + "36m" };
    const std::string boldSeq { csi + "1m" };
    const std::string sep { std::string { static_cast<char> (Chars::space) } + Chars::boxVertical + static_cast<char> (Chars::space) };

    std::string result;
    std::vector<std::string> removed;
    std::vector<std::string> added;

    auto stripAnsi = [] (std::string_view line) -> std::string
    {
        std::string clean;
        clean.reserve (line.size());

        for (size_t index { 0 }; index < line.size(); ++index)
        {
            if (line.at (index) == Chars::csiIntroducer[0] and index + 1 < line.size() and line.at (index + 1) == Chars::csiIntroducer[1])
            {
                index += 2;

                while (index < line.size() and line.at (index) != static_cast<char> (Chars::lowerM))
                    ++index;
                while (index < line.size() and line.at (index) != static_cast<char> (Chars::lowerM))
                    ++index;
            }
            else
            {
                clean.push_back (line.at (index));
            }
        }

        return clean;
    };

    auto padOrClip = [colWidth] (std::string_view text) -> std::string
    {
        std::string out { text.substr (0, static_cast<size_t> (colWidth)) };

        if (static_cast<int> (out.size()) < colWidth)
            out.append (static_cast<size_t> (colWidth - static_cast<int> (out.size())), static_cast<char> (Chars::space));

        return out;
    };

    auto flushPair = [&removed, &added, &result, &padOrClip, &redSeq, &greenSeq, &resetSeq, &sep, colWidth]
    {
        const auto count { std::max (removed.size(), added.size()) };

        for (size_t index { 0 }; index < count; ++index)
        {
            const auto left { index < removed.size() ? padOrClip (removed.at (index)) : std::string (static_cast<size_t> (colWidth), static_cast<char> (Chars::space)) };
            const auto right { index < added.size() ? padOrClip (added.at (index)) : std::string (static_cast<size_t> (colWidth), static_cast<char> (Chars::space)) };

            if (index < removed.size())
                result += redSeq + left + resetSeq;
            else
                result += left;

            result += sep;

            if (index < added.size())
                result += greenSeq + right + resetSeq;
            else
                result += right;

            result.push_back (static_cast<char> (Chars::newline));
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

        if (not line.empty() and line.at (0) == static_cast<char> (Chars::dash) and not (line.size() >= 3 and line.at (1) == static_cast<char> (Chars::dash) and line.at (2) == static_cast<char> (Chars::dash)))
            removed.push_back (line);
        else if (not line.empty() and line.at (0) == static_cast<char> (Chars::plus) and not (line.size() >= 3 and line.at (1) == static_cast<char> (Chars::plus) and line.at (2) == static_cast<char> (Chars::plus)))
            added.push_back (line);
        else
        {
            flushPair();

            if (line.size() >= 2 and line.at (0) == static_cast<char> (Chars::at) and line.at (1) == static_cast<char> (Chars::at))
                result += cyanSeq + line + resetSeq + static_cast<char> (Chars::newline);
            else if (line.rfind ("diff ", 0) == 0 or line.rfind ("--- ", 0) == 0 or line.rfind ("+++ ", 0) == 0)
                result += boldSeq + line + resetSeq + static_cast<char> (Chars::newline);
        }

        pos = end == std::string_view::npos ? unifiedDiff.size() : end + 1;
    }

    flushPair();
    return result;
}

void TITGitProcessor::addConflictFile (const juce::String& record, const juce::StringArray& labels)
{
    const auto space { juce::String::charToString (Chars::space) };
    const auto colon { juce::String::charToString (Chars::colon) };
    const auto newline { juce::String::charToString (Chars::newline) };
    const auto fields (juce::StringArray::fromTokens (record, false));
    const auto path { fields.joinIntoString (space, unmergedPathField) };

    addRecord (recordLevel, jam::Format::toType (Id::file), { { Id::id, path }, { Id::value, path }, { Id::attribute, text::Conflict::unmarked }, { Id::selectedIndex, noVersion } });

    for (int version { 0 }; version < numVersions; ++version)
    {
        const juce::String stage { version + firstStage };
        const auto isPresent { not fields[firstStageHashField + version].containsOnly (text::Git::zeroHash) };

        addRecord (childLevel, jam::Format::toType (Id::version),
                   { { Id::value, isPresent ? labels[version] : juce::String { text::Conflict::deleted }.replace (text::Reading::hashPlaceholder, labels[version]) },
                     { Id::patch, isPresent ? text::Git::showStage + space + (colon + stage + colon + path).quoted() : juce::String {} },
                     { Id::commandLines, isPresent ? text::Git::checkoutStage + stage + space + text::Git::pathOption + space + path.quoted() + newline + text::Git::add + space + path.quoted()
                                                   : text::Git::remove + space + path.quoted() } });
    }
}

void TITGitProcessor::addBranch (const juce::File& directory, const juce::String& record, const juce::String& base)
{
    const auto space { juce::String::charToString (Chars::space) };
    const auto fields (juce::StringArray::fromTokens (record, juce::String::charToString (Chars::tab), {}));
    const auto isCurrent { fields[currentField].trim().isNotEmpty() };
    const auto tracking { fields[upstreamField].isEmpty() ? juce::String { text::Branch::local }
                                                          : fields[trackField].isEmpty() ? juce::String { text::Branch::synced } : fields[trackField] };
    const auto pushedCount { base.isEmpty() ? 0
                                            : getOutput (directory, getArguments (text::Git::countCommits, fields[nameField] + text::Git::rangeSeparator + base)).value_or (juce::String {}).getIntValue() };

    addRecord (recordLevel, jam::Format::toType (Id::branch),
               { { Id::id, fields[nameField] },
                 { Id::value, fields[nameField] },
                 { Id::attribute, isCurrent ? juce::String::fromUTF8 (text::Branch::currentMark) + space + tracking : tracking },
                 { Id::text, getBranchDetails (fields, isCurrent) },
                 { Id::isCurrent, isCurrent ? 1 : 0 },
                 { Id::pushedCount, pushedCount } });
}

juce::String TITGitProcessor::getBranchDetails (const juce::StringArray& fields, bool isCurrent)
{
    const auto upstream { fields[upstreamField].isEmpty() ? juce::String { text::Branch::upstreamNone }
                                                          : juce::String { text::Branch::upstream }.replaceFirstOccurrenceOf (text::Reading::hashPlaceholder, fields[upstreamField])
                                                                                                   .replaceFirstOccurrenceOf (text::Reading::hashPlaceholder, fields[trackField].isEmpty() ? juce::String { text::Branch::synced } : fields[trackField]) };
    const juce::StringArray lines {
        text::Branch::heading,
        juce::String { text::Branch::name }.replaceFirstOccurrenceOf (text::Reading::hashPlaceholder, fields[nameField]),
        juce::String::fromUTF8 (isCurrent ? text::Branch::statusCurrent : text::Branch::statusOther),
        upstream,
        juce::String {},
        text::Branch::tipHeading,
        juce::String { text::Branch::hash }.replaceFirstOccurrenceOf (text::Reading::hashPlaceholder, fields[shortHashField]),
        juce::String { text::Branch::author }.replaceFirstOccurrenceOf (text::Reading::hashPlaceholder, fields[authorField]),
        juce::String { text::Branch::date }.replaceFirstOccurrenceOf (text::Reading::hashPlaceholder, fields[commitDateField]),
        juce::String {},
        fields[subjectField],
    };
    return lines.joinIntoString (juce::String::charToString (Chars::newline));
}

void TITGitProcessor::storeValue (const juce::Identifier& id, int value) const
{
    model.storeValue (gitTag, id, value);
}

void TITGitProcessor::storeValue (const juce::Identifier& id, const juce::String& text) const
{
    model.storeValue (gitTag, id, text.toRawUTF8(), static_cast<int> (text.getNumBytesAsUTF8()));
}

juce::File TITGitProcessor::getRepositoryDirectory (const juce::File& directory)
{
    for (auto folder { directory };; folder = folder.getParentDirectory())
    {
        if (folder.getChildFile (files::gitDirectory).exists()) return folder;
        if (folder.isRoot()) return directory;
    }
}

void TITGitProcessor::setGit (const juce::File& directory) const
{
    const auto gitEnvironment { getGitEnvironment (directory) };
    const auto isRepository { gitEnvironment == map::GitEnvironment::ready and directory.getChildFile (files::gitDirectory).exists() };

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

int TITGitProcessor::getGitEnvironment (const juce::File& directory)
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
    juce::ignoreUnused (directory);
    const auto isTestSetup { juce::SystemStats::getEnvironmentVariable (text::Git::testSetupVariable, {}).compare (text::Git::testSetupValue) == 0 };
    const std::array<std::pair<bool, int>, 4> gitEnvironments { {
        { isTestSetup, map::GitEnvironment::needsSetup },
        { not binaries.first, map::GitEnvironment::missingGit },
        { not binaries.second, map::GitEnvironment::missingSsh },
        { not hasSshKey(), map::GitEnvironment::needsSetup },
    } };

    return getFirstMatch (gitEnvironments, map::GitEnvironment::ready);
}

bool TITGitProcessor::hasSshKey()
{
    const auto keyTypes (juce::StringArray::fromTokens (text::Git::sshKeyTypes, false));
    const auto keys (juce::File::getSpecialLocation (juce::File::userHomeDirectory).getChildFile (files::sshDirectory).findChildFiles (juce::File::findFiles, false));

    return std::any_of (keys.begin(), keys.end(), [&keyTypes] (const juce::File& key)
    {
        return not key.hasFileExtension (text::Git::publicKeyExtension)
           and std::any_of (keyTypes.begin(), keyTypes.end(), [&key] (const juce::String& keyType) { return key.getFileName().contains (keyType); });
    });
}

static std::optional<juce::String> getStatusHeader (const juce::StringArray& records, std::string_view prefix)
{
    const auto prefixText { jam::Strings::fromView (prefix) };

    for (const auto& record : records)
        if (record.startsWith (prefixText))
            return record.substring (prefixText.length()).trim();

    return std::nullopt;
}

static std::optional<std::pair<int, int>> getStatusAheadBehind (const juce::StringArray& records)
{
    static constexpr std::string_view abPrefix { "# branch.ab " };
    static constexpr int numCounts { 2 };

    if (const auto value { getStatusHeader (records, abPrefix) }; value.has_value())
    {
        const auto tokens (juce::StringArray::fromTokens (*value, false));

        if (tokens.size() == numCounts)
            return std::pair<int, int> { std::abs (tokens[0].getIntValue()), std::abs (tokens[1].getIntValue()) };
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

    const juce::String changedRecordTypes { text::Git::changedRecordTypes };
    const auto gitDirectory { directory.getChildFile (files::gitDirectory) };
    const bool hasStashRef { not gitDirectory.isDirectory()
                             or gitDirectory.getChildFile ("refs/stash").exists()
                             or gitDirectory.getChildFile ("logs/refs/stash").exists() };

    auto remoteFuture { std::async (std::launch::async, [directory]
    {
        const auto hasRemote { getOutput (directory, jam::ChildProcess::getArguments (text::Git::remote)).value_or (juce::String {}).isNotEmpty() };

        if (not hasRemote)
            return std::tuple<bool, juce::String, juce::String> { false, {}, {} };

        const auto url { getOutput (directory, jam::ChildProcess::getArguments (text::Git::remoteUrl)).value_or (juce::String {}) };
        const auto remoteHead { getOutput (directory, jam::ChildProcess::getArguments (text::Git::remoteHead)).value_or (juce::String {}).trim() };

        return std::tuple<bool, juce::String, juce::String> { true, url, remoteHead };
    }) };

    auto stashFuture { std::async (std::launch::async, [directory, hasStashRef]
    {
        return hasStashRef ? getOutput (directory, getArguments (text::Git::stashLog, juce::String { text::Git::grepOption } + text::Git::stashLabel)).value_or (juce::String {})
                           : juce::String {};
    }) };

    const auto records (juce::StringArray::fromLines (getOutput (directory, jam::ChildProcess::getArguments (text::Git::status)).value_or (juce::String {})));
    const auto rawOid { getStatusHeader (records, oidPrefix) };
    const auto head { rawOid.has_value() and jam::Strings::getView (*rawOid) != initialHead ? rawOid : std::nullopt };
    const auto rawBranch { getStatusHeader (records, headPrefix) };
    const auto branch { rawBranch.has_value() and jam::Strings::getView (*rawBranch) != detachedHead ? rawBranch : std::nullopt };
    const auto hasUpstreamBranch { getStatusHeader (records, upstreamPrefix).has_value() };
    const auto [hasRemote, remoteUrl, remoteHead] { remoteFuture.get() };
    const auto titStash { stashFuture.get() };
    const auto modifiedCount { static_cast<int> (std::count_if (records.begin(), records.end(), [&changedRecordTypes] (const juce::String& record) { return changedRecordTypes.containsChar (record[0]); })) };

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

void TITGitProcessor::setBranchRows (const juce::File& directory, const std::optional<juce::String>& branch, bool hasRemote, bool hasUpstreamBranch, const juce::String& remoteUrl, const juce::String& remoteHead) const
{
    const auto gitDirectory { directory.getChildFile (files::gitDirectory) };

    storeValue (Id::currentBranch, getCurrentBranch (gitDirectory, branch));
    storeValue (Id::hasUpstream, hasRemote and branch.has_value() and hasUpstreamBranch);
    storeValue (Id::isDetached, not branch.has_value());
    storeValue (Id::isTitTimeTravel, not branch.has_value() and gitDirectory.getChildFile (files::timeTravelMarker).exists());
    storeValue (Id::remoteUrl, remoteUrl);
    storeValue (Id::remoteHead, remoteHead);
}

void TITGitProcessor::setCommitRows (const juce::File& directory, const std::optional<juce::String>& head, bool isDetached) const
{
    storeValue (Id::currentHash, head.has_value() ? getShortHash (*head) : juce::String {});
    storeValue (Id::headHash, head.value_or (juce::String {}));
    storeValue (Id::commitDate, isDetached ? getOutput (directory, jam::ChildProcess::getArguments (text::Git::commitDate)).value_or (juce::String {}) : juce::String {});
}

void TITGitProcessor::setLfsRows (const juce::File& directory) const
{
    const auto isUsingLfs { directory.getChildFile (files::gitAttributes).loadFileAsString().contains (text::Git::lfsFilter) };
    const auto hasLfsBinary { isUsingLfs and getOutput (directory, jam::ChildProcess::getArguments (text::Git::lfsVersion)).has_value() };

    storeValue (Id::isUsingLfs, isUsingLfs);
    storeValue (Id::isLfsReady, hasLfsBinary and getOutput (directory, jam::ChildProcess::getArguments (text::Git::lfsFilterProcess)).value_or (juce::String {}).isNotEmpty());
    storeValue (Id::isLfsBinaryAvailable, hasLfsBinary);
}

void TITGitProcessor::setProtocolRows (const juce::File& directory, const juce::String& titStash) const
{
    const auto gitDirectory { directory.getChildFile (files::gitDirectory) };
    const auto dirtyMarker (juce::StringArray::fromLines (gitDirectory.getChildFile (files::dirtyOperationMarker).loadFileAsString().trim()));
    const auto pinMarker (juce::StringArray::fromLines (gitDirectory.getChildFile (files::pinMarker).loadFileAsString().trim()));
    const auto timeTravelMarker (juce::StringArray::fromLines (gitDirectory.getChildFile (files::timeTravelMarker).loadFileAsString()));
    const auto isMerging { gitDirectory.getChildFile (files::mergeHead).exists() };

    storeValue (Id::titStash, titStash);
    storeValue (Id::originalBranch, dirtyMarker[branchLine].trim());
    storeValue (Id::originalHead, dirtyMarker[originalHeadLine].trim());
    storeValue (Id::pinOriginalHead, pinMarker[originalHeadLine].trim());
    storeValue (Id::hasOriginalStash, timeTravelMarker[stashLine].trim().isNotEmpty());
    storeValue (Id::isMerging, isMerging);
    storeValue (Id::isRebasing, gitDirectory.getChildFile (files::rebaseMerge).exists() or gitDirectory.getChildFile (files::rebaseApply).exists());
    storeValue (Id::mergeName, isMerging ? getOutput (directory, jam::ChildProcess::getArguments (text::Git::mergeName)).value_or (juce::String {}) : juce::String {});
}

int TITGitProcessor::getOperation (const juce::File& gitDirectory, const juce::StringArray& records, bool isOnBranch, bool hasTitStash)
{
    const juce::String unmergedRecordTypes { text::Git::unmergedRecordTypes };
    const auto isConflicted { std::any_of (records.begin(), records.end(), [&unmergedRecordTypes] (const juce::String& record) { return unmergedRecordTypes.containsChar (record[0]); }) };
    const std::array<std::pair<bool, int>, 6> operations { {
        { isConflicted, map::Operation::conflicted },
        { gitDirectory.getChildFile (files::mergeHead).exists(), map::Operation::merging },
        { gitDirectory.getChildFile (files::rebaseMerge).exists() or gitDirectory.getChildFile (files::rebaseApply).exists(), map::Operation::rebasing },
        { not isOnBranch, map::Operation::timeTraveling },
        { hasTitStash, map::Operation::dirtyOperation },
        { gitDirectory.getChildFile (files::pinMarker).exists(), map::Operation::pinned },
    } };

    return getFirstMatch (operations, map::Operation::normal);
}

void TITGitProcessor::removeStaleMarkers (const juce::File& gitDirectory, const std::optional<juce::String>& branch, const std::optional<juce::String>& head, bool hasTitStash)
{
    const auto pinMarker { gitDirectory.getChildFile (files::pinMarker) };
    const auto pin (juce::StringArray::fromLines (pinMarker.loadFileAsString().trim()));
    const auto isPinStale { not (branch.has_value() and head.has_value()
                                 and pin[branchLine].trim().compare (*branch) == 0
                                 and pin[pinnedHashLine].trim().compare (*head) == 0) };

    if (branch.has_value())
        gitDirectory.getChildFile (files::timeTravelMarker).deleteFile();

    if (isPinStale)
        pinMarker.deleteFile();

    if (not hasTitStash)
        gitDirectory.getChildFile (files::dirtyOperationMarker).deleteFile();
}

juce::String TITGitProcessor::getCurrentBranch (const juce::File& gitDirectory, const std::optional<juce::String>& branch)
{
    if (branch.has_value()) return *branch;

    const auto markerBranch { juce::StringArray::fromLines (gitDirectory.getChildFile (files::timeTravelMarker).loadFileAsString().trim())[branchLine].trim() };

    if (markerBranch.isNotEmpty()) return markerBranch;
    return text::Git::detachedBranch;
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

std::pair<int, int> TITGitProcessor::getCommitCounts (const juce::File& directory, const juce::String& branch)
{
    const juce::String remoteBranch { text::Git::remoteBranchPrefix + branch };

    if (getOutput (directory, jam::ChildProcess::getArguments (text::Git::upstream)).has_value())
        return getLeftRightCounts (directory, text::Git::upstreamRange);

    if (getOutput (directory, getArguments (text::Git::revParse, remoteBranch)).has_value())
        return getLeftRightCounts (directory, text::Git::headRange + remoteBranch);

    return { getOutput (directory, jam::ChildProcess::getArguments (text::Git::countHead)).value_or (juce::String {}).getIntValue(), 0 };
}

std::pair<int, int> TITGitProcessor::getLeftRightCounts (const juce::File& directory, const juce::String& range)
{
    static constexpr int numCounts { 2 };
    static constexpr int aheadIndex { 0 };
    static constexpr int behindIndex { 1 };

    const auto counts (juce::StringArray::fromTokens (getOutput (directory, getArguments (text::Git::countLeftRight, range)).value_or (juce::String {}), false));

    if (counts.size() == numCounts)
        return { counts[aheadIndex].getIntValue(), counts[behindIndex].getIntValue() };

    return {};
}

std::pair<int, std::string> TITGitProcessor::getResult (const juce::File& directory, const jam::Strings& arguments, const std::function<void (std::string_view)>& onChunk)
{
    juce::WaitableEvent finished;
    int exitCode { EXIT_FAILURE };
    std::string output;
    jam::Subprocess subprocess;

    subprocess.launch (arguments,
                       directory,
                       [&finished, &exitCode] (int processExitCode, const std::string&)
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

std::optional<juce::String> TITGitProcessor::getOutput (const juce::File& directory, const jam::Strings& arguments)
{
    auto [exitCode, output] { getResult (directory, arguments) };

    if (exitCode == 0) return juce::String { output }.trim();
    return std::nullopt;
}

std::string TITGitProcessor::getOutputText (const juce::File& directory, const jam::Strings& arguments)
{
    auto [exitCode, output] { getResult (directory, arguments) };

    if (exitCode == 0) return output;
    return {};
}

jam::Strings TITGitProcessor::getArguments (std::string_view commandLine, const juce::String& argument)
{
    auto arguments (jam::ChildProcess::getArguments (commandLine));

    arguments.add (argument);
    return arguments;
}

char TITGitProcessor::getSeparator (const char* hexadecimal)
{
    return static_cast<char> (juce::String { hexadecimal }.getHexValue32());
}

std::vector<std::string_view> TITGitProcessor::getRecords (std::string_view output)
{
    const auto recordSeparator { getSeparator (text::Git::recordSeparator) };
    std::vector<std::string_view> result;

    for (auto rest { output.substr (juce::jmin (output.find (recordSeparator), output.size())) }; not rest.empty();)
    {
        const auto end { juce::jmin (rest.find (recordSeparator, sizeof (char)), rest.size()) };

        result.push_back (rest.substr (sizeof (char), end - sizeof (char)));
        rest.remove_prefix (end);
    }

    return result;
}

juce::StringArray TITGitProcessor::getFields (std::string_view record)
{
    const auto headEnd { juce::jmin (record.find (getSeparator (text::Git::headSeparator)), record.size()) };

    return juce::StringArray::fromTokens (jam::Strings::fromView (record.substr (0, headEnd)),
                                          juce::String::charToString (static_cast<juce::juce_wchar> (getSeparator (text::Git::fieldSeparator))),
                                          {});
}

std::string_view TITGitProcessor::getBody (std::string_view record)
{
    const auto headEnd { juce::jmin (record.find (getSeparator (text::Git::headSeparator)), record.size()) };

    return record.substr (juce::jmin (headEnd + sizeof (char), record.size()));
}

juce::ValueTree TITGitProcessor::getRecord (const juce::StringArray& names)
{
    juce::ValueTree record { juce::Identifier { names[typeName] } };

    for (int index { firstRowName }; index + 1 < names.size(); index += namesPerRow)
        record.setProperty (juce::Identifier { names[index] }, names[index + 1], nullptr);

    return record;
}

juce::String TITGitProcessor::getPushLine (const juce::ValueTree& git)
{
    if (static_cast<bool> (git.getProperty (Id::hasUpstream))) return text::Git::push;
    return text::Git::pushUpstream + juce::String::charToString (Chars::space) + git.getProperty (Id::currentBranch).toString();
}

juce::String TITGitProcessor::getForcePushLine (const juce::ValueTree& git)
{
    return getPushLine (git) + juce::String::charToString (Chars::space) + text::Git::force;
}

juce::StringArray TITGitProcessor::getReplaceLocalLines (const juce::ValueTree& git)
{
    juce::StringArray lines { text::Git::fetchOrigin };

    lines.addArray (getResetLines (git, juce::String { text::Git::resetHardOrigin } + git.getProperty (Id::currentBranch).toString()));
    lines.add (text::Git::clean);
    return lines;
}

juce::String TITGitProcessor::getUpstream (const juce::ValueTree& git)
{
    if (static_cast<bool> (git.getProperty (Id::hasUpstream))) return text::Git::upstreamName;
    return text::Git::remoteBranchPrefix + git.getProperty (Id::currentBranch).toString();
}

juce::StringArray TITGitProcessor::getRewindLines (const juce::ValueTree& git, const juce::String& hash)
{
    const auto currentHash { git.getProperty (Id::currentHash).toString() };
    auto commandLines (getResetLines (git, getLine ({ text::Git::resetHard, hash })));

    if (currentHash.isNotEmpty() and hash.startsWith (currentHash))
        commandLines.add (text::Git::clean);

    return commandLines;
}

juce::String TITGitProcessor::getLine (const juce::StringArray& words)
{
    return words.joinIntoString (juce::String::charToString (Chars::space));
}

juce::StringArray TITGitProcessor::getStashLines (const juce::ValueTree& git)
{
    const auto titStash { git.getProperty (Id::titStash).toString() };

    if (titStash.isNotEmpty()) return { getLine ({ text::Git::stashApply, titStash }), getLine ({ text::Git::stashDrop, titStash }) };
    return {};
}

juce::StringArray TITGitProcessor::getDirtyLines (const juce::StringArray& changeSet)
{
    juce::StringArray lines { getLine ({ text::Git::stashPush, juce::String { text::Git::stashLabel }.quoted() }) };

    lines.addArray (changeSet);
    lines.add (text::Git::stashApply);
    lines.add (text::Git::stashDrop);
    return lines;
}

juce::StringArray TITGitProcessor::getDiscardLines (const juce::ValueTree& git, const juce::StringArray& changeSet)
{
    auto lines (getResetLines (git, text::Git::resetHardHead));

    lines.add (text::Git::clean);
    lines.addArray (changeSet);
    return lines;
}

juce::StringArray TITGitProcessor::getReturnLines (const juce::ValueTree& git, const juce::String& branch)
{
    juce::StringArray lines { getLine ({ text::Git::checkout, branch }) };

    lines.addArray (getStashLines (git));
    return lines;
}

juce::StringArray TITGitProcessor::getReturnMergeLines (const juce::ValueTree& git, const juce::String& branch)
{
    juce::StringArray lines { getLine ({ text::Git::stashPush, juce::String { text::Git::stashLabel }.quoted() }),
                              getLine ({ text::Git::checkout, branch }),
                              getLine ({ text::Git::merge, git.getProperty (Id::headHash).toString() }),
                              text::Git::stashApply,
                              text::Git::stashDrop };

    lines.addArray (getStashLines (git));
    return lines;
}

juce::StringArray TITGitProcessor::getDirtyAbortLines (const juce::ValueTree& git)
{
    juce::StringArray lines { getLine ({ text::Git::checkout, git.getProperty (Id::originalBranch).toString() }) };

    lines.addArray (getResetLines (git, getLine ({ text::Git::resetHard, git.getProperty (Id::originalHead).toString() })));
    lines.addArray (getStashLines (git));
    return lines;
}

juce::StringArray TITGitProcessor::getTimeTravelLines (const juce::ValueTree& git, const juce::String& hash)
{
    const auto isTravelling { static_cast<int> (git.getProperty (Id::operation)) == map::Operation::timeTraveling };
    const auto isDirty { static_cast<int> (git.getProperty (Id::workingTree)) == map::WorkingTree::dirty };
    juce::StringArray lines { getLine ({ text::Git::checkout, hash }) };

    if (isDirty and not isTravelling)
        lines.insert (0, getLine ({ text::Git::stashPush, juce::String { text::Git::stashLabel }.quoted() }));

    return lines;
}

juce::StringArray TITGitProcessor::getConflictLines (const juce::ValueTree& git, const juce::ValueTree& conflict)
{
    const auto titStash { git.getProperty (Id::titStash).toString() };
    juce::StringArray lines;

    for (const auto& file : conflict)
        lines.addArray (juce::StringArray::fromLines (file.getChild (static_cast<int> (file.getProperty (Id::selectedIndex))).getProperty (Id::commandLines).toString()));

    if (static_cast<bool> (git.getProperty (Id::isMerging)))
        lines.add (text::Git::commitNoEdit);
    else if (static_cast<bool> (git.getProperty (Id::isRebasing)))
        lines.add (text::Git::rebaseContinue);
    else if (titStash.isNotEmpty())
        lines.add (getLine ({ text::Git::stashDrop, titStash }));

    return lines;
}

juce::StringArray TITGitProcessor::getConflictAbortLines (const juce::ValueTree& git)
{
    if (static_cast<bool> (git.getProperty (Id::isMerging))) return getMergeAbortLines (git);
    if (static_cast<bool> (git.getProperty (Id::isRebasing))) return { text::Git::rebaseAbort };
    return getResetLines (git, text::Git::resetHardHead);
}

juce::String TITGitProcessor::getRebaseRange (const juce::ValueTree& git)
{
    if (static_cast<bool> (git.getProperty (Id::hasUpstream))) return juce::String { text::Git::upstreamName } + text::Git::outgoingSuffix;
    return text::Git::headName;
}

juce::String TITGitProcessor::getRebaseLine (const juce::ValueTree& git)
{
    return getLine ({ text::Git::rebaseInteractive, static_cast<bool> (git.getProperty (Id::hasUpstream)) ? text::Git::keepBaseUpstream : text::Git::rootOption });
}

juce::StringArray TITGitProcessor::getDirtyMarkerLines (const juce::ValueTree& git)
{
    return { git.getProperty (Id::currentBranch).toString(), git.getProperty (Id::headHash).toString() };
}

juce::StringArray TITGitProcessor::getTimeTravelMarkerLines (const juce::ValueTree& git)
{
    const auto isDirty { static_cast<int> (git.getProperty (Id::workingTree)) == map::WorkingTree::dirty };

    return { git.getProperty (Id::currentBranch).toString(), isDirty ? juce::String { text::Git::stashLabel } : juce::String {} };
}

juce::StringArray TITGitProcessor::getPinMarkerLines (const juce::ValueTree& git, const juce::String& hash)
{
    const auto isPinned { static_cast<int> (git.getProperty (Id::operation)) == map::Operation::pinned };

    return { git.getProperty (Id::currentBranch).toString(), git.getProperty (isPinned ? Id::pinOriginalHead : Id::headHash).toString(), hash };
}

void TITGitProcessor::setMarker (const juce::String& fileName, const juce::String& text)
{
    juce::File { model.state[Id::directory].toString() }.getChildFile (files::gitDirectory).getChildFile (fileName).replaceWithText (text, false, false, lineEnding);
}

void TITGitProcessor::setRebaseAction (const char* action)
{
    const auto rebase { model.state.getChildWithName (jam::Format::toType (Id::rebase)) };
    auto commit { rebase.getChild (static_cast<int> (rebase.getProperty (Id::selectedIndex))) };

    if (commit.isValid())
        commit.setProperty (Id::attribute, commit.getProperty (Id::attribute).toString().compare (action) == 0 ? text::Rebase::pick : action, nullptr);
}

void TITGitProcessor::setRebaseMessage (const juce::String& message)
{
    const auto rebase { model.state.getChildWithName (jam::Format::toType (Id::rebase)) };
    auto commit { rebase.getChild (static_cast<int> (rebase.getProperty (Id::selectedIndex))) };

    commit.setProperty (Id::text, message, nullptr);
    commit.setProperty (Id::attribute, text::Rebase::reword, nullptr);
}

void TITGitProcessor::moveRebaseCommit (int delta)
{
    auto rebase { model.state.getChildWithName (jam::Format::toType (Id::rebase)) };
    const auto index { static_cast<int> (rebase.getProperty (Id::selectedIndex)) };
    const auto target { juce::jlimit (0, juce::jmax (0, rebase.getNumChildren() - 1), index + delta) };

    if (rebase.getNumChildren() > 0)
    {
        rebase.moveChild (index, target, nullptr);
        rebase.setProperty (Id::selectedIndex, target, nullptr);
    }
}

void TITGitProcessor::setRebaseFiles()
{
    const auto newline { juce::String::charToString (Chars::newline) };
    const auto folder { juce::File { model.state[Id::directory].toString() }.getChildFile (files::gitDirectory).getChildFile (files::rebaseDirectory) };
    juce::StringArray todo;

    folder.deleteRecursively();
    folder.createDirectory();

    for (const auto& commit : model.state.getChildWithName (jam::Format::toType (Id::rebase)))
    {
        const auto action { commit.getProperty (Id::attribute).toString() };
        const auto hash { commit.getProperty (Id::id).toString() };
        const auto isReword { action.compare (text::Rebase::reword) == 0 };

        todo.add (getLine ({ isReword ? juce::String { text::Rebase::pick } : action, hash }));

        if (isReword)
        {
            folder.getChildFile (hash).replaceWithText (commit.getProperty (Id::text).toString() + newline, false, false, lineEnding);
            todo.add (text::Git::amendFile + hash);
        }
    }

    folder.getChildFile (files::rebaseTodo).replaceWithText (todo.joinIntoString (newline) + newline, false, false, lineEnding);
}

bool TITGitProcessor::isEmptyDirectory() const
{
    const auto entries (juce::File { model.state[Id::directory].toString() }.findChildFiles (juce::File::findFilesAndDirectories, false));

    return std::all_of (entries.begin(), entries.end(), [] (const juce::File& entry)
    {
        return entry.getFileName().compare (files::dsStore) == 0 or entry.getFileName().compare (files::appleDouble) == 0;
    });
}

bool TITGitProcessor::isValidUrl (const juce::String& url)
{
    static constexpr std::array<std::string_view, 4> schemePrefixes { {
        text::Repository::httpPrefix, text::Repository::httpsPrefix,
        text::Repository::sshSchemePrefix, text::Repository::gitSchemePrefix
    } };
    static constexpr std::array<std::string_view, 4> pathPrefixes { {
        text::Repository::homePathPrefix, text::Repository::relativePathPrefix,
        text::Repository::parentPathPrefix, text::Repository::pathPrefix
    } };

    const auto trimmed { url.trim() };
    const auto hasWhitespace { std::any_of (trimmed.toRawUTF8(), trimmed.toRawUTF8() + trimmed.getNumBytesAsUTF8(),
                                            [] (char ch) { return juce::CharacterFunctions::isWhitespace (static_cast<juce::juce_wchar> (static_cast<unsigned char> (ch))); }) };

    if (trimmed.isEmpty() or hasWhitespace)
        return false;

    const auto matchesScheme { std::any_of (schemePrefixes.begin(), schemePrefixes.end(), [&trimmed] (std::string_view p) { return trimmed.startsWith (p.data()); }) };

    if (matchesScheme)
    {
        const auto rest { trimmed.fromFirstOccurrenceOf (text::Repository::schemeSeparator, false, false) };
        const auto slash { rest.indexOf (text::Repository::pathSeparator) };
        return slash > 0 and slash + 1 < rest.length();
    }

    if (trimmed.startsWith (text::Repository::fileSchemePrefix))
    {
        const auto rest { trimmed.fromFirstOccurrenceOf (text::Repository::schemeSeparator, false, false) };
        return rest.startsWith (text::Repository::pathPrefix) and rest.length() > 1;
    }

    const auto matchesLocal { std::any_of (pathPrefixes.begin(), pathPrefixes.end(), [&trimmed] (std::string_view p)
                                           { return trimmed.startsWith (p.data()) and trimmed.length() > static_cast<int> (p.size()); }) };

    const auto at { trimmed.indexOf (text::Repository::userSeparator) };
    const auto colon { trimmed.indexOfChar (Chars::colon) };
    const auto slash { trimmed.indexOf (text::Repository::pathSeparator) };
    const auto matchesScp { at > 0 and colon > at + 1 and colon + 1 < trimmed.length() and (slash < 0 or slash > colon) };

    return matchesLocal or matchesScp;
}

bool TITGitProcessor::isValidBranchName (const juce::String& name)
{
    const auto trimmed { name.trim() };

    if (trimmed.isEmpty())
        return false;

    return getOutput (juce::File::getCurrentWorkingDirectory(), getArguments (text::Git::checkBranchName, trimmed)).has_value();
}

juce::String TITGitProcessor::getRepositoryName (const juce::String& url)
{
    const juce::String suffix { text::Repository::repositorySuffix };
    const auto address { url.endsWith (suffix) ? url.dropLastCharacters (suffix.length()) : url };

    return address.fromLastOccurrenceOf (text::Repository::pathSeparator, false, false).fromLastOccurrenceOf (text::Repository::userSeparator, false, false);
}

void TITGitProcessor::setRepositoryDirectory (const juce::String& name)
{
    const auto folder { juce::File { model.state[Id::directory].toString() }.getChildFile (name) };

    folder.createDirectory();
    setDirectory (folder);
}

void TITGitProcessor::setDirectory (const juce::File& folder)
{
    const auto path { folder.getFullPathName() };

    model.storeValue (titTag, Id::directory, path.toRawUTF8(), static_cast<int> (path.getNumBytesAsUTF8()));
    model.flush();
    addJob();
}

void TITGitProcessor::setGitIgnore() const
{
    const auto ignoreFile { juce::File { model.state[Id::directory].toString() }.getChildFile (files::gitIgnore) };

    if (not ignoreFile.existsAsFile())
        ignoreFile.replaceWithText (BinaryData::getString (files::defaultGitIgnore), false, false, lineEnding);
}

juce::StringArray TITGitProcessor::getInitLines (const juce::String& branch, const juce::String& remoteUrl)
{
    juce::StringArray lines { text::Git::init, getLine ({ text::Git::createBranch, branch }), getLine ({ text::Git::add, files::gitIgnore }), text::Git::commitInitial };

    if (remoteUrl.isNotEmpty())
    {
        lines.add (getLine ({ text::Git::remoteAdd, remoteUrl }));
        lines.add (text::Git::fetchAll);
    }

    return lines;
}

void TITGitProcessor::setCloneDirectory (const juce::String& url)
{
    const auto clonePath { model.state.getProperty (Id::clonePath).toString() };
    const auto folder { clonePath.isNotEmpty() ? juce::File { clonePath }
                                               : juce::File { model.state[Id::directory].toString() }.getChildFile (getRepositoryName (url)) };

    folder.getChildFile (files::dsStore).deleteFile();
    folder.getChildFile (files::appleDouble).deleteRecursively();
    folder.createDirectory();
    setDirectory (folder);
}

juce::StringArray TITGitProcessor::getCloneLines (const juce::String& url)
{
    return { getLine ({ text::Git::clone, url, text::Git::currentFolder }) };
}

juce::StringArray TITGitProcessor::getRemoteLines (const juce::ValueTree& git, const juce::String& remoteLine, const juce::String& url)
{
    juce::StringArray lines { getLine ({ remoteLine, url }), text::Git::fetchAll };

    if (static_cast<bool> (git.getProperty (Id::isUsingLfs)))
        lines.add (text::Git::lfsFetch);

    if (git.getProperty (Id::headHash).toString().isNotEmpty())
    {
        lines.add (text::Git::setHeadAuto);
        lines.add (juce::String { text::Git::setUpstreamOrigin } + git.getProperty (Id::currentBranch).toString());
    }

    return lines;
}

void TITGitProcessor::setLfsFilters()
{
    const auto git { model.state.getChildWithName (gitTag) };
    const auto isMissing { static_cast<bool> (git.getProperty (Id::isUsingLfs)) and not static_cast<bool> (git.getProperty (Id::isLfsReady)) };

    if (isMissing and static_cast<bool> (git.getProperty (Id::isLfsBinaryAvailable)))
    {
        run ({ text::Git::lfsInstall }, {});
        model.storeValue (titTag, Id::message, text::Footer::lfsInstalled, static_cast<int> (juce::String { text::Footer::lfsInstalled }.getNumBytesAsUTF8()));
    }
    else if (isMissing)
    {
        model.storeValue (titTag, Id::message, text::Footer::lfsMissing, static_cast<int> (juce::String { text::Footer::lfsMissing }.getNumBytesAsUTF8()));
    }
}

juce::StringArray TITGitProcessor::getResetLines (const juce::ValueTree& git, const juce::String& resetLine)
{
    if (static_cast<bool> (git.getProperty (Id::isLfsReady))) return { resetLine, text::Git::lfsCheckout };
    return { resetLine };
}

juce::StringArray TITGitProcessor::getMergeAbortLines (const juce::ValueTree& git)
{
    juce::StringArray lines { text::Git::mergeAbort };

    lines.addArray (getResetLines (git, text::Git::resetHard));
    return lines;
}

juce::File TITGitProcessor::getSshKey()
{
    return juce::File::getSpecialLocation (juce::File::userHomeDirectory).getChildFile (files::sshDirectory).getChildFile (files::sshKey);
}

juce::String TITGitProcessor::getPublicKey()
{
    return getSshKey().withFileExtension (text::Git::publicKeyExtension).loadFileAsString().trim();
}

bool TITGitProcessor::addSshConfig()
{
    const auto config { getSshKey().getSiblingFile (files::sshConfig) };
    const auto text { config.loadFileAsString() };
    const auto newline { juce::String::charToString (Chars::newline) };

    if (text.contains (text::Setup::addKeysToAgent) and text.contains (text::Setup::identityFile)) return true;
    return config.appendText (newline + text::Setup::sshConfigBlock + newline, false, false, lineEnding);
}

void TITGitProcessor::addSshKey (const juce::String& email)
{
    const auto key { getSshKey() };
    juce::StringArray lines { getLine ({ text::Git::sshAdd, key.getFullPathName().quoted() }) };

    key.getParentDirectory().createDirectory();

    if (not key.existsAsFile())
        lines.insert (0, getLine ({ text::Git::sshKeygen, email.quoted(), text::Git::keyFileOption, key.getFullPathName().quoted(), text::Git::emptyPassphrase }));

    run (lines, {});
}

juce::String TITGitProcessor::getShortHash (const juce::String& hash)
{
    static constexpr int shortHashLength { 7 };

    return hash.substring (0, shortHashLength);
}
