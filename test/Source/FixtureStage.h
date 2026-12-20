#pragma once
#include "BaselineStore.h"

class FixtureStage
{
public:
    explicit FixtureStage (const jam::File& testDirectoryFile);

    void prepareCase (const jam::String& caseName);
    void stageRepository (const jam::String& stateName, const jam::String& checkName);
    void collectPostExit (const jam::String& caseType, const jam::String& checkName, BaselineStore::Entries& entries);
    void cleanCase();
    void cleanSession();

    jam::Array<std::pair<jam::String, jam::String>> getIsolatedEnvironment() const;
    const jam::File& getCaseDirectory() const noexcept;
    const jam::File& getCaseHomeDirectory() const noexcept;
    const jam::File& getCaseRepoDirectory() const noexcept;
    const jam::Strings& getLongHashes() const noexcept;
    const jam::Strings& getShortHashes() const noexcept;

    static jam::String getEnvCommandArguments (const jam::File& homeDir, const jam::File& executable, const jam::String& extraArgs);
    static std::string_view getEnvExecutable() noexcept;

private:
    void registerChecks();
    void createSshKey() const;
    void stageSwitchScript (const jam::String& stateName) const;
    void loadRepoHashes();
    void runGitCapture (const jam::String& entryName, const jam::Strings& arguments, BaselineStore::Entries& entries) const;

    jam::File sourceTestsDirectory;
    jam::File sessionDirectory;
    jam::File caseDirectory;
    jam::File caseHomeDirectory;
    jam::File caseRepoDirectory;
    jam::Strings longHashes;
    jam::Strings shortHashes;
    jam::Function::Map<jam::Identifier, jam::Function::pointerCapacity, void (BaselineStore::Entries&)> postExitChecks;
    jam::Function::Map<jam::Identifier, jam::Function::pointerCapacity, void()> invalidConfigWriters;

    JAM_DECLARE_NON_COPYABLE (FixtureStage)
};
