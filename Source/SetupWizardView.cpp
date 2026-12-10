#include "SetupWizardView.h"
#include "TITStyle.h"

SetupWizardView::SetupWizardView (TITModel& modelToUse)
    : jam::PaneComponent (modelToUse, modelToUse.state)
{
    setWantsKeyboardFocus (true);
    model.state.addListener (this);
}

SetupWizardView::~SetupWizardView()
{
    model.state.removeListener (this);
}

void SetupWizardView::paint (jam::Graphics& g)
{
    jam::PaneComponent::paint (g);

    const auto& style { getStyle() };
    const auto step { static_cast<int> (model.state.getProperty (Id::setupStep.toJuceIdentifier(), static_cast<int> (map::SetupStep::welcome))) };
    const auto padding { style.getMetric<int> (Id::setupContentPadding) };

    TITStyle::drawTextLines (style, g, getContentBounds().reduced (padding, style.getMetric<int> (Id::setupContentPaddingVertical)), getStepLines (step));
}

void SetupWizardView::valueTreePropertyChanged (juce::ValueTree&, const juce::Identifier& property)
{
    if (jam::Identifier { property } == Id::setupStep or jam::Identifier { property } == Id::gitEnvironment or jam::Identifier { property } == Id::mode
        or jam::Identifier { property } == Id::message or jam::Identifier { property } == Id::publicKey)
        repaint();
}

jam::Strings SetupWizardView::getStepLines (int step) const
{
    const auto gitTree { model.state.getChildWithName (jam::Identifier::toType (Id::git).toJuceIdentifier()) };
    const auto gitEnv { static_cast<int> (gitTree.getProperty (Id::gitEnvironment.toJuceIdentifier(), static_cast<int> (map::GitEnvironment::ready))) };

    static const auto stepBuilders ([]
    {
        jam::Function::Map<int, jam::Function::pointerCapacity, jam::Strings (int, const juce::ValueTree&)> map;

        map.add (map::SetupStep::welcome, [] (int, int, const juce::ValueTree&)
        {
            jam::Strings out;
            out.add (text::Setup::welcomeTitle);
            out.add (std::string_view {});
            out.addArray (jam::Strings::fromLines (text::Setup::welcomeBody));
            out.add (std::string_view {});
            out.add (jam::String::charToString (Chars::openBracket) + text::Setup::continueButton + static_cast<char> (Chars::closeBracket));
            return out;
        });

        map.add (map::SetupStep::prerequisites, [] (int, int env, const juce::ValueTree&)
        {
            const bool hasGit { env != map::GitEnvironment::missingGit };
            const bool hasSsh { env != map::GitEnvironment::missingSsh };
            jam::Strings out;
            out.add (text::Setup::welcomeTitle);
            out.add (std::string_view {});
            out.add (hasGit ? text::Setup::gitFound : text::Setup::gitMissing);
            out.add (hasSsh ? text::Setup::sshFound : text::Setup::sshMissing);
            out.add (std::string_view {});

            if (not hasGit or not hasSsh)
            {
                out.addArray (jam::Strings::fromLines (text::Setup::installTools));
                out.add (std::string_view {});
                out.add (jam::String::charToString (Chars::openBracket) + text::Setup::recheck + static_cast<char> (Chars::closeBracket));
            }
            else
            {
                out.add (jam::String::charToString (Chars::openBracket) + text::Setup::continueButton + static_cast<char> (Chars::closeBracket));
            }

            return out;
        });

        map.add (map::SetupStep::generate, [] (int, int, const juce::ValueTree&)
        {
            return jam::Strings { std::string_view { text::Setup::generateTitle } };
        });

        map.add (map::SetupStep::displayKey, [] (int, int, const juce::ValueTree& stateTree)
        {
            jam::Strings out;
            out.add (text::Setup::keyTitle);
            out.add (std::string_view {});
            out.add (text::Setup::keyCopied);
            out.add (std::string_view {});
            out.add (jam::String { stateTree.getProperty (Id::publicKey.toJuceIdentifier()).toString() });
            out.add (std::string_view {});
            out.addArray (jam::Strings::fromLines (text::Setup::providers));
            out.add (std::string_view {});
            out.add (jam::String::charToString (Chars::openBracket) + text::Setup::continueButton + static_cast<char> (Chars::closeBracket));
            return out;
        });

        map.add (map::SetupStep::complete, [] (int, int, const juce::ValueTree&)
        {
            jam::Strings out;
            out.add (text::Setup::completeTitle);
            out.add (std::string_view {});
            out.add (text::Setup::completeBody);
            out.add (std::string_view {});
            out.add (jam::String::charToString (Chars::openBracket) + text::Setup::continueButton + static_cast<char> (Chars::closeBracket));
            return out;
        });

        map.add (map::SetupStep::error, [] (int, int, const juce::ValueTree& stateTree)
        {
            jam::Strings out;
            out.add (text::Setup::errorTitle);
            out.add (std::string_view {});

            if (const jam::String msg { stateTree.getProperty (Id::message.toJuceIdentifier()).toString() }; msg.isNotEmpty())
                out.add (msg);

            out.add (std::string_view {});
            out.add (text::Setup::errorHint);
            out.add (jam::String::charToString (Chars::openBracket) + text::Setup::goBack + static_cast<char> (Chars::closeBracket));
            return out;
        });

        return map;
    }());

    return stepBuilders.contains (step) ? stepBuilders.get (step, gitEnv, model.state) : jam::Strings {};
}
