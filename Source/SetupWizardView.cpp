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

void SetupWizardView::paint (juce::Graphics& g)
{
    jam::PaneComponent::paint (g);

    const auto& style { static_cast<const TITStyle&> (getLookAndFeel()) };
    const auto step { static_cast<int> (model.state.getProperty (Id::setupStep, static_cast<int> (map::SetupStep::welcome))) };
    const auto padding { style.getMetric (Id::setupContentPadding) };

    style.drawTextLines (g, getContentBounds().reduced (padding, 1), getStepLines (step));
}

void SetupWizardView::valueTreePropertyChanged (juce::ValueTree&, const juce::Identifier& property)
{
    if (property == Id::setupStep or property == Id::gitEnvironment or property == Id::mode
        or property == Id::message or property == Id::publicKey)
        repaint();
}

juce::StringArray SetupWizardView::getStepLines (int step) const
{
    const auto gitTree { model.state.getChildWithName (jam::Format::toType (Id::git)) };
    const auto gitEnv { static_cast<int> (gitTree.getProperty (Id::gitEnvironment, static_cast<int> (map::GitEnvironment::ready))) };

    static const auto stepBuilders ([]
    {
        jam::Function::Map<int, jam::Function::pointerCapacity, juce::StringArray (int, const juce::ValueTree&)> map;

        map.add (map::SetupStep::welcome, [] (int, int, const juce::ValueTree&)
        {
            juce::StringArray out;
            out.add (juce::String::fromUTF8 (text::Setup::welcomeTitle));
            out.add ({});
            out.addArray (juce::StringArray::fromLines (juce::String::fromUTF8 (text::Setup::welcomeBody)));
            out.add ({});
            out.add (juce::String::charToString (Chars::openBracket) + juce::String::fromUTF8 (text::Setup::continueButton) + juce::String::charToString (Chars::closeBracket));
            return out;
        });

        map.add (map::SetupStep::prerequisites, [] (int, int env, const juce::ValueTree&)
        {
            const bool hasGit { env != map::GitEnvironment::missingGit };
            const bool hasSsh { env != map::GitEnvironment::missingSsh };
            juce::StringArray out;
            out.add (juce::String::fromUTF8 (text::Setup::welcomeTitle));
            out.add ({});
            out.add (juce::String::fromUTF8 (hasGit ? text::Setup::gitFound : text::Setup::gitMissing));
            out.add (juce::String::fromUTF8 (hasSsh ? text::Setup::sshFound : text::Setup::sshMissing));
            out.add ({});

            if (not hasGit or not hasSsh)
            {
                out.addArray (juce::StringArray::fromLines (juce::String::fromUTF8 (text::Setup::installTools)));
                out.add ({});
                out.add (juce::String::charToString (Chars::openBracket) + juce::String::fromUTF8 (text::Setup::recheck) + juce::String::charToString (Chars::closeBracket));
            }
            else
            {
                out.add (juce::String::charToString (Chars::openBracket) + juce::String::fromUTF8 (text::Setup::continueButton) + juce::String::charToString (Chars::closeBracket));
            }

            return out;
        });

        map.add (map::SetupStep::generate, [] (int, int, const juce::ValueTree&)
        {
            return juce::StringArray { juce::String::fromUTF8 (text::Setup::generateTitle) };
        });

        map.add (map::SetupStep::displayKey, [] (int, int, const juce::ValueTree& stateTree)
        {
            juce::StringArray out;
            out.add (juce::String::fromUTF8 (text::Setup::keyTitle));
            out.add ({});
            out.add (juce::String::fromUTF8 (text::Setup::keyCopied));
            out.add ({});
            out.add (stateTree.getProperty (Id::publicKey).toString());
            out.add ({});
            out.addArray (juce::StringArray::fromLines (juce::String::fromUTF8 (text::Setup::providers)));
            out.add ({});
            out.add (juce::String::charToString (Chars::openBracket) + juce::String::fromUTF8 (text::Setup::continueButton) + juce::String::charToString (Chars::closeBracket));
            return out;
        });

        map.add (map::SetupStep::complete, [] (int, int, const juce::ValueTree&)
        {
            juce::StringArray out;
            out.add (juce::String::fromUTF8 (text::Setup::completeTitle));
            out.add ({});
            out.add (juce::String::fromUTF8 (text::Setup::completeBody));
            out.add ({});
            out.add (juce::String::charToString (Chars::openBracket) + juce::String::fromUTF8 (text::Setup::continueButton) + juce::String::charToString (Chars::closeBracket));
            return out;
        });

        map.add (map::SetupStep::error, [] (int, int, const juce::ValueTree& stateTree)
        {
            juce::StringArray out;
            out.add (juce::String::fromUTF8 (text::Setup::errorTitle));
            out.add ({});

            if (const auto msg { stateTree.getProperty (Id::message).toString() }; msg.isNotEmpty())
                out.add (msg);

            out.add ({});
            out.add (juce::String::fromUTF8 (text::Setup::errorHint));
            out.add (juce::String::charToString (Chars::openBracket) + juce::String::fromUTF8 (text::Setup::goBack) + juce::String::charToString (Chars::closeBracket));
            return out;
        });

        return map;
    }());

    return stepBuilders.contains (step) ? stepBuilders.get (step, gitEnv, model.state) : juce::StringArray {};
}
