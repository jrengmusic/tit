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

    const jam::Identifier help                          { "help" };
    const jam::Identifier tit                           { "tit" };
    const jam::Identifier numKeyPresses                 { "numKeyPresses" };
    const jam::Identifier git                           { "git" };
    const jam::Identifier gitEnvironment                { "gitEnvironment" };
    const jam::Identifier operation                     { "operation" };
    const jam::Identifier workingTree                   { "workingTree" };
    const jam::Identifier timeline                      { "timeline" };
    const jam::Identifier commitsAhead                  { "commitsAhead" };
    const jam::Identifier commitsBehind                 { "commitsBehind" };
    const jam::Identifier remote                        { "remote" };
    const jam::Identifier currentBranch                 { "currentBranch" };
    const jam::Identifier currentHash                   { "currentHash" };
    const jam::Identifier hasUpstream                   { "hasUpstream" };
    const jam::Identifier isDetached                    { "isDetached" };
    const jam::Identifier isTitTimeTravel               { "isTitTimeTravel" };
    const jam::Identifier isUsingLfs                    { "isUsingLfs" };
    const jam::Identifier isLfsReady                    { "isLfsReady" };
    const jam::Identifier isRunning                     { "isRunning" };
    const jam::Identifier exitCode                      { "exitCode" };
    const jam::Identifier console                       { "console" };
    const jam::Identifier shortcut                      { "shortcut" };
    const jam::Identifier emoji                         { "emoji" };
    const jam::Identifier commandLines                  { "commandLines" };
    const jam::Identifier isQuitConfirmActive           { "isQuitConfirmActive" };
    const jam::Identifier isClearConfirmActive          { "isClearConfirmActive" };
    const jam::Identifier remoteUrl                     { "remoteUrl" };
    const jam::Identifier pullMergeDiverged             { "pullMergeDiverged" };
    const jam::Identifier history                       { "history" };
    const jam::Identifier reading                       { "reading" };
    const jam::Identifier selectedIndex                 { "selectedIndex" };
    const jam::Identifier isCacheReady                  { "isCacheReady" };
    const jam::Identifier numRecords                    { "numRecords" };
    const jam::Identifier patch                         { "patch" };
    const jam::Identifier numCommits                    { "numCommits" };
    const jam::Identifier argumentPrefix                { "argumentPrefix" };
    const jam::Identifier argumentSuffix                { "argumentSuffix" };
    const jam::Identifier historyLoading                { "historyLoading" };
    const jam::Identifier titStash                      { "titStash" };
    const jam::Identifier originalBranch                { "originalBranch" };
    const jam::Identifier originalHead                  { "originalHead" };
    const jam::Identifier pinOriginalHead               { "pinOriginalHead" };
    const jam::Identifier headHash                      { "headHash" };
    const jam::Identifier isMerging                     { "isMerging" };
    const jam::Identifier isRebasing                    { "isRebasing" };
    const jam::Identifier mergeName                     { "mergeName" };
    const jam::Identifier commitDate                    { "commitDate" };
    const jam::Identifier conflict                      { "conflict" };
    const jam::Identifier branches                      { "branches" };
    const jam::Identifier isCurrent                     { "isCurrent" };
    const jam::Identifier pushedCount                   { "pushedCount" };
    const jam::Identifier rebase                        { "rebase" };
    const jam::Identifier hasOriginalStash              { "hasOriginalStash" };
    const jam::Identifier base                          { "base" };
    const jam::Identifier ours                          { "ours" };
    const jam::Identifier theirs                        { "theirs" };
    const jam::Identifier timeTravelHistory             { "timeTravelHistory" };
    const jam::Identifier timeTravelFilesHistory        { "timeTravelFilesHistory" };
    const jam::Identifier preferences                   { "preferences" };
    const jam::Identifier autoUpdate                    { "autoUpdate" };
    const jam::Identifier updateInterval                { "updateInterval" };
    const jam::Identifier historyCount                  { "historyCount" };
    const jam::Identifier isUpdating                    { "isUpdating" };
    const jam::Identifier isRemoteReachable             { "isRemoteReachable" };
    const jam::Identifier lastActivity                  { "lastActivity" };
    const jam::Identifier setupStep                     { "setupStep" };
    const jam::Identifier clonePath                     { "clonePath" };
    const jam::Identifier remoteHead                    { "remoteHead" };
    const jam::Identifier isLfsBinaryAvailable          { "isLfsBinaryAvailable" };
    const jam::Identifier configAddRemote               { "configAddRemote" };
    const jam::Identifier minColumns                    { "minColumns" };
    const jam::Identifier menuWidth                     { "menuWidth" };
    const jam::Identifier bannerPadding                 { "bannerPadding" };
    const jam::Identifier bannerSmallRasterSize         { "bannerSmallRasterSize" };
    const jam::Identifier bannerLargeRasterSize         { "bannerLargeRasterSize" };
    const jam::Identifier minRows                       { "minRows" };
    const jam::Identifier publicKey                     { "publicKey" };
    const jam::Identifier branchListWidthRatio          { "branchListWidthRatio" };
    const jam::Identifier conflictListWidthRatio        { "conflictListWidthRatio" };
    const jam::Identifier rebaseActionWidth             { "rebaseActionWidth" };
    const jam::Identifier rebaseShaWidth                { "rebaseShaWidth" };
    const jam::Identifier setupContentPadding           { "setupContentPadding" };
    const jam::Identifier timelineShaWidth              { "timelineShaWidth" };
    const jam::Identifier timelineShaGap                { "timelineShaGap" };
    const jam::Identifier metadataCardHeight            { "metadataCardHeight" };
    const jam::Identifier modalSeparatorLength          { "modalSeparatorLength" };
    const jam::Identifier editorVerticalPadding         { "editorVerticalPadding" };
    const jam::Identifier bannerRows                    { "bannerRows" };
    const jam::Identifier descriptionIndent             { "descriptionIndent" };
    const jam::Identifier spinner                       { "spinner" };
    const jam::Identifier header                        { "header" };
    const jam::Identifier separator                     { "separator" };
    const jam::Identifier workingTreeDescription        { "workingTreeDescription" };
    const jam::Identifier timelineDescription           { "timelineDescription" };
    const jam::Identifier footer                        { "footer" };
    const jam::Identifier isEnabled                     { "isEnabled" };
    const jam::Identifier banner                        { "banner" };
    const jam::Identifier confirmation                  { "confirmation" };
    const jam::Identifier yes                           { "yes" };
    const jam::Identifier no                            { "no" };
    const jam::Identifier cancel                        { "cancel" };
    const jam::Identifier minLeftWidth                  { "minLeftWidth" };
    const jam::Identifier minRightWidth                 { "minRightWidth" };
    const jam::Identifier minSplitDiffWidth             { "minSplitDiffWidth" };
    const jam::Identifier shortHash                     { "shortHash" };
    const jam::Identifier parents                       { "parents" };
    const jam::Identifier author                        { "author" };
    const jam::Identifier isoDate                       { "isoDate" };
    const jam::Identifier relativeDate                  { "relativeDate" };
    const jam::Identifier refs                          { "refs" };
    const jam::Identifier subject                       { "subject" };
    const jam::Identifier hasBody                       { "hasBody" };
    const jam::Identifier filesChanged                  { "filesChanged" };
    const jam::Identifier insertions                    { "insertions" };
    const jam::Identifier deletions                     { "deletions" };
    const jam::Identifier isUnsaved                     { "isUnsaved" };
    const jam::Identifier oldPath                       { "oldPath" };
    const jam::Identifier historyState                  { "historyState" };
    const jam::Identifier isZoomed                      { "isZoomed" };
    const jam::Identifier isCompareMode                 { "isCompareMode" };
    const jam::Identifier compareTarget                 { "compareTarget" };
    const jam::Identifier isAllFilesMode                { "isAllFilesMode" };
    const jam::Identifier isFullFileMode                { "isFullFileMode" };
    const jam::Identifier isSplitDiff                   { "isSplitDiff" };
    const jam::Identifier isIgnoreWhitespace            { "isIgnoreWhitespace" };
    const jam::Identifier fileHistoryPath               { "fileHistoryPath" };
    const jam::Identifier activeModal                   { "activeModal" };
    const jam::Identifier filterText                    { "filterText" };
    const jam::Identifier isFilterLocked                { "isFilterLocked" };
    const jam::Identifier toastMessage                  { "toastMessage" };
    const jam::Identifier metadataStub                  { "metadataStub" };
    const jam::Identifier allFiles                      { "allFiles" };
    const jam::Identifier isActive                      { "isActive" };
    const jam::Identifier fileType                      { "fileType" };
    const jam::Identifier sizeInfo                      { "sizeInfo" };
    const jam::Identifier previewCommand                { "previewCommand" };
    const jam::Identifier viewerWidth                   { "viewerWidth" };
    const jam::Identifier splitPreviewText              { "splitPreviewText" };
    const jam::Identifier clipboardText                 { "clipboardText" };
    const jam::Identifier modalMaxWidth                 { "modalMaxWidth" };
    const jam::Identifier modalMaxHeight                { "modalMaxHeight" };
    const jam::Identifier modalMargin                   { "modalMargin" };
    const jam::Identifier modalPaddingHorizontal        { "modalPaddingHorizontal" };
    const jam::Identifier modalPaddingVertical          { "modalPaddingVertical" };
    const jam::Identifier listRowPaddingRight           { "listRowPaddingRight" };
    const jam::Identifier listRowMarginRight            { "listRowMarginRight" };
    const jam::Identifier commitRowMarginRight          { "commitRowMarginRight" };
    const jam::Identifier metadataCardPaddingHorizontal { "metadataCardPaddingHorizontal" };
    const jam::Identifier metadataCardPaddingVertical   { "metadataCardPaddingVertical" };
    const jam::Identifier inputGapRows                  { "inputGapRows" };
    const jam::Identifier setupContentPaddingVertical   { "setupContentPaddingVertical" };
    const jam::Identifier treeIndent                    { "treeIndent" };
    const jam::Identifier searchRows                    { "searchRows" };
    const jam::Identifier singleLineInputRows           { "singleLineInputRows" };
    const jam::Identifier splitStep                     { "splitStep" };
    const jam::Identifier historyMatrix                 { "historyMatrix" };
    const jam::Identifier branchMatrix                  { "branchMatrix" };
    const jam::Identifier conflictMatrix                { "conflictMatrix" };
    const jam::Identifier navigationCommand             { "navigationCommand" };
    const jam::Identifier navigationSeq                 { "navigationSeq" };
    const jam::Identifier commitFiles                   { "commitFiles" };
    const jam::Identifier isLoaded                      { "isLoaded" };
    const jam::Identifier chain                         { "chain" };
    const jam::Identifier quit                          { "quit" };

/**______________________________END OF NAMESPACE______________________________*/
}// namespace Id
namespace files
{
/*_____________________________________________________________________________*/

/** @brief File names tit reads and writes. */

const jam::Identifier titHelp              { "HELP.frame" };
const jam::Identifier screenErase          { "erase.frame" };
const jam::Identifier gitDirectory         { ".git" };
const jam::Identifier indexLock            { "index.lock" };
const jam::Identifier dirtyOperationMarker { "TIT_DIRTY_OP" };
const jam::Identifier timeTravelMarker     { "TIT_TIME_TRAVEL" };
const jam::Identifier pinMarker            { "TIT_PIN" };
const jam::Identifier mergeHead            { "MERGE_HEAD" };
const jam::Identifier rebaseMerge          { "rebase-merge" };
const jam::Identifier rebaseApply          { "rebase-apply" };
const jam::Identifier gitAttributes        { ".gitattributes" };
const jam::Identifier sshDirectory         { ".ssh" };
const jam::Identifier titMenu              { "menu.md" };
const jam::Identifier commitMessage        { "COMMIT_EDITMSG" };
const jam::Identifier emptyFile            { "TIT_EMPTY" };
const jam::Identifier rebaseDirectory      { "TIT_REBASE" };
const jam::Identifier rebaseTodo           { "todo" };
const jam::Identifier configDirectory      { ".config/tit" };
const jam::Identifier titSettings          { "settings.md" };
const jam::Identifier parameters           { "parameters.md" };
const jam::Identifier panelLayout          { "PanelLayout.html" };
const jam::Identifier viewLayout           { "ViewLayout.html" };
const jam::Identifier sshKey               { "TIT_id_rsa" };
const jam::Identifier sshConfig            { "config" };
const jam::Identifier gitIgnore            { ".gitignore" };
const jam::Identifier defaultGitIgnore     { "gitignore" };
const jam::Identifier dsStore              { ".DS_Store" };
const jam::Identifier appleDouble          { ".AppleDouble" };
const jam::Identifier titLogo              { "tit_logo.svg" };

/**______________________________END OF NAMESPACE______________________________*/
}// namespace files
