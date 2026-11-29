/*******************************************************************************
                        Codegen Annotated Source of Truth
————————————————————————————————————————————————————————————————————————————————

            ░░████████████░░████████████░░████████████░░████████████
            ░░████  ░░████░░████  ░░████░░████  ░░████    ░░████
            ░░████        ░░████  ░░████░░████            ░░████
            ░░████        ░░████████████░░████████████    ░░████
            ░░████        ░░████  ░░████        ░░████    ░░████
            ░░████  ░░████░░████  ░░████░░████  ░░████    ░░████
            ░░████████████░░████  ░░████░░████████████    ░░████

————————————————————————————————————————————————————————————————————————————————
                         FOR YOUR EYES ONLY, DO NOT EDIT
********************************************************************************/

#include <JuceHeader.h>
#include "Generated.h"

namespace Id
{
/*_____________________________________________________________________________*/

/** @brief TIT vocabulary — the words of the titc command line and of the state tree. */

    const juce::Identifier help                   { juce::String::fromUTF8 ("help") };
    const juce::Identifier tit                    { juce::String::fromUTF8 ("tit") };
    const juce::Identifier terminalInput          { juce::String::fromUTF8 ("terminalInput") };
    const juce::Identifier numKeyPresses          { juce::String::fromUTF8 ("numKeyPresses") };
    const juce::Identifier git                    { juce::String::fromUTF8 ("git") };
    const juce::Identifier gitEnvironment         { juce::String::fromUTF8 ("gitEnvironment") };
    const juce::Identifier operation              { juce::String::fromUTF8 ("operation") };
    const juce::Identifier workingTree            { juce::String::fromUTF8 ("workingTree") };
    const juce::Identifier modifiedCount          { juce::String::fromUTF8 ("modifiedCount") };
    const juce::Identifier timeline               { juce::String::fromUTF8 ("timeline") };
    const juce::Identifier commitsAhead           { juce::String::fromUTF8 ("commitsAhead") };
    const juce::Identifier commitsBehind          { juce::String::fromUTF8 ("commitsBehind") };
    const juce::Identifier remote                 { juce::String::fromUTF8 ("remote") };
    const juce::Identifier currentBranch          { juce::String::fromUTF8 ("currentBranch") };
    const juce::Identifier currentHash            { juce::String::fromUTF8 ("currentHash") };
    const juce::Identifier hasUpstream            { juce::String::fromUTF8 ("hasUpstream") };
    const juce::Identifier isDetached             { juce::String::fromUTF8 ("isDetached") };
    const juce::Identifier isTitTimeTravel        { juce::String::fromUTF8 ("isTitTimeTravel") };
    const juce::Identifier isUsingLfs             { juce::String::fromUTF8 ("isUsingLfs") };
    const juce::Identifier isLfsReady             { juce::String::fromUTF8 ("isLfsReady") };
    const juce::Identifier isRunning              { juce::String::fromUTF8 ("isRunning") };
    const juce::Identifier console                { juce::String::fromUTF8 ("console") };
    const juce::Identifier shortcut               { juce::String::fromUTF8 ("shortcut") };
    const juce::Identifier emoji                  { juce::String::fromUTF8 ("emoji") };
    const juce::Identifier commandLines           { juce::String::fromUTF8 ("commandLines") };
    const juce::Identifier isQuitConfirmActive    { juce::String::fromUTF8 ("isQuitConfirmActive") };
    const juce::Identifier isClearConfirmActive   { juce::String::fromUTF8 ("isClearConfirmActive") };
    const juce::Identifier remoteUrl              { juce::String::fromUTF8 ("remoteUrl") };
    const juce::Identifier pullMergeDiverged      { juce::String::fromUTF8 ("pullMergeDiverged") };
    const juce::Identifier numShellExits          { juce::String::fromUTF8 ("numShellExits") };
    const juce::Identifier history                { juce::String::fromUTF8 ("history") };
    const juce::Identifier reading                { juce::String::fromUTF8 ("reading") };
    const juce::Identifier selectedIndex          { juce::String::fromUTF8 ("selectedIndex") };
    const juce::Identifier isCacheReady           { juce::String::fromUTF8 ("isCacheReady") };
    const juce::Identifier numRecords             { juce::String::fromUTF8 ("numRecords") };
    const juce::Identifier patch                  { juce::String::fromUTF8 ("patch") };
    const juce::Identifier numCommits             { juce::String::fromUTF8 ("numCommits") };
    const juce::Identifier source                 { juce::String::fromUTF8 ("source") };
    const juce::Identifier argumentPrefix         { juce::String::fromUTF8 ("argumentPrefix") };
    const juce::Identifier argumentSuffix         { juce::String::fromUTF8 ("argumentSuffix") };
    const juce::Identifier historyLoading         { juce::String::fromUTF8 ("historyLoading") };
    const juce::Identifier fileHistoryLoading     { juce::String::fromUTF8 ("fileHistoryLoading") };
    const juce::Identifier titStash               { juce::String::fromUTF8 ("titStash") };
    const juce::Identifier originalBranch         { juce::String::fromUTF8 ("originalBranch") };
    const juce::Identifier originalHead           { juce::String::fromUTF8 ("originalHead") };
    const juce::Identifier pinOriginalHead        { juce::String::fromUTF8 ("pinOriginalHead") };
    const juce::Identifier headHash               { juce::String::fromUTF8 ("headHash") };
    const juce::Identifier isMerging              { juce::String::fromUTF8 ("isMerging") };
    const juce::Identifier isRebasing             { juce::String::fromUTF8 ("isRebasing") };
    const juce::Identifier mergeName              { juce::String::fromUTF8 ("mergeName") };
    const juce::Identifier commitDate             { juce::String::fromUTF8 ("commitDate") };
    const juce::Identifier conflict               { juce::String::fromUTF8 ("conflict") };
    const juce::Identifier branches               { juce::String::fromUTF8 ("branches") };
    const juce::Identifier isCurrent              { juce::String::fromUTF8 ("isCurrent") };
    const juce::Identifier pushedCount            { juce::String::fromUTF8 ("pushedCount") };
    const juce::Identifier rebase                 { juce::String::fromUTF8 ("rebase") };
    const juce::Identifier hasOriginalStash       { juce::String::fromUTF8 ("hasOriginalStash") };
    const juce::Identifier base                   { juce::String::fromUTF8 ("base") };
    const juce::Identifier ours                   { juce::String::fromUTF8 ("ours") };
    const juce::Identifier theirs                 { juce::String::fromUTF8 ("theirs") };
    const juce::Identifier timeTravelHistory      { juce::String::fromUTF8 ("timeTravelHistory") };
    const juce::Identifier timeTravelFilesHistory { juce::String::fromUTF8 ("timeTravelFilesHistory") };
    const juce::Identifier preferences            { juce::String::fromUTF8 ("preferences") };
    const juce::Identifier autoUpdate             { juce::String::fromUTF8 ("autoUpdate") };
    const juce::Identifier updateInterval         { juce::String::fromUTF8 ("updateInterval") };
    const juce::Identifier theme                  { juce::String::fromUTF8 ("theme") };
    const juce::Identifier historyCount           { juce::String::fromUTF8 ("historyCount") };
    const juce::Identifier isUpdating             { juce::String::fromUTF8 ("isUpdating") };
    const juce::Identifier isRemoteReachable      { juce::String::fromUTF8 ("isRemoteReachable") };
    const juce::Identifier lastActivity           { juce::String::fromUTF8 ("lastActivity") };
    const juce::Identifier setupStep              { juce::String::fromUTF8 ("setupStep") };
    const juce::Identifier clonePath              { juce::String::fromUTF8 ("clonePath") };
    const juce::Identifier remoteHead             { juce::String::fromUTF8 ("remoteHead") };
    const juce::Identifier isLfsBinaryAvailable   { juce::String::fromUTF8 ("isLfsBinaryAvailable") };
    const juce::Identifier configAddRemote        { juce::String::fromUTF8 ("configAddRemote") };
    const juce::Identifier checkingRemote         { juce::String::fromUTF8 ("checkingRemote") };
    const juce::Identifier textEditor             { juce::String::fromUTF8 ("textEditor") };
    const juce::Identifier minColumns             { juce::String::fromUTF8 ("minColumns") };
    const juce::Identifier menuWidth              { juce::String::fromUTF8 ("menuWidth") };
    const juce::Identifier bannerPadding          { juce::String::fromUTF8 ("bannerPadding") };
    const juce::Identifier minRows                { juce::String::fromUTF8 ("minRows") };
    const juce::Identifier bannerWidthRatio       { juce::String::fromUTF8 ("bannerWidthRatio") };
    const juce::Identifier descriptionIndent      { juce::String::fromUTF8 ("descriptionIndent") };
    const juce::Identifier spinner                { juce::String::fromUTF8 ("spinner") };
    const juce::Identifier spinnerInterval        { juce::String::fromUTF8 ("spinnerInterval") };
    const juce::Identifier header                 { juce::String::fromUTF8 ("header") };
    const juce::Identifier separator              { juce::String::fromUTF8 ("separator") };
    const juce::Identifier workingTreeDescription { juce::String::fromUTF8 ("workingTreeDescription") };
    const juce::Identifier timelineDescription    { juce::String::fromUTF8 ("timelineDescription") };
    const juce::Identifier footer                 { juce::String::fromUTF8 ("footer") };
    const juce::Identifier isEnabled              { juce::String::fromUTF8 ("isEnabled") };
    const juce::Identifier banner                 { juce::String::fromUTF8 ("banner") };

/**______________________________END OF NAMESPACE______________________________*/
}// namespace Id
namespace files
{
/*_____________________________________________________________________________*/

/** @brief File names titc reads and writes. */

const juce::String titcHelp             { juce::String::fromUTF8 ("HELP.frame") };
const juce::String screenErase          { juce::String::fromUTF8 ("erase.frame") };
const juce::String gitDirectory         { juce::String::fromUTF8 (".git") };
const juce::String indexLock            { juce::String::fromUTF8 ("index.lock") };
const juce::String dirtyOperationMarker { juce::String::fromUTF8 ("TIT_DIRTY_OP") };
const juce::String timeTravelMarker     { juce::String::fromUTF8 ("TIT_TIME_TRAVEL") };
const juce::String pinMarker            { juce::String::fromUTF8 ("TIT_PIN") };
const juce::String mergeHead            { juce::String::fromUTF8 ("MERGE_HEAD") };
const juce::String rebaseMerge          { juce::String::fromUTF8 ("rebase-merge") };
const juce::String rebaseApply          { juce::String::fromUTF8 ("rebase-apply") };
const juce::String gitAttributes        { juce::String::fromUTF8 (".gitattributes") };
const juce::String sshDirectory         { juce::String::fromUTF8 (".ssh") };
const juce::String titcMenu             { juce::String::fromUTF8 ("menu.md") };
const juce::String commitMessage        { juce::String::fromUTF8 ("COMMIT_EDITMSG") };
const juce::String emptyFile            { juce::String::fromUTF8 ("TIT_EMPTY") };
const juce::String rebaseDirectory      { juce::String::fromUTF8 ("TIT_REBASE") };
const juce::String rebaseTodo           { juce::String::fromUTF8 ("todo") };
const juce::String configDirectory      { juce::String::fromUTF8 (".config/tit") };
const juce::String titcUser             { juce::String::fromUTF8 ("user.md") };
const juce::String parameters           { juce::String::fromUTF8 ("parameters.md") };
const juce::String panelLayout          { juce::String::fromUTF8 ("PanelLayout.html") };
const juce::String viewLayout           { juce::String::fromUTF8 ("ViewLayout.html") };
const juce::String themesDirectory      { juce::String::fromUTF8 ("themes") };
const juce::String sshKey               { juce::String::fromUTF8 ("TIT_id_rsa") };
const juce::String sshConfig            { juce::String::fromUTF8 ("config") };
const juce::String gitIgnore            { juce::String::fromUTF8 (".gitignore") };
const juce::String defaultGitIgnore     { juce::String::fromUTF8 ("gitignore") };
const juce::String dsStore              { juce::String::fromUTF8 (".DS_Store") };
const juce::String appleDouble          { juce::String::fromUTF8 (".AppleDouble") };
const juce::String titcLogo             { juce::String::fromUTF8 ("tit_logo.svg") };

/**______________________________END OF NAMESPACE______________________________*/
}// namespace files
