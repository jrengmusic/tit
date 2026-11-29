#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TITModel.h"
#include "TITRunProcessor.h"

class TITGitProcessor
{
public:
    static constexpr int numVersions { 3 };
    static constexpr int noVersion { -1 };

    TITGitProcessor();

    void prepare();
    void run (const juce::StringArray& commandLines, const juce::StringArray& fallbackCommandLines);
    void update();
    void cancel();
    void applyShellExit();
    void setCommitMessage (const juce::String& message);
    void read (const juce::String& commandLine, const juce::String& argument, const juce::String& path);
    void readChanges();
    void readIncomingOutgoing (const juce::String& upstream);
    void readPatch (const juce::String& commandLine);
    void readConflicts (const juce::StringArray& labels);
    void readBranches();
    void readRebase (const juce::String& range);
    void readVersions (const juce::StringArray& patchLines);
    void applyRecords();
    void setMarker (const juce::String& fileName, const juce::String& text);
    void setRebaseAction (const char* action);
    void setRebaseMessage (const juce::String& message);
    void setRebaseFiles();
    void moveRebaseCommit (int delta);
    void setRepositoryDirectory (const juce::String& name);
    void initRepository (const juce::String& branch);
    void cloneRepository (const juce::String& url);
    void setLfsFilters();
    bool isEmptyDirectory() const;
    void addSshKey (const juce::String& email);

    static juce::File getRepositoryDirectory (const juce::File& directory);
    static juce::String getPushLine (const juce::ValueTree& git);
    static juce::String getForcePushLine (const juce::ValueTree& git);
    static juce::StringArray getReplaceLocalLines (const juce::ValueTree& git);
    static juce::String getUpstream (const juce::ValueTree& git);
    static juce::StringArray getRewindLines (const juce::ValueTree& git, const juce::String& hash);
    static juce::String getLine (const juce::StringArray& words);
    static juce::StringArray getStashLines (const juce::ValueTree& git);
    static juce::StringArray getDirtyLines (const juce::StringArray& changeSet);
    static juce::StringArray getDiscardLines (const juce::ValueTree& git, const juce::StringArray& changeSet);
    static juce::StringArray getReturnLines (const juce::ValueTree& git, const juce::String& branch);
    static juce::StringArray getReturnMergeLines (const juce::ValueTree& git, const juce::String& branch);
    static juce::StringArray getDirtyAbortLines (const juce::ValueTree& git);
    static juce::StringArray getTimeTravelLines (const juce::ValueTree& git, const juce::String& hash);
    static juce::StringArray getConflictLines (const juce::ValueTree& git, const juce::ValueTree& conflict);
    static juce::StringArray getConflictAbortLines (const juce::ValueTree& git);
    static juce::String getRebaseRange (const juce::ValueTree& git);
    static juce::String getRebaseLine (const juce::ValueTree& git);
    static juce::StringArray getDirtyMarkerLines (const juce::ValueTree& git);
    static juce::StringArray getTimeTravelMarkerLines (const juce::ValueTree& git);
    static juce::StringArray getPinMarkerLines (const juce::ValueTree& git, const juce::String& hash);
    static juce::StringArray getRemoteLines (const juce::ValueTree& git, const juce::String& remoteLine, const juce::String& url);
    static juce::StringArray getResetLines (const juce::ValueTree& git, const juce::String& resetLine);
    static juce::StringArray getMergeAbortLines (const juce::ValueTree& git);
    static juce::String getRepositoryName (const juce::String& url);
    static bool isValidUrl (const juce::String& url);
    static juce::File getSshKey();
    static juce::String getPublicKey();
    static bool addSshConfig();
    static juce::String getShortHash (const juce::String& hash);

    TITRunProcessor console;
    TITRunProcessor patch;
    std::array<TITRunProcessor, numVersions> versions;

private:
    void addJob();
    void applyPendingCommandLine();
    void setDirectory (const juce::File& folder);
    void registerFeedCompletion();
    void setGit (const juce::File& directory) const;
    void setRepositoryGit (const juce::File& directory) const;
    void setBranchRows (const juce::File& directory, const std::optional<juce::String>& branch, bool hasRemote) const;
    void setCommitRows (const juce::File& directory, const std::optional<juce::String>& head) const;
    void setLfsRows (const juce::File& directory) const;
    void setProtocolRows (const juce::File& directory, const juce::String& titStash) const;
    void setTimeline (int commitsAhead, int commitsBehind, bool hasTimeline) const;
    void storeValue (const juce::Identifier& id, int value) const;
    void storeValue (const juce::Identifier& id, const juce::String& text) const;
    void addRecord (int level, const juce::Identifier& type, const juce::NamedValueSet& rows);
    void addCommits (std::string_view output, const juce::String& attributePrefix, const juce::String& patchLine, const juce::String& path);
    void addFiles (std::string_view counts, const juce::String& patchLine);
    void addConflictFile (const juce::String& record, const juce::StringArray& labels);
    void addBranch (const juce::File& directory, const juce::String& record, const juce::String& base);
    std::string getHistoryText (const juce::File& directory, const juce::String& count);

    static int getGitEnvironment (const juce::File& directory);
    static int getOperation (const juce::File& gitDirectory, const juce::StringArray& records, bool isOnBranch, bool hasTitStash);
    static juce::String getCurrentBranch (const juce::File& gitDirectory, const std::optional<juce::String>& branch);
    static void removeStaleMarkers (const juce::File& gitDirectory, const std::optional<juce::String>& branch, const std::optional<juce::String>& head, bool hasTitStash);
    static std::pair<int, int> getCommitCounts (const juce::File& directory, const juce::String& branch);
    static std::pair<int, int> getLeftRightCounts (const juce::File& directory, const juce::String& range);
    static bool hasSshKey();
    static bool hasUpstream (const juce::File& directory, const juce::String& branch);
    static bool isLfsReady (const juce::File& directory);
    static std::pair<int, std::string> getResult (const juce::File& directory, const jam::Strings& arguments, const std::function<void (std::string_view)>& onChunk = {});
    static std::optional<juce::String> getOutput (const juce::File& directory, const jam::Strings& arguments);
    static std::string getOutputText (const juce::File& directory, const jam::Strings& arguments);
    static jam::Strings getArguments (std::string_view commandLine, const juce::String& argument);
    static char getSeparator (const char* hexadecimal);
    static std::vector<std::string_view> getRecords (std::string_view output);
    static juce::StringArray getFields (std::string_view record);
    static std::string_view getBody (std::string_view record);
    static juce::ValueTree getRecord (const juce::StringArray& names);
    static void setChildren (juce::ValueTree target, juce::ValueTree source);
    static juce::String getBranchDetails (const juce::StringArray& fields, bool isCurrent);

    template <size_t numEntries>
    static int getFirstMatch (const std::array<std::pair<bool, int>, numEntries>& entries, int defaultValue)
    {
        for (const auto& [isMatch, value] : entries)
            if (isMatch) return value;

        return defaultValue;
    }

    static constexpr int threadCount { 1 };
    static constexpr int branchLine { 0 };
    static constexpr int originalHeadLine { 1 };
    static constexpr int stashLine { 1 };
    static constexpr int pinnedHashLine { 2 };
    static constexpr int recordsCapacity { 1024 * 1024 };
    static constexpr int recordLevel { 0 };
    static constexpr int childLevel { 1 };
    static constexpr int levelName { 0 };
    static constexpr int typeName { 1 };
    static constexpr int firstRowName { 2 };
    static constexpr int namesPerRow { 2 };
    static constexpr int hashField { 0 };
    static constexpr int dateField { 1 };
    static constexpr int valueField { 2 };
    static constexpr int addedField { 0 };
    static constexpr int deletedField { 1 };
    static constexpr int pathField { 2 };
    static constexpr int numCountFields { 3 };
    static constexpr int firstStage { 1 };
    static constexpr int firstStageHashField { 7 };
    static constexpr int unmergedPathField { 10 };
    static constexpr int messageField { 3 };
    static constexpr int nameField { 0 };
    static constexpr int currentField { 1 };
    static constexpr int shortHashField { 2 };
    static constexpr int subjectField { 3 };
    static constexpr int authorField { 4 };
    static constexpr int commitDateField { 5 };
    static constexpr int upstreamField { 6 };
    static constexpr int trackField { 7 };
    static constexpr const char* lineEnding { "\n" };
    static constexpr int minHttpUrlLength { 8 };

    const juce::Identifier titTag { jam::Format::toType (Id::tit) };
    const juce::Identifier gitTag { jam::Format::toType (Id::git) };
    TITModel& model;
    juce::ThreadPool pool { juce::ThreadPool::Options{}.withNumberOfThreads (threadCount) };
    std::optional<jam::Model::ParameterAttachment> directoryAttachment;
    juce::StringArray pendingCommandLines;
    juce::StringArray pendingFallbackCommandLines;
    jam::ByteFIFO records;
    juce::ValueTree pendingRecords { jam::Format::toType (Id::reading) };
    jam::Function::Map<juce::Identifier, jam::Function::pointerCapacity, void ()> feedCompletion;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TITGitProcessor)
};
