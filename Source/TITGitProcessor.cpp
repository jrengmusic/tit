#include "TITGitProcessor.h"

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

void TITGitProcessor::prepare()
{
    records.prepare (recordsCapacity);
    console.prepare();
    patch.prepare();

    for (auto& version : versions)
        version.prepare();

    directoryAttachment.emplace (*model.getParameter<jam::ParameterText> (titTag, Id::directory), [this] (const juce::var&) { addJob(); });
}
void TITGitProcessor::run (const juce::StringArray& commandLines, const juce::StringArray& fallbackCommandLines)
{
    pendingCommandLines = commandLines;
    pendingFallbackCommandLines = fallbackCommandLines;
    model.storeValue (titTag, Id::isRunning, 1);
    model.flush();
    console.clearHistory();
    applyPendingCommandLine();
}

void TITGitProcessor::update()
{
    model.storeValue (titTag, Id::isUpdating, 1);
    model.flush();
    pool.addJob ([this, directory = juce::File { model.state[Id::directory].toString() }]
    {
        const auto hasRemote { getOutput (directory, jam::ChildProcess::getArguments (text::Git::remote)).value_or (juce::String {}).isNotEmpty() };

        model.storeValue (titTag, Id::isRemoteReachable, not hasRemote or getOutput (directory, jam::ChildProcess::getArguments (text::Git::fetchQuiet)).has_value() ? 1 : 0);
        setGit (directory);
        model.storeValue (titTag, Id::isUpdating, 0);
    });
}

void TITGitProcessor::applyShellExit()
{
    if (console.close() != 0)
        pendingCommandLines = std::exchange (pendingFallbackCommandLines, {});

    applyPendingCommandLine();
}

void TITGitProcessor::applyPendingCommandLine()
{
    if (pendingCommandLines.isEmpty())
    {
        model.storeValue (titTag, Id::isRunning, 0);
        addJob();
    }
    else
    {
        const auto commandLine { pendingCommandLines[0] };

        pendingCommandLines.remove (0);
        model.storeValue (titTag, Id::message, commandLine.toRawUTF8(), static_cast<int> (commandLine.getNumBytesAsUTF8()));
        console.run (commandLine);
    }
}

void TITGitProcessor::cancel()
{
    pendingCommandLines.clear();
    pendingFallbackCommandLines.clear();
    console.close();
    model.storeValue (titTag, Id::message, text::Footer::aborted, static_cast<int> (juce::String { text::Footer::aborted }.getNumBytesAsUTF8()));
}

void TITGitProcessor::setCommitMessage (const juce::String& message)
{
    juce::File { model.state[Id::directory].toString() }.getChildFile (files::gitDirectory).getChildFile (files::commitMessage).replaceWithText (message, false, false, lineEnding);
}

void TITGitProcessor::addJob()
{
    model.storeValue (titTag, Id::isCacheReady, 0);
    model.storeValue (jam::Format::toType (Id::history), Id::numCommits, 0);
    pool.addJob ([this, directory = juce::File { model.state[Id::directory].toString() }, count = model.getPreference (Id::historyCount).toString()]
    {
        setGit (directory);

        if (model.getParameter<jam::Parameter<int>> (gitTag, Id::operation)->getValue() != map::Operation::notRepo)
            addCommits (getHistoryText (directory, count), {}, text::Git::showPatch, {});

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
        const auto space { juce::String::charToString (Chars::space) };
        const auto emptyFile { directory.getChildFile (files::gitDirectory).getChildFile (files::emptyFile) };

        emptyFile.create();
        addRecord (recordLevel, jam::Format::toType (Id::commit), { { Id::value, text::Header::dirtyDescription }, { Id::patch, text::Git::changes }, { Id::selectedIndex, 0 } });
        addFiles (getOutputText (directory, jam::ChildProcess::getArguments (text::Git::changesCounts)), text::Git::changes);

        for (const auto& path : juce::StringArray::fromLines (juce::String { getOutputText (directory, jam::ChildProcess::getArguments (text::Git::untrackedFiles)) }.trim()))
            addRecord (childLevel, jam::Format::toType (Id::file), { { Id::id, path }, { Id::attribute, text::Reading::addedMark }, { Id::value, path }, { Id::patch, juce::StringArray { text::Git::untrackedPatch, emptyFile.getRelativePathFrom (directory).quoted(), path.quoted() }.joinIntoString (space) } });

        addRecord (recordLevel, jam::Format::toType (Id::reading), {});
    });
}

void TITGitProcessor::readPatch (const juce::String& commandLine)
{
    patch.clearHistory();

    if (commandLine.isNotEmpty())
        patch.run (commandLine);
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
                       { { Id::id, fields[hashField] }, { Id::value, fields[valueField] }, { Id::attribute, text::Rebase::pick }, { Id::text, fields[messageField] } });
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
            versions.at (index).run (patchLines[static_cast<int> (index)]);
    }
}

void TITGitProcessor::applyRecords()
{
    juce::StringArray names;

    records.applyPendingData ([this, &names] (const char* data, int size)
    {
        const char* const end { data + size };
        const char* cursor { data };

        while (cursor < end)
        {
            const char* const terminator { std::find (cursor, end, static_cast<char> (Chars::nullCharacter)) };

            jassert (terminator != end);
            const juce::String name { juce::String::CharPointerType (cursor), juce::String::CharPointerType (terminator) };
            const auto isRowName { names.size() >= firstRowName and (names.size() - firstRowName) % namesPerRow == 0 };

            if (isRowName and name.isEmpty())
            {
                const auto record { getRecord (names) };

                if (feedCompletion.contains (record.getType()))
                    feedCompletion.get (record.getType());
                else if (names[levelName].getIntValue() == childLevel)
                    pendingRecords.getChild (pendingRecords.getNumChildren() - 1).appendChild (record, nullptr);
                else
                    pendingRecords.appendChild (record, nullptr);

                names.clear();
            }
            else
            {
                names.add (name);
            }

            cursor = terminator + nullTerminatorBytes;
        }

        return size;
    });
}

void TITGitProcessor::registerFeedCompletion()
{
    for (const auto& type : { Id::reading, Id::conflict, Id::branches, Id::rebase })
        feedCompletion.add (jam::Format::toType (type), [this] (const juce::Identifier& id)
        {
            setChildren (model.state.getChildWithName (id), pendingRecords);
        });

    feedCompletion.add (jam::Format::toType (Id::history), [this] (const juce::Identifier& id)
    {
        setChildren (model.state.getChildWithName (id), pendingRecords);
        model.storeValue (titTag, Id::isCacheReady, 1);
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
        records.flush();
        model.storeValue (titTag, Id::numRecords, model.getParameter<jam::Parameter<int>> (titTag, Id::numRecords)->getValue() + 1);
    }
}

void TITGitProcessor::addCommits (std::string_view output, const juce::String& attributePrefix, const juce::String& patchLine, const juce::String& path)
{
    const auto space { juce::String::charToString (Chars::space) };

    for (const auto record : getRecords (output))
    {
        const auto fields (getFields (record));
        const auto commitLine { patchLine + space + fields[hashField] };

        addRecord (recordLevel, jam::Format::toType (Id::commit),
                   { { Id::id, fields[hashField] },
                     { Id::attribute, attributePrefix + juce::Time::fromISO8601 (fields[dateField]).formatted (text::Reading::dateFormat) },
                     { Id::value, fields[valueField] },
                     { Id::patch, commitLine },
                     { Id::selectedIndex, 0 } });

        if (path.isEmpty())
            addFiles (getBody (record), commitLine);
        else
            addRecord (childLevel, jam::Format::toType (Id::file), { { Id::id, path }, { Id::value, path }, { Id::patch, commitLine } });
    }
}

void TITGitProcessor::addFiles (std::string_view counts, const juce::String& patchLine)
{
    const auto space { juce::String::charToString (Chars::space) };

    for (const auto& line : juce::StringArray::fromLines (jam::Strings::fromView (counts).trim()))
    {
        const auto fields (juce::StringArray::fromTokens (line, juce::String::charToString (Chars::tab), {}));

        if (fields.size() == numCountFields)
            addRecord (childLevel, jam::Format::toType (Id::file),
                       { { Id::id, fields[pathField] },
                         { Id::attribute, text::Reading::addedMark + fields[addedField] + space + text::Reading::deletedMark + fields[deletedField] },
                         { Id::value, fields[pathField] },
                         { Id::patch, juce::StringArray { patchLine, text::Git::pathOption, fields[pathField].quoted() }.joinIntoString (space) } });
    }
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
                 { Id::attribute, isCurrent ? text::Branch::currentMark + space + tracking : tracking },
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
        isCurrent ? text::Branch::statusCurrent : text::Branch::statusOther,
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
        storeValue (Id::operation, map::Operation::notRepo);

        for (const auto& [id, value] : TITModel::getDefaultGitValues())
            storeValue (id, value);

        for (const auto& id : TITModel::getGitTexts())
            storeValue (id, juce::String {});
    }
}

int TITGitProcessor::getGitEnvironment (const juce::File& directory)
{
    const auto isTestSetup { juce::SystemStats::getEnvironmentVariable (text::Git::testSetupVariable, {}).compare (text::Git::testSetupValue) == 0 };
    const std::array<std::pair<bool, int>, 4> gitEnvironments { {
        { isTestSetup, map::GitEnvironment::needsSetup },
        { not getOutput (directory, jam::ChildProcess::getArguments (text::Git::gitVersion)).has_value(), map::GitEnvironment::missingGit },
        { not getOutput (directory, jam::ChildProcess::getArguments (text::Git::sshVersion)).has_value(), map::GitEnvironment::missingSsh },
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

void TITGitProcessor::setRepositoryGit (const juce::File& directory) const
{
    const juce::String changedRecordTypes { text::Git::changedRecordTypes };
    const auto gitDirectory { directory.getChildFile (files::gitDirectory) };
    const auto head { getOutput (directory, jam::ChildProcess::getArguments (text::Git::head)) };
    const auto branch { getOutput (directory, jam::ChildProcess::getArguments (text::Git::branch)) };
    const auto records (juce::StringArray::fromLines (getOutput (directory, jam::ChildProcess::getArguments (text::Git::status)).value_or (juce::String {})));
    const auto hasRemote { getOutput (directory, jam::ChildProcess::getArguments (text::Git::remote)).value_or (juce::String {}).isNotEmpty() };
    const auto titStash { getOutput (directory, getArguments (text::Git::stashLog, juce::String { text::Git::grepOption } + text::Git::stashLabel)).value_or (juce::String {}) };
    const auto modifiedCount { static_cast<int> (std::count_if (records.begin(), records.end(), [&changedRecordTypes] (const juce::String& record) { return changedRecordTypes.containsChar (record[0]); })) };

    removeStaleMarkers (gitDirectory, branch, head, titStash.isNotEmpty());

    const auto operation { getOperation (gitDirectory, records, branch.has_value(), titStash.isNotEmpty()) };
    const auto hasTimeline { operation == map::Operation::normal and hasRemote and head.has_value() };
    const auto [commitsAhead, commitsBehind] { hasTimeline ? getCommitCounts (directory, *branch) : std::pair<int, int> {} };

    storeValue (Id::operation, operation);
    storeValue (Id::workingTree, modifiedCount > 0 ? map::WorkingTree::dirty : map::WorkingTree::clean);
    storeValue (Id::modifiedCount, modifiedCount);
    storeValue (Id::remote, hasRemote ? map::Remote::hasRemote : map::Remote::noRemote);
    setBranchRows (directory, branch, hasRemote);
    setCommitRows (directory, head);
    setLfsRows (directory);
    setProtocolRows (directory, titStash);
    setTimeline (commitsAhead, commitsBehind, hasTimeline);
}

void TITGitProcessor::setBranchRows (const juce::File& directory, const std::optional<juce::String>& branch, bool hasRemote) const
{
    const auto gitDirectory { directory.getChildFile (files::gitDirectory) };

    storeValue (Id::currentBranch, getCurrentBranch (gitDirectory, branch));
    storeValue (Id::hasUpstream, hasRemote and branch.has_value() and hasUpstream (directory, *branch));
    storeValue (Id::isDetached, not branch.has_value());
    storeValue (Id::isTitTimeTravel, not branch.has_value() and gitDirectory.getChildFile (files::timeTravelMarker).exists());
    storeValue (Id::remoteUrl, hasRemote ? getOutput (directory, jam::ChildProcess::getArguments (text::Git::remoteUrl)).value_or (juce::String {}) : juce::String {});
    storeValue (Id::remoteHead, hasRemote ? getOutput (directory, jam::ChildProcess::getArguments (text::Git::remoteHead)).value_or (juce::String {}).trim() : juce::String {});
}

void TITGitProcessor::setCommitRows (const juce::File& directory, const std::optional<juce::String>& head) const
{
    storeValue (Id::currentHash, getOutput (directory, jam::ChildProcess::getArguments (text::Git::headShort)).value_or (juce::String {}));
    storeValue (Id::headHash, head.value_or (juce::String {}));
    storeValue (Id::commitDate, getOutput (directory, jam::ChildProcess::getArguments (text::Git::commitDate)).value_or (juce::String {}));
}

void TITGitProcessor::setLfsRows (const juce::File& directory) const
{
    const auto isUsingLfs { directory.getChildFile (files::gitAttributes).loadFileAsString().contains (text::Git::lfsFilter) };

    storeValue (Id::isUsingLfs, isUsingLfs);
    storeValue (Id::isLfsReady, isUsingLfs and isLfsReady (directory));
    storeValue (Id::isLfsBinaryAvailable, isUsingLfs and getOutput (directory, jam::ChildProcess::getArguments (text::Git::lfsVersion)).has_value());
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

bool TITGitProcessor::hasUpstream (const juce::File& directory, const juce::String& branch)
{
    return getOutput (directory, getArguments (text::Git::configGet, text::Git::branchConfigPrefix + branch + text::Git::remoteConfigSuffix)).has_value();
}

bool TITGitProcessor::isLfsReady (const juce::File& directory)
{
    return getOutput (directory, jam::ChildProcess::getArguments (text::Git::lfsVersion)).has_value()
       and getOutput (directory, jam::ChildProcess::getArguments (text::Git::lfsFilterProcess)).value_or (juce::String {}).isNotEmpty();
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
    if (url.startsWith (text::Repository::sshPrefix)) return url.containsChar (Chars::colon);
    if (url.startsWith (text::Repository::httpPrefix) or url.startsWith (text::Repository::httpsPrefix)) return url.length() > minHttpUrlLength;
    return url.startsWith (text::Repository::pathPrefix) or url.startsWith (text::Repository::homePrefix);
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

void TITGitProcessor::initRepository (const juce::String& branch)
{
    const auto ignoreFile { juce::File { model.state[Id::directory].toString() }.getChildFile (files::gitIgnore) };

    if (not ignoreFile.existsAsFile())
        ignoreFile.replaceWithText (BinaryData::getString (files::defaultGitIgnore), false, false, lineEnding);

    run ({ text::Git::init, getLine ({ text::Git::createBranch, branch }), getLine ({ text::Git::add, files::gitIgnore }), text::Git::commitInitial }, {});
}

void TITGitProcessor::cloneRepository (const juce::String& url)
{
    const auto clonePath { model.state.getProperty (Id::clonePath).toString() };
    const auto folder { clonePath.isNotEmpty() ? juce::File { clonePath }
                                               : juce::File { model.state[Id::directory].toString() }.getChildFile (getRepositoryName (url)) };

    folder.getChildFile (files::dsStore).deleteFile();
    folder.getChildFile (files::appleDouble).deleteRecursively();
    folder.createDirectory();
    setDirectory (folder);
    run ({ getLine ({ text::Git::clone, url, text::Git::currentFolder }) }, {});
}

juce::StringArray TITGitProcessor::getRemoteLines (const juce::ValueTree& git, const juce::String& remoteLine, const juce::String& url)
{
    juce::StringArray lines { getLine ({ remoteLine, url }), text::Git::fetchAll };

    if (static_cast<bool> (git.getProperty (Id::isUsingLfs)))
        lines.add (text::Git::lfsFetch);

    lines.add (text::Git::setHeadAuto);
    lines.add (juce::String { text::Git::setUpstreamOrigin } + git.getProperty (Id::currentBranch).toString());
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
