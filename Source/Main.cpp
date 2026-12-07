#include <JuceHeader.h>
#include "generated/Generated.h"
#include "Logo.h"
#include "TITProcessor.h"

#ifdef _WIN32
#include <io.h>
#include <windows.h>
#else
#include <unistd.h>
#endif

static void printError (std::string_view argument, std::string_view message)
{
    const auto errorLine { jam::String { ProjectInfo::projectName }
                           + Id::diagnosticSeparator
                           + argument
                           + Id::diagnosticSeparator
                           + message
                           + static_cast<char> (Chars::newline) };
    fwrite (errorLine.data(), sizeof (char), errorLine.size(), stderr);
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
    fwrite (versionLine.data(), sizeof (char), versionLine.size(), stdout);
}

static void writeHelp()
{
    const BinaryData::Raw binary { files::titHelp };
    assert (binary.exists());
    jam::TerminalPage page { { BinaryData::fetcher }, jam::Strings { files::styleSheet } };
    const auto columnWidth { page.getWidth() };
    const auto bannerRows { jam::StyleManager::getInstance()->getMetrics<int> (jam::CssDocument::getSheetType (files::styleSheet), Id::bannerRows) };

    juce::MemoryOutputStream frame;
    jam::TerminalBuffer buffer;

    {
        buffer.prepare (columnWidth, bannerRows, bannerRows);
        jam::TerminalGraphicsContext context { buffer, *jam::Colours::getInstance() };
        juce::Graphics g { context };
        jam::Svg::drawBraille (g, { 0, 0, columnWidth, bannerRows }, getLogo());
    }

    buffer.process();
    buffer.writeToStream (frame, page.getLookAndFeel());
    frame << static_cast<char> (Chars::newline);
    frame.write (binary.data, static_cast<size_t> (binary.size));

    fwrite (frame.getData(), sizeof (char), frame.getDataSize(), stdout);
}


static const jam::Function::Map<jam::Identifier, jam::Function::pointerCapacity, int ()>& getFlags()
{
    static const auto flags (
        []
        {
            jam::Function::Map<jam::Identifier, jam::Function::pointerCapacity, int ()> flags;

            flags.add (Id::version, [] (const jam::Identifier&) { writeVersion(); return EXIT_SUCCESS; });
            flags.add (Id::help, [] (const jam::Identifier&) { writeHelp(); return EXIT_SUCCESS; });

            return flags;
        }()
    );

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

    const juce::String getApplicationName() override { return ProjectInfo::projectName; }
    const juce::String getApplicationVersion() override { return ProjectInfo::versionString; }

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
#if JUCE_WINDOWS
        _putenv_s (text::Git::terminalPromptVariable, text::Git::terminalPromptValue);
        _putenv_s (text::Git::editorVariable, text::Git::editorValue);
#else
        setenv (text::Git::terminalPromptVariable, text::Git::terminalPromptValue, shouldOverwrite);
        setenv (text::Git::editorVariable, text::Git::editorValue, shouldOverwrite);
#endif
    }

    void clearScreenOnTerminal() override
    {
        const BinaryData::Raw erase { files::screenErase };
        assert (erase.exists());
        fwrite (erase.data, sizeof (char), static_cast<size_t> (erase.size), stdout);
        fflush (stdout);
    }

private:
    static constexpr int shouldOverwrite { 1 };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Application)
};

START_JUCE_APPLICATION (Application)
