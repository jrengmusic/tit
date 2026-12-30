#include <jam.h>
#include "generated/Generated.h"
#include "Logo.h"
#include "TITProcessor.h"

static void printError (std::string_view argument, std::string_view message)
{
    const auto errorLine { jam::String { ProjectInfo::projectName }
                           + Id::diagnosticSeparator
                           + argument
                           + Id::diagnosticSeparator
                           + message
                           + static_cast<char> (Chars::newline) };
    const size_t written { fwrite (errorLine.data(), sizeof (char), errorLine.size(), stderr) };
    EXPECT (written == errorLine.size());
}

static constexpr int flagArgIndex { 0 };
static constexpr int flagOnlyArgumentCount { 1 };

static void writeVersion()
{
    const auto versionLine { jam::String { ProjectInfo::projectName }
                             + static_cast<char> (Chars::space)
                             + ProjectInfo::versionString
                             + static_cast<char> (Chars::space)
                             + static_cast<char> (Chars::openParen)
                             + CAST_COMMIT
                             + static_cast<char> (Chars::closeParen)
                             + static_cast<char> (Chars::newline) };
    const size_t written { fwrite (versionLine.data(), sizeof (char), versionLine.size(), stdout) };
    EXPECT (written == versionLine.size());
}

static void writeHelp()
{
    const BinaryData::Raw binary { files::titHelp };
    EXPECT (binary.exists());
    jam::TerminalPage page { { BinaryData::fetcher }, jam::Strings { files::styleSheet } };
    const auto columnWidth { page.getWidth() };
    const auto bannerRows { page.getStyle().getMetric<int> (Id::bannerRows) };

    jam::MemoryOutputStream frame;
    jam::TerminalBuffer buffer;

    {
        buffer.prepare (columnWidth, bannerRows, bannerRows);
        jam::TerminalGraphicsContext context { buffer, page.getStyle().getAppearanceColours() };
        jam::Graphics graphics { context };
        jam::Svg::drawBraille (graphics, { 0, 0, columnWidth, bannerRows }, getLogo());
    }

    buffer.process();
    buffer.writeToStream (frame, page.getStyle().getAppearanceColours());
    frame << static_cast<char> (Chars::newline);
    frame.write (binary.data, static_cast<size_t> (binary.size));

    const size_t written { fwrite (frame.getData(), sizeof (char), frame.getDataSize(), stdout) };
    EXPECT (written == frame.getDataSize());
}


static const jam::Function::Map<jam::Identifier, jam::Function::pointerCapacity, int ()>& getFlags()
{
    static const auto flags {
        []
        {
            jam::Function::Map<jam::Identifier, jam::Function::pointerCapacity, int ()> table {};

            table.add (Id::version, [] (const jam::Identifier&) { writeVersion(); return EXIT_SUCCESS; });
            table.add (Id::help, [] (const jam::Identifier&) { writeHelp(); return EXIT_SUCCESS; });

            return table;
        }()
    };

    return flags;
}

static std::string_view getFlagWord (std::string_view argument)
{
    const std::string_view doubleDash { Chars::doubleDash };

    if (argument.compare (0, doubleDash.size(), doubleDash) == 0)
        return argument.substr (doubleDash.size());

    return {};
}

static int runArguments (const jam::Strings& arguments)
{
    const jam::String argument { arguments.size() >= flagOnlyArgumentCount ? arguments.at (flagArgIndex) : jam::String {} };
    const auto word { arguments.size() == flagOnlyArgumentCount ? getFlagWord (argument) : std::string_view {} };
    const jam::Identifier flag { word.empty() ? jam::Identifier {} : jam::Identifier { word } };

    if (getFlags().contains (flag)) return getFlags().get (flag);

    if (arguments.size() >= flagOnlyArgumentCount)
    {
        printError (argument, text::Diagnostics::failFlagUnknown);
        return EXIT_FAILURE;
    }

    writeHelp();
    return EXIT_SUCCESS;
}

class Application : public jam::TerminalApp
{
public:
    Application()
        : jam::TerminalApp (BinaryData::fetcher)
    {
    }
    const jam::String getApplicationName() override { return ProjectInfo::projectName; }
    const jam::String getApplicationVersion() override { return ProjectInfo::versionString; }

protected:
    std::unique_ptr<jam::TerminalAppProcessor> createProcessor() override
    {
        return std::make_unique<TITProcessor>();
    }

    int runCommandLine (const jam::Strings& arguments) override
    {
        return runArguments (arguments);
    }

    void prepareEnvironment() override
    {
        jam::SystemStats::setEnvironmentVariable (text::Git::terminalPromptVariable, text::Git::terminalPromptValue);
        jam::SystemStats::setEnvironmentVariable (text::Git::editorVariable, text::Git::editorValue);
    }

    void clearScreenOnTerminal() override
    {
        const BinaryData::Raw erase { files::screenErase };
        EXPECT (erase.exists());
        const size_t expected { static_cast<size_t> (erase.size) };
        const size_t written { fwrite (erase.data, sizeof (char), expected, stdout) };
        EXPECT (written == expected);
        fflush (stdout);
    }

private:
    JAM_DECLARE_NON_COPYABLE (Application)
};

START_JAM_APPLICATION (Application)
