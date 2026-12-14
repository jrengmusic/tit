#include "SetupWizardView.h"
#include "TITStyle.h"

SetupWizardView::SetupWizardView (jam::Properties properties)
    : jam::PaneComponent (properties)
{
    setWantsKeyboardFocus (true);
    getProperties().addListener (this);
}

SetupWizardView::~SetupWizardView()
{
    getProperties().removeListener (this);
}

void SetupWizardView::paint (jam::Graphics& g)
{
    jam::PaneComponent::paint (g);

    const auto& style { getStyle() };
    const auto step { jam::PropertyConvert::toInt (getProperties().getProperty (Id::setupStep, static_cast<int> (map::SetupStep::welcome))) };
    const auto padding { style.getMetric<int> (Id::setupContentPadding) };

    TITStyle::drawTextLines (style, g, getContentBounds().reduced (padding, style.getMetric<int> (Id::setupContentPaddingVertical)), getStepLines (step));
}

void SetupWizardView::propertyChanged (jam::Properties&, const jam::Identifier& property)
{
    if (property == Id::setupStep or property == Id::gitEnvironment or property == Id::mode
        or property == Id::message or property == Id::publicKey)
        repaint();
}

jam::Strings SetupWizardView::getStepLines (int step) const
{
    const auto gitTree { getProperties().getChildWithName (jam::Identifier::toType (Id::git)) };
    const auto gitEnv { jam::PropertyConvert::toInt (gitTree.getProperty (Id::gitEnvironment, static_cast<int> (map::GitEnvironment::ready))) };

    static const auto stepBuilders ([]
    {
        jam::Function::Map<int, jam::Function::pointerCapacity, jam::Strings (int, const jam::Properties&)> map;

        map.add (map::SetupStep::welcome, [] (int, int, const jam::Properties&)
        {
            jam::Strings out;
            out.add (text::Setup::welcomeTitle);
            out.add (std::string_view {});
            out.addArray (jam::Strings::fromLines (text::Setup::welcomeBody));
            out.add (std::string_view {});
            out.add (jam::String::charToString (Chars::openBracket) + text::Setup::continueButton + static_cast<char> (Chars::closeBracket));
            return out;
        });

        map.add (map::SetupStep::prerequisites, [] (int, int env, const jam::Properties&)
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

        map.add (map::SetupStep::generate, [] (int, int, const jam::Properties&)
        {
            return jam::Strings { std::string_view { text::Setup::generateTitle } };
        });

        map.add (map::SetupStep::displayKey, [] (int, int, const jam::Properties& stateTree)
        {
            jam::Strings out;
            out.add (text::Setup::keyTitle);
            out.add (std::string_view {});
            out.add (text::Setup::keyCopied);
            out.add (std::string_view {});
            out.add (jam::PropertyConvert::toString (stateTree.getProperty (Id::publicKey)));
            out.add (std::string_view {});
            out.addArray (jam::Strings::fromLines (text::Setup::providers));
            out.add (std::string_view {});
            out.add (jam::String::charToString (Chars::openBracket) + text::Setup::continueButton + static_cast<char> (Chars::closeBracket));
            return out;
        });

        map.add (map::SetupStep::complete, [] (int, int, const jam::Properties&)
        {
            jam::Strings out;
            out.add (text::Setup::completeTitle);
            out.add (std::string_view {});
            out.add (text::Setup::completeBody);
            out.add (std::string_view {});
            out.add (jam::String::charToString (Chars::openBracket) + text::Setup::continueButton + static_cast<char> (Chars::closeBracket));
            return out;
        });

        map.add (map::SetupStep::error, [] (int, int, const jam::Properties& stateTree)
        {
            jam::Strings out;
            out.add (text::Setup::errorTitle);
            out.add (std::string_view {});

            if (const auto msg { jam::PropertyConvert::toString (stateTree.getProperty (Id::message)) }; msg.isNotEmpty())
                out.add (msg);

            out.add (std::string_view {});
            out.add (text::Setup::errorHint);
            out.add (jam::String::charToString (Chars::openBracket) + text::Setup::goBack + static_cast<char> (Chars::closeBracket));
            return out;
        });

        return map;
    }());

    return stepBuilders.contains (step) ? stepBuilders.get (step, gitEnv, getProperties()) : jam::Strings {};
}
