#include "Harness.h"

static jam::File getTestDirectory (const jam::ArgumentList& arguments)
{
    static constexpr std::string_view testDirectoryFlag { "--test-dir" };

    if (arguments.containsOption (testDirectoryFlag))
        return arguments.getFileForOption (testDirectoryFlag);

    const auto executableTests { jam::File::getCurrentExecutableFile().getParentDirectory().getParentDirectory().getParentDirectory() };

    if (executableTests.getChildFile (Harness::caseFileName).existsAsFile())
        return executableTests;

    return jam::File::getCurrentWorkingDirectory();
}

class Application : public jam::ApplicationBase
{
public:
    Application() = default;

    const jam::String getApplicationName() override
    {
        return jam::String { ProjectInfo::projectName };
    }

    const jam::String getApplicationVersion() override
    {
        return jam::String { ProjectInfo::versionString };
    }

    void initialise (const jam::String&) override
    {
        static constexpr std::string_view recordFlag { "--record" };
        static constexpr std::string_view debugBannerFlag { "--debug-banner" };

        const jam::ArgumentList arguments { getApplicationName(), getCommandLineParameterArray() };
        const auto positionalArguments (arguments.getPositionalArguments());
        EXPECT (not positionalArguments.isEmpty());

        harness = std::make_unique<Harness> (
            jam::ArgumentList::Argument { positionalArguments.at (0) }.resolveAsFile(),
            getTestDirectory (arguments),
            arguments.containsOption (recordFlag),
            arguments.containsOption (debugBannerFlag),
            [this] (int passedCount, int totalCount)
            {
                printf ("%d of %d passed\n", passedCount, totalCount);
                setApplicationReturnValue (passedCount == totalCount ? EXIT_SUCCESS : EXIT_FAILURE);
                quit();
            });
        harness->start();
    }

    void shutdown() override
    {
    }

private:
    std::unique_ptr<Harness> harness;

    JAM_DECLARE_NON_COPYABLE (Application)
};

START_JAM_APPLICATION (Application)
