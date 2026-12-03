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

/** @brief TIT vocabulary — the words of the tit command line and of the state tree. */

    const juce::Identifier help                   { juce::String::fromUTF8 ("help") };
    const juce::Identifier tit                    { juce::String::fromUTF8 ("tit") };
    const juce::Identifier numKeyPresses          { juce::String::fromUTF8 ("numKeyPresses") };
    const juce::Identifier git                    { juce::String::fromUTF8 ("git") };
    const juce::Identifier gitEnvironment         { juce::String::fromUTF8 ("gitEnvironment") };
    const juce::Identifier operation              { juce::String::fromUTF8 ("operation") };
    const juce::Identifier workingTree            { juce::String::fromUTF8 ("workingTree") };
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
    const juce::Identifier exitCode               { juce::String::fromUTF8 ("exitCode") };
    const juce::Identifier console                { juce::String::fromUTF8 ("console") };
    const juce::Identifier shortcut               { juce::String::fromUTF8 ("shortcut") };
    const juce::Identifier emoji                  { juce::String::fromUTF8 ("emoji") };
    const juce::Identifier commandLines           { juce::String::fromUTF8 ("commandLines") };
    const juce::Identifier isQuitConfirmActive    { juce::String::fromUTF8 ("isQuitConfirmActive") };
    const juce::Identifier isClearConfirmActive   { juce::String::fromUTF8 ("isClearConfirmActive") };
    const juce::Identifier remoteUrl              { juce::String::fromUTF8 ("remoteUrl") };
    const juce::Identifier pullMergeDiverged      { juce::String::fromUTF8 ("pullMergeDiverged") };
    const juce::Identifier history                { juce::String::fromUTF8 ("history") };
    const juce::Identifier reading                { juce::String::fromUTF8 ("reading") };
    const juce::Identifier selectedIndex          { juce::String::fromUTF8 ("selectedIndex") };
    const juce::Identifier isCacheReady           { juce::String::fromUTF8 ("isCacheReady") };
    const juce::Identifier numRecords             { juce::String::fromUTF8 ("numRecords") };
    const juce::Identifier patch                  { juce::String::fromUTF8 ("patch") };
    const juce::Identifier numCommits             { juce::String::fromUTF8 ("numCommits") };
    const juce::Identifier argumentPrefix         { juce::String::fromUTF8 ("argumentPrefix") };
    const juce::Identifier argumentSuffix         { juce::String::fromUTF8 ("argumentSuffix") };
    const juce::Identifier historyLoading         { juce::String::fromUTF8 ("historyLoading") };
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
    const juce::Identifier historyCount           { juce::String::fromUTF8 ("historyCount") };
    const juce::Identifier isUpdating             { juce::String::fromUTF8 ("isUpdating") };
    const juce::Identifier isRemoteReachable      { juce::String::fromUTF8 ("isRemoteReachable") };
    const juce::Identifier lastActivity           { juce::String::fromUTF8 ("lastActivity") };
    const juce::Identifier setupStep              { juce::String::fromUTF8 ("setupStep") };
    const juce::Identifier clonePath              { juce::String::fromUTF8 ("clonePath") };
    const juce::Identifier remoteHead             { juce::String::fromUTF8 ("remoteHead") };
    const juce::Identifier isLfsBinaryAvailable   { juce::String::fromUTF8 ("isLfsBinaryAvailable") };
    const juce::Identifier configAddRemote        { juce::String::fromUTF8 ("configAddRemote") };
    const juce::Identifier minColumns             { juce::String::fromUTF8 ("minColumns") };
    const juce::Identifier menuWidth              { juce::String::fromUTF8 ("menuWidth") };
    const juce::Identifier bannerPadding          { juce::String::fromUTF8 ("bannerPadding") };
    const juce::Identifier bannerSmallRasterSize  { juce::String::fromUTF8 ("bannerSmallRasterSize") };
    const juce::Identifier bannerLargeRasterSize  { juce::String::fromUTF8 ("bannerLargeRasterSize") };
    const juce::Identifier minRows                { juce::String::fromUTF8 ("minRows") };
    const juce::Identifier publicKey              { juce::String::fromUTF8 ("publicKey") };
    const juce::Identifier listRowHeight          { juce::String::fromUTF8 ("listRowHeight") };
    const juce::Identifier branchListWidthRatio   { juce::String::fromUTF8 ("branchListWidthRatio") };
    const juce::Identifier conflictListWidthRatio { juce::String::fromUTF8 ("conflictListWidthRatio") };
    const juce::Identifier rebaseActionWidth      { juce::String::fromUTF8 ("rebaseActionWidth") };
    const juce::Identifier rebaseShaWidth         { juce::String::fromUTF8 ("rebaseShaWidth") };
    const juce::Identifier setupContentPadding    { juce::String::fromUTF8 ("setupContentPadding") };
    const juce::Identifier timelineShaWidth       { juce::String::fromUTF8 ("timelineShaWidth") };
    const juce::Identifier timelineShaGap         { juce::String::fromUTF8 ("timelineShaGap") };
    const juce::Identifier metadataCardHeight     { juce::String::fromUTF8 ("metadataCardHeight") };
    const juce::Identifier modalSeparatorLength   { juce::String::fromUTF8 ("modalSeparatorLength") };
    const juce::Identifier editorVerticalPadding  { juce::String::fromUTF8 ("editorVerticalPadding") };
    const juce::Identifier bannerRows             { juce::String::fromUTF8 ("bannerRows") };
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
    const juce::Identifier confirmation           { juce::String::fromUTF8 ("confirmation") };
    const juce::Identifier yes                    { juce::String::fromUTF8 ("yes") };
    const juce::Identifier no                     { juce::String::fromUTF8 ("no") };
    const juce::Identifier cancel                 { juce::String::fromUTF8 ("cancel") };
    const juce::Identifier minLeftWidth           { juce::String::fromUTF8 ("minLeftWidth") };
    const juce::Identifier minRightWidth          { juce::String::fromUTF8 ("minRightWidth") };
    const juce::Identifier minSplitDiffWidth      { juce::String::fromUTF8 ("minSplitDiffWidth") };
    const juce::Identifier shortHash              { juce::String::fromUTF8 ("shortHash") };
    const juce::Identifier parents                { juce::String::fromUTF8 ("parents") };
    const juce::Identifier author                 { juce::String::fromUTF8 ("author") };
    const juce::Identifier isoDate                { juce::String::fromUTF8 ("isoDate") };
    const juce::Identifier relativeDate           { juce::String::fromUTF8 ("relativeDate") };
    const juce::Identifier refs                   { juce::String::fromUTF8 ("refs") };
    const juce::Identifier subject                { juce::String::fromUTF8 ("subject") };
    const juce::Identifier hasBody                { juce::String::fromUTF8 ("hasBody") };
    const juce::Identifier filesChanged           { juce::String::fromUTF8 ("filesChanged") };
    const juce::Identifier insertions             { juce::String::fromUTF8 ("insertions") };
    const juce::Identifier deletions              { juce::String::fromUTF8 ("deletions") };
    const juce::Identifier isUnsaved              { juce::String::fromUTF8 ("isUnsaved") };
    const juce::Identifier oldPath                { juce::String::fromUTF8 ("oldPath") };
    const juce::Identifier historyState           { juce::String::fromUTF8 ("historyState") };
    const juce::Identifier isZoomed               { juce::String::fromUTF8 ("isZoomed") };
    const juce::Identifier isCompareMode          { juce::String::fromUTF8 ("isCompareMode") };
    const juce::Identifier compareTarget          { juce::String::fromUTF8 ("compareTarget") };
    const juce::Identifier isAllFilesMode         { juce::String::fromUTF8 ("isAllFilesMode") };
    const juce::Identifier isFullFileMode         { juce::String::fromUTF8 ("isFullFileMode") };
    const juce::Identifier isSplitDiff            { juce::String::fromUTF8 ("isSplitDiff") };
    const juce::Identifier isIgnoreWhitespace     { juce::String::fromUTF8 ("isIgnoreWhitespace") };
    const juce::Identifier fileHistoryPath        { juce::String::fromUTF8 ("fileHistoryPath") };
    const juce::Identifier activeModal            { juce::String::fromUTF8 ("activeModal") };
    const juce::Identifier filterText             { juce::String::fromUTF8 ("filterText") };
    const juce::Identifier isFilterLocked         { juce::String::fromUTF8 ("isFilterLocked") };
    const juce::Identifier toastMessage           { juce::String::fromUTF8 ("toastMessage") };
    const juce::Identifier metadataStub           { juce::String::fromUTF8 ("metadataStub") };
    const juce::Identifier allFiles               { juce::String::fromUTF8 ("allFiles") };
    const juce::Identifier isActive               { juce::String::fromUTF8 ("isActive") };
    const juce::Identifier fileType               { juce::String::fromUTF8 ("fileType") };
    const juce::Identifier sizeInfo               { juce::String::fromUTF8 ("sizeInfo") };
    const juce::Identifier previewCommand         { juce::String::fromUTF8 ("previewCommand") };
    const juce::Identifier viewerWidth            { juce::String::fromUTF8 ("viewerWidth") };
    const juce::Identifier splitPreviewText       { juce::String::fromUTF8 ("splitPreviewText") };
    const juce::Identifier clipboardText          { juce::String::fromUTF8 ("clipboardText") };
    const juce::Identifier modalMaxWidth          { juce::String::fromUTF8 ("modalMaxWidth") };
    const juce::Identifier modalMaxHeight         { juce::String::fromUTF8 ("modalMaxHeight") };
    const juce::Identifier modalMargin            { juce::String::fromUTF8 ("modalMargin") };
    const juce::Identifier treeIndent             { juce::String::fromUTF8 ("treeIndent") };
    const juce::Identifier searchRows             { juce::String::fromUTF8 ("searchRows") };
    const juce::Identifier singleLineInputRows    { juce::String::fromUTF8 ("singleLineInputRows") };
    const juce::Identifier splitStep              { juce::String::fromUTF8 ("splitStep") };
    const juce::Identifier historyMatrix          { juce::String::fromUTF8 ("historyMatrix") };
    const juce::Identifier branchMatrix           { juce::String::fromUTF8 ("branchMatrix") };
    const juce::Identifier conflictMatrix         { juce::String::fromUTF8 ("conflictMatrix") };
    const juce::Identifier navigationCommand      { juce::String::fromUTF8 ("navigationCommand") };
    const juce::Identifier navigationSeq          { juce::String::fromUTF8 ("navigationSeq") };
    const juce::Identifier commitFiles            { juce::String::fromUTF8 ("commitFiles") };
    const juce::Identifier isLoaded               { juce::String::fromUTF8 ("isLoaded") };
    const juce::Identifier chain                  { juce::String::fromUTF8 ("chain") };
    const juce::Identifier quit                   { juce::String::fromUTF8 ("quit") };

/**______________________________END OF NAMESPACE______________________________*/
}// namespace Id
namespace files
{
/*_____________________________________________________________________________*/

/** @brief File names tit reads and writes. */

const juce::String titHelp              { juce::String::fromUTF8 ("HELP.frame") };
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
const juce::String titMenu              { juce::String::fromUTF8 ("menu.md") };
const juce::String commitMessage        { juce::String::fromUTF8 ("COMMIT_EDITMSG") };
const juce::String emptyFile            { juce::String::fromUTF8 ("TIT_EMPTY") };
const juce::String rebaseDirectory      { juce::String::fromUTF8 ("TIT_REBASE") };
const juce::String rebaseTodo           { juce::String::fromUTF8 ("todo") };
const juce::String configDirectory      { juce::String::fromUTF8 (".config/tit") };
const juce::String titSettings          { juce::String::fromUTF8 ("settings.md") };
const juce::String parameters           { juce::String::fromUTF8 ("parameters.md") };
const juce::String panelLayout          { juce::String::fromUTF8 ("PanelLayout.html") };
const juce::String viewLayout           { juce::String::fromUTF8 ("ViewLayout.html") };
const juce::String sshKey               { juce::String::fromUTF8 ("TIT_id_rsa") };
const juce::String sshConfig            { juce::String::fromUTF8 ("config") };
const juce::String gitIgnore            { juce::String::fromUTF8 (".gitignore") };
const juce::String defaultGitIgnore     { juce::String::fromUTF8 ("gitignore") };
const juce::String dsStore              { juce::String::fromUTF8 (".DS_Store") };
const juce::String appleDouble          { juce::String::fromUTF8 (".AppleDouble") };
const juce::String titLogo              { juce::String::fromUTF8 ("tit_logo.svg") };

/**______________________________END OF NAMESPACE______________________________*/
}// namespace files
