#include "FixtureStage.h"
#include "TextNormalizer.h"

static constexpr std::string_view sessionDirectoryName { "tit-test" };
static constexpr std::string_view sourceTestsName { "tests" };
static constexpr std::string_view switchStateFileName { "switch-state.sh" };
static constexpr std::string_view homeDirectoryName { "home" };
static constexpr std::string_view repoDirectoryName { "repo" };
static constexpr std::string_view gitDirectoryName { ".git" };
static constexpr std::string_view homeVariable { "HOME" };
static constexpr std::string_view searchPathVariable { "PATH" };
static constexpr std::string_view gitExecutable { "git" };

#if !JAM_WINDOWS
static constexpr std::string_view defaultSearchPath { "/usr/bin:/bin" };
static constexpr std::string_view envExecutable { "/usr/bin/env" };
static constexpr std::string_view bashExecutable { "/bin/bash" };
#else
static constexpr std::string_view envExecutable { "env" };
static constexpr std::string_view bashExecutable { "bash" };
#endif

static constexpr std::string_view configDirectoryName { ".config" };
static constexpr std::string_view titConfigName { "tit" };
static constexpr std::string_view settingsFileName { "settings.md" };
static constexpr std::string_view themeFileName { "theme.md" };
static constexpr std::string_view sshDirectoryName { ".ssh" };
static constexpr std::string_view sshKeyFileName { "id_ed25519" };
static constexpr std::string_view sshKeyContent { "tit-test-key\n" };
static constexpr std::string_view typeState { "state" };
static constexpr std::string_view checkNoIndexLock { "no-index-lock" };
static constexpr std::string_view checkNoTimeTravel { "no-time-travel" };
static constexpr std::string_view checkConfigCreated { "config-created" };
static constexpr std::string_view checkInvalidSettings { "invalid-settings" };
static constexpr std::string_view checkInvalidTheme { "invalid-theme" };
static constexpr std::string_view gitStatusEntryName { "git-status.txt" };
static constexpr std::string_view gitLogEntryName { "git-log.txt" };
static constexpr std::string_view checkEntryName { "check.txt" };
static constexpr std::string_view indexLockFileName { "index.lock" };
static constexpr std::string_view timeTravelFileName { "TIT_TIME_TRAVEL" };
static constexpr size_t fullHashLength { 40 };
static constexpr size_t shortHashLength { 7 };

static jam::String getPresenceLine (std::string_view label, const jam::File& file)
{
    static constexpr std::string_view equalsSign { "=" };
    static constexpr std::string_view presentWord { "present" };
    static constexpr std::string_view absentWord { "absent" };
    return jam::String { label } + equalsSign + (file.exists() ? presentWord : absentWord) + static_cast<char> (Chars::newline);
}

static void writeConfigFixture (const jam::File& homeDirectory, std::string_view fileName, std::string_view content)
{
    const auto targetFile { homeDirectory.getChildFile (configDirectoryName).getChildFile (titConfigName).getChildFile (fileName) };
    [[maybe_unused]] const auto created { targetFile.getParentDirectory().createDirectory() };
    EXPECT (created.wasOk());
    [[maybe_unused]] const auto written { targetFile.replaceWithText (content) };
    EXPECT (written.wasOk());
}

FixtureStage::FixtureStage (const jam::File& testDirectoryFile)
    : sourceTestsDirectory (testDirectoryFile.getParentDirectory().getChildFile (sourceTestsName))
    , sessionDirectory (jam::File::getTempDirectory().getChildFile (sessionDirectoryName))
{
    sessionDirectory.deleteRecursively();
    [[maybe_unused]] const auto sessionCreated { sessionDirectory.createDirectory() };
    EXPECT (sessionCreated.wasOk());
    registerPostExitChecks();
    registerInvalidConfigWriters();
}

FixtureStage::~FixtureStage()
{
    sessionDirectory.deleteRecursively();
}

void FixtureStage::registerPostExitChecks()
{
    postExitChecks.add (jam::Identifier { checkNoIndexLock }, [this] (const jam::Identifier&, BaselineStore::Entries& entries)
    {
        const auto lockFile { caseRepoDirectory.getChildFile (gitDirectoryName).getChildFile (indexLockFileName) };
        entries.set (jam::String { checkEntryName }, BaselineStore::getBlock (getPresenceLine (indexLockFileName, lockFile)));
    });

    postExitChecks.add (jam::Identifier { checkNoTimeTravel }, [this] (const jam::Identifier&, BaselineStore::Entries& entries)
    {
        const auto markerFile { caseRepoDirectory.getChildFile (gitDirectoryName).getChildFile (timeTravelFileName) };
        entries.set (jam::String { checkEntryName }, BaselineStore::getBlock (getPresenceLine (timeTravelFileName, markerFile)));
    });

    postExitChecks.add (jam::Identifier { checkConfigCreated }, [this] (const jam::Identifier&, BaselineStore::Entries& entries)
    {
        const auto configRoot { caseHomeDirectory.getChildFile (configDirectoryName).getChildFile (titConfigName) };
        const jam::String checkText { getPresenceLine (settingsFileName, configRoot.getChildFile (settingsFileName))
                                      + getPresenceLine (themeFileName, configRoot.getChildFile (themeFileName)) };
        entries.set (jam::String { checkEntryName }, BaselineStore::getBlock (checkText));
    });
}

void FixtureStage::registerInvalidConfigWriters()
{
    invalidConfigWriters.add (jam::Identifier { checkInvalidSettings }, [this] (const jam::Identifier&)
    {
        static constexpr std::string_view invalidSettings { "# Settings\n\n| key | value |\n| --- | --- |\n| bogusKey | notValidValue |\n" };
        writeConfigFixture (caseHomeDirectory, settingsFileName, invalidSettings);
    });

    invalidConfigWriters.add (jam::Identifier { checkInvalidTheme }, [this] (const jam::Identifier&)
    {
        static constexpr std::string_view invalidTheme { "# Theme\n\n| key | value |\n| --- | --- |\n| bogusColor | #ZZZZZZ |\n" };
        writeConfigFixture (caseHomeDirectory, themeFileName, invalidTheme);
    });
}

void FixtureStage::prepareCase (std::string_view caseName)
{
    longHashes.clear();
    shortHashes.clear();
    caseDirectory = jam::File::getOrCreateDirectory (sessionDirectory, caseName);
    caseHomeDirectory = jam::File::getOrCreateDirectory (caseDirectory, homeDirectoryName);
    createSshKey();
    caseRepoDirectory = caseDirectory.getChildFile (repoDirectoryName);
}

void FixtureStage::createSshKey() const
{
    const auto sshDirectory { caseHomeDirectory.getChildFile (sshDirectoryName) };
    [[maybe_unused]] const auto sshDirectoryCreated { sshDirectory.createDirectory() };
    EXPECT (sshDirectoryCreated.wasOk());
    [[maybe_unused]] const auto sshKeyWritten { sshDirectory.getChildFile (sshKeyFileName).replaceWithText (sshKeyContent) };
    EXPECT (sshKeyWritten.wasOk());
}

void FixtureStage::stageRepository (std::string_view stateName, std::string_view checkName)
{
    stageSwitchScript (stateName);
    if (not checkName.empty())
    {
        const jam::Identifier checkId { checkName };

        if (invalidConfigWriters.contains (checkId))
            invalidConfigWriters.get (checkId);
    }

    loadRepoHashes();
}

void FixtureStage::stageSwitchScript (std::string_view stateName) const
{
    const auto sourceScript { sourceTestsDirectory.getChildFile (switchStateFileName) };
    const auto targetScript { caseDirectory.getChildFile (switchStateFileName) };
    [[maybe_unused]] const auto copied { sourceScript.copyFileTo (targetScript) };
    EXPECT (copied);
#if ! JAM_WINDOWS
    const auto executable { targetScript.setExecutePermission (true) };
    EXPECT (executable);
#else
    jam::ignoreUnused (targetScript.setExecutePermission (true));
#endif
    jam::ChildProcess process {};
    [[maybe_unused]] const auto started { process.start (jam::Strings { bashExecutable, targetScript.getFullPathName(), stateName }, caseDirectory, getIsolatedEnvironment()) };
    EXPECT (started);
    [[maybe_unused]] const auto outputs { process.readAllProcessOutputs (jam::Span<const uint8_t> {}) };
    const bool isFinished { process.waitForProcessToFinish (jam::ChildProcess::waitForever) };
    EXPECT (isFinished);
    EXPECT (process.getExitCode() == 0);
}

void FixtureStage::loadRepoHashes()
{
    if (caseRepoDirectory.getChildFile (gitDirectoryName).exists())
    {
        jam::ChildProcess process;
        [[maybe_unused]] const auto started { process.start (jam::Strings { gitExecutable, "-C", caseRepoDirectory.getFullPathName(), "log", "--all", "--format=%H%n%h" }, caseDirectory, getIsolatedEnvironment()) };
        EXPECT (started);
        const auto [outputBytes, errorBytes] { process.readAllProcessOutputs (jam::Span<const uint8_t> {}) };
        const bool isFinished { process.waitForProcessToFinish (jam::ChildProcess::waitForever) };
        EXPECT (isFinished);
        jam::ignoreUnused (errorBytes);

        if (process.getExitCode() == 0)
        {
            static constexpr char newlineChar { static_cast<char> (Chars::newline) };
            const auto lines (jam::Strings::fromTokens (outputBytes.getView(), std::string_view { &newlineChar, 1 }, std::string_view {}));

            for (const auto& line : lines)
            {
                const auto trimmed { line.trim() };

                if (trimmed.size() == fullHashLength)
                    longHashes.add (trimmed);
                else if (trimmed.size() == shortHashLength)
                    shortHashes.add (trimmed);
            }
        }
    }
}

void FixtureStage::addPostExitEntries (std::string_view caseType, std::string_view checkName, BaselineStore::Entries& entries)
{
    if (caseType.compare (typeState) == 0 and caseRepoDirectory.getChildFile (gitDirectoryName).exists())
    {
        addGitCapture (gitStatusEntryName, jam::Strings { gitExecutable, "-C", caseRepoDirectory.getFullPathName(), "status", "--porcelain=v2", "--branch" }, entries);
        addGitCapture (gitLogEntryName, jam::Strings { gitExecutable, "-C", caseRepoDirectory.getFullPathName(), "log", "--format=%H%x09%s" }, entries);
    }

    if (not checkName.empty())
    {
        const jam::Identifier checkId { checkName };

        if (postExitChecks.contains (checkId))
            postExitChecks.get (checkId, entries);
    }
}

void FixtureStage::addGitCapture (std::string_view entryName, const jam::Strings& arguments, BaselineStore::Entries& entries) const
{
    jam::ChildProcess process;
    [[maybe_unused]] const auto started { process.start (arguments, caseDirectory, getIsolatedEnvironment()) };
    EXPECT (started);
    const auto [outputBytes, errorBytes] { process.readAllProcessOutputs (jam::Span<const uint8_t> {}) };
    const bool isFinished { process.waitForProcessToFinish (jam::ChildProcess::waitForever) };
    EXPECT (isFinished);
    EXPECT (process.getExitCode() == 0);
    jam::ignoreUnused (errorBytes);
    entries.set (jam::String { entryName }, BaselineStore::getBlock (TextNormalizer::getNormalized (outputBytes.getView(), caseHomeDirectory, caseDirectory, longHashes, shortHashes)));
}

void FixtureStage::cleanCase()
{
    caseDirectory.deleteRecursively();
}

void FixtureStage::cleanSession()
{
    sessionDirectory.deleteRecursively();
}

jam::Array<std::pair<jam::String, jam::String>> FixtureStage::getIsolatedEnvironment() const
{
    jam::Array<std::pair<jam::String, jam::String>> environment;
    environment.add (std::pair<jam::String, jam::String> { jam::String { homeVariable }, caseHomeDirectory.getFullPathName() });
#if !JAM_WINDOWS
    const auto searchPath { jam::SystemStats::getEnvironmentVariable (searchPathVariable, defaultSearchPath) };
#else
    const auto searchPath { jam::SystemStats::getEnvironmentVariable (searchPathVariable) };
    EXPECT (not searchPath.isEmpty());
#endif
    environment.add (std::pair<jam::String, jam::String> { jam::String { searchPathVariable }, searchPath });
    return environment;
}

const jam::File& FixtureStage::getCaseDirectory() const noexcept { return caseDirectory; }
const jam::File& FixtureStage::getCaseHomeDirectory() const noexcept { return caseHomeDirectory; }
const jam::File& FixtureStage::getCaseRepoDirectory() const noexcept { return caseRepoDirectory; }
const jam::Strings& FixtureStage::getLongHashes() const noexcept { return longHashes; }
const jam::Strings& FixtureStage::getShortHashes() const noexcept { return shortHashes; }

jam::String FixtureStage::getEnvCommandArguments (const jam::File& homeDirectory, const jam::File& executable, std::string_view extraArguments)
{
    static constexpr std::string_view homeAssign { "HOME=" };
    const jam::String homeAssignment { jam::String { homeAssign } + homeDirectory.getFullPathName() };
    jam::String command { homeAssignment.quoted() + " " + executable.getFullPathName().quoted() };

    if (not extraArguments.empty())
    {
        command.pushBack (static_cast<char> (Chars::space));
        command += extraArguments;
    }

    return command;
}

std::string_view FixtureStage::getEnvExecutable() noexcept
{
    return envExecutable;
}
