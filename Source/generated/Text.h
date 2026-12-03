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

/**
 * @file Text.h
 * @brief tit message strings — one constant per failure.
 */

#pragma once

namespace text
{
/*_____________________________________________________________________________*/

/** @brief tit message texts, emitted verbatim when a run fails. */
struct Diagnostics
{
    static constexpr const char* const failFlagUnknown { "unknown flag" };///< An argument that is not --help or --version.
};

/**______________________________END OF NAMESPACE______________________________*/
}// namespace text
namespace text
{
/*_____________________________________________________________________________*/

/** @brief Texts of the header. */
struct Header
{
    static constexpr const char* const directoryMark         { "\xf0\x9f\x93\x81"                                                                                                         };
    static constexpr const char* const noRemote              { "\xf0\x9f\x94\x8c NO REMOTE"                                                                                               };
    static constexpr const char* const remoteMark            { "\xf0\x9f\x94\x97"                                                                                                         };
    static constexpr const char* const branchMark            { "\xf0\x9f\x8c\xbf"                                                                                                         };
    static constexpr const char* const notAvailable          { "N/A"                                                                                                                      };
    static constexpr const char* const separator             { "\xe2\x94\x80"                                                                                                             };
    static constexpr const char* const lfs                   { "LFS"                                                                                                                      };
    static constexpr const char* const lfsNotReady           { "LFS \xe2\x9a\xa0\xef\xb8\x8f"                                                                                             };
    static constexpr const char* const clean                 { "\xe2\x9c\x85 Clean"                                                                                                       };
    static constexpr const char* const cleanDescription      { "No local changes"                                                                                                         };
    static constexpr const char* const dirty                 { "\xf0\x9f\x93\x9d Dirty"                                                                                                   };
    static constexpr const char* const dirtyDescription      { "Local changes present"                                                                                                    };
    static constexpr const char* const modifiedMark          { "\xe2\x97\x8f"                                                                                                             };
    static constexpr const char* const timelineNone          { "\xf0\x9f\x94\x8c N/A"                                                                                                     };
    static constexpr const char* const inSync                { "\xf0\x9f\x94\x97 In sync"                                                                                                 };
    static constexpr const char* const inSyncDescription     { "In sync with remote"                                                                                                      };
    static constexpr const char* const ahead                 { "\xf0\x9f\x8c\x8d Local ahead"                                                                                             };
    static constexpr const char* const aheadDescription      { "commit(s) ahead"                                                                                                          };
    static constexpr const char* const behind                { "\xf0\x9f\xaa\x90 Local behind"                                                                                            };
    static constexpr const char* const behindDescription     { "commit(s) behind"                                                                                                         };
    static constexpr const char* const diverged              { "\xf0\x9f\x92\xa5 Diverged"                                                                                                };
    static constexpr const char* const noRemoteDescription   { "No remote configured."                                                                                                    };
    static constexpr const char* const remoteNoCommits       { "Remote configured. No commits yet."                                                                                       };
    static constexpr const char* const aheadMark             { "\xe2\xac\x86"                                                                                                             };
    static constexpr const char* const behindMark            { "\xe2\xac\x87"                                                                                                             };
    static constexpr const char* const divergedAheadMark     { "\xe2\x86\x91"                                                                                                             };
    static constexpr const char* const divergedBehindMark    { "\xe2\x86\x93"                                                                                                             };
    static constexpr const char* const ready                 { "\xf0\x9f\x9f\xa2 READY"                                                                                                   };
    static constexpr const char* const notRepo               { "\xf0\x9f\x94\xb4 NOT REPO"                                                                                                };
    static constexpr const char* const conflicted            { "\xe2\x9a\xa1 CONFLICTED"                                                                                                  };
    static constexpr const char* const merging               { "\xf0\x9f\x94\x80 MERGING"                                                                                                 };
    static constexpr const char* const rebasing              { "\xf0\x9f\x94\x84 REBASING"                                                                                                };
    static constexpr const char* const dirtyOperation        { "\xe2\x9a\xa1 DIRTY OP"                                                                                                    };
    static constexpr const char* const timeTravel            { "\xf0\x9f\x8c\x80 TIME TRAVEL"                                                                                             };
    static constexpr const char* const detached              { "DETACHED"                                                                                                                 };
    static constexpr const char* const detachedAt            { "DETACHED @"                                                                                                               };
    static constexpr const char* const pinnedAt              { "PINNED @"                                                                                                                 };
    static constexpr const char* const viewingCommit         { "Viewing commit from"                                                                                                      };
    static constexpr const char* const commitDateFormat      { "%b %d, %Y"                                                                                                                };
    static constexpr const char* const notOnBranch           { "Not on a branch. Select 'Return to branch' to continue."                                                                  };
    static constexpr const char* const spinnerFrames         { "\xe2\xa0\x8b\xe2\xa0\x99\xe2\xa0\xb9\xe2\xa0\xb8\xe2\xa0\xbc\xe2\xa0\xb4\xe2\xa0\xa6\xe2\xa0\xa7\xe2\xa0\x87\xe2\xa0\x8f" };
    static constexpr const char* const syncing               { "Syncing..."                                                                                                               };
    static constexpr const char* const checkingLocalState    { "Checking local state..."                                                                                                  };
    static constexpr const char* const fetchingRemoteUpdates { "Fetching remote updates..."                                                                                               };
};
/** @brief Texts of the footer and of the console. */
struct Footer
{
    static constexpr const char* const quitConfirm           { "Press Ctrl+C again to quit (2s timeout)"                                                                                                                                                       };
    static constexpr const char* const clearConfirm          { "Press ESC again to clear input (2s timeout)"                                                                                                                                                   };
    static constexpr const char* const operationInProgress   { "Operation in progress. Please wait for completion."                                                                                                                                            };
    static constexpr const char* const commitMessageEmpty    { "Commit message cannot be empty"                                                                                                                                                                };
    static constexpr const char* const aborted               { "Operation aborted by user"                                                                                                                                                                     };
    static constexpr const char* const tooSmall              { "Terminal too small. Resize to >= 70 \xc3\x97 20."                                                                                                                                              };
    static constexpr const char* const consoleRunning        { "\xe2\x86\x91\xe2\x86\x93 scroll  \xe2\x94\x82  Esc abort"                                                                                                                                      };
    static constexpr const char* const consoleComplete       { "\xe2\x86\x91\xe2\x86\x93 scroll  \xe2\x94\x82  Esc back"                                                                                                                                       };
    static constexpr const char* const consolePromptPrefix   { "$ "                                                                                                                                                                                            };
    static constexpr const char* const consoleSuccessPrefix  { "\xe2\x9c\x93"                                                                                                                                                                                  };
    static constexpr const char* const consoleFailurePrefix  { "\xe2\x9c\x97"                                                                                                                                                                                  };
    static constexpr const char* const consoleDiffHunkPrefix { "@@"                                                                                                                                                                                            };
    static constexpr const char* const consoleDiffAddPrefix  { "+"                                                                                                                                                                                             };
    static constexpr const char* const consoleDiffDelPrefix  { "-"                                                                                                                                                                                             };
    static constexpr const char* const consoleDone           { "\xe2\x9c\x93 Done \xe2\x80\x94 Esc to return to main menu"                                                                                                                                     };
    static constexpr const char* const consoleFailed         { "\xe2\x9c\x97 Failed (exit %s) \xe2\x80\x94 Esc to return to main menu"                                                                                                                         };
    static constexpr const char* const consoleAborted        { "\xe2\x9c\x97 Aborted \xe2\x80\x94 Esc to return to main menu"                                                                                                                                  };
    static constexpr const char* const confirmation          { "\xe2\x86\x90\xe2\x86\x92 select  \xe2\x94\x82  Enter confirm  \xe2\x94\x82  Esc cancel"                                                                                                        };
    static constexpr const char* const input                 { "Enter submit  \xe2\x94\x82  Esc back"                                                                                                                                                          };
    static constexpr const char* const inputDual             { "Tab switch  \xe2\x94\x82  Enter submit  \xe2\x94\x82  Esc back"                                                                                                                                };
    static constexpr const char* const invalidUrl            { "Invalid URL (https://, git@host:repo, /path)  \xe2\x94\x82  Esc back"                                                                                                                          };
    static constexpr const char* const history               { "\xe2\x86\x91\xe2\x86\x93 navigate  \xe2\x94\x82  Enter time travel  \xe2\x94\x82  y copy hash  \xe2\x94\x82  Tab details  \xe2\x94\x82  Esc back"                                              };
    static constexpr const char* const readingText           { "\xe2\x86\x91\xe2\x86\x93 scroll  \xe2\x94\x82  v visual  \xe2\x94\x82  Tab commits  \xe2\x94\x82  Esc back"                                                                                    };
    static constexpr const char* const search                { "Search history:"                                                                                                                                                                               };
    static constexpr const char* const functionHistory       { "Function history:"                                                                                                                                                                             };
    static constexpr const char* const marked                { "Marked: %s \xe2\x86\x92 %s"                                                                                                                                                                    };
    static constexpr const char* const conflictFiles         { "\xe2\x86\x91\xe2\x86\x93 navigate  \xe2\x94\x82  Tab versions  \xe2\x94\x82  Enter resolve  \xe2\x94\x82  Esc abort"                                                                           };
    static constexpr const char* const conflictVersion       { "\xe2\x86\x91\xe2\x86\x93 scroll  \xe2\x94\x82  Space choose  \xe2\x94\x82  Tab next  \xe2\x94\x82  Enter resolve  \xe2\x94\x82  Esc abort"                                                     };
    static constexpr const char* const conflictMarkAll       { "Mark all files with SPACE before continuing"                                                                                                                                                   };
    static constexpr const char* const branchPickerCurrent   { "\xe2\x86\x91\xe2\x86\x93 navigate  \xe2\x94\x82  a add  \xe2\x94\x82  Tab details  \xe2\x94\x82  Esc cancel"                                                                                   };
    static constexpr const char* const branchPickerOther     { "\xe2\x86\x91\xe2\x86\x93 navigate  \xe2\x94\x82  a add  \xe2\x94\x82  m merge from  \xe2\x94\x82  r rebase onto  \xe2\x94\x82  x delete  \xe2\x94\x82  Enter switch  \xe2\x94\x82  Esc cancel" };
    static constexpr const char* const rebaseList            { "s squash  \xe2\x94\x82  f fixup  \xe2\x94\x82  r reword  \xe2\x94\x82  d drop  \xe2\x94\x82  J K move  \xe2\x94\x82  Enter apply  \xe2\x94\x82  Esc cancel"                                    };
    static constexpr const char* const pushedCommits         { "Pushed commits cannot be rebased"                                                                                                                                                              };
    static constexpr const char* const noUnpushedCommits     { "No unpushed commits to rewrite"                                                                                                                                                                };
    static constexpr const char* const commitFirst           { "Commit or discard changes first"                                                                                                                                                               };
    static constexpr const char* const branchNameEmpty       { "Branch name cannot be empty"                                                                                                                                                                   };
    static constexpr const char* const remoteUnreachable     { "Remote unreachable \xe2\x80\x94 showing cached state"                                                                                                                                          };
    static constexpr const char* const lfsInstalled          { "LFS filters installed automatically"                                                                                                                                                           };
    static constexpr const char* const lfsMissing            { "This project uses LFS. Install git-lfs for full functionality."                                                                                                                                };
    static constexpr const char* const preferences           { "\xe2\x86\x91\xe2\x86\x93 navigate  \xe2\x94\x82  Space toggle  \xe2\x94\x82  =/- \xc2\xb1 1min  \xe2\x94\x82  +/_ \xc2\xb1 10min  \xe2\x94\x82  Esc back"                                      };
    static constexpr const char* const initializingRepo      { "Initializing repository..."                                                                                                                                                                    };
    static constexpr const char* const queryingDefaultBranch { "Querying remote default branch..."                                                                                                                                                             };
    static constexpr const char* const fetchingRemote        { "Fetching from remote..."                                                                                                                                                                       };
    static constexpr const char* const settingUpstream       { "Setting upstream tracking..."                                                                                                                                                                  };
    static constexpr const char* const remoteAdded           { "Remote added"                                                                                                                                                                                  };
    static constexpr const char* const remoteUrlUpdated      { "Remote URL updated successfully"                                                                                                                                                               };
    static constexpr const char* const remoteRemoved         { "Remote removed successfully"                                                                                                                                                                   };
    static constexpr const char* const repositoryInitialized { "Repository initialized with branch '%s'"                                                                                                                                                       };
    static constexpr const char* const cancel                { "Cancel"                                                                                                                                                                                        };
    static constexpr const char* const ok                    { "OK"                                                                                                                                                                                            };
    static constexpr const char* const invalidInput          { "Invalid Input"                                                                                                                                                                                 };
    static constexpr const char* const commitMessage         { "Commit message:"                                                                                                                                                                               };
    static constexpr const char* const rewordCommit          { "Reword commit:"                                                                                                                                                                                };
};
/** @brief Texts of the history browser. */
struct Reading
{
    static constexpr const char* const dateFormat         { "%d-%b %H:%M"                                                                                                                                                                         };
    static constexpr const char* const addedMark          { "+"                                                                                                                                                                                   };
    static constexpr const char* const deletedMark        { "-"                                                                                                                                                                                   };
    static constexpr const char* const copySuccess        { "\xe2\x9c\x93 Copied to clipboard"                                                                                                                                                    };
    static constexpr const char* const noCommitMatches    { "No commit matches"                                                                                                                                                                   };
    static constexpr const char* const hashPlaceholder    { "%s"                                                                                                                                                                                  };
    static constexpr const char* const historyProgress    { "History %s/%s"                                                                                                                                                                       };
    static constexpr const char* const unsavedChanges     { "Unsaved Changes"                                                                                                                                                                     };
    static constexpr const char* const unsavedBadge       { "UNSAVED"                                                                                                                                                                             };
    static constexpr const char* const currentBadge       { "Current"                                                                                                                                                                             };
    static constexpr const char* const noCommitsYet       { "No commits yet"                                                                                                                                                                      };
    static constexpr const char* const timelineTitle      { "[1] TIMELINE"                                                                                                                                                                        };
    static constexpr const char* const filesTitle         { "[2] FILES"                                                                                                                                                                           };
    static constexpr const char* const filesInspectTitle  { "[1] FILES"                                                                                                                                                                           };
    static constexpr const char* const viewerTitle        { "[2] VIEWER"                                                                                                                                                                          };
    static constexpr const char* const allFilesToggle     { "[t] All Files"                                                                                                                                                                       };
    static constexpr const char* const changedFilesToggle { "[t] Changed Files"                                                                                                                                                                   };
    static constexpr const char* const fullMessageHint    { "[K: Full Message...]"                                                                                                                                                                };
    static constexpr const char* const splitDiffBadge     { "[Split Diff \xe2\x94\x82 v: Full File]"                                                                                                                                              };
    static constexpr const char* const inlineDiffBadge    { "[Inline Diff \xe2\x94\x82 v: Full File]"                                                                                                                                             };
    static constexpr const char* const fullFileBadge      { "[Full File \xe2\x94\x82 v: Diff]"                                                                                                                                                    };
    static constexpr const char* const compareBadge       { "[Compare: %s vs %s]"                                                                                                                                                                 };
    static constexpr const char* const fileHistoryBanner  { "File History: %s"                                                                                                                                                                    };
    static constexpr const char* const binaryFileBadge    { "[BINARY FILE]"                                                                                                                                                                       };
    static constexpr const char* const largeFileBadge     { "[LARGE FILE]"                                                                                                                                                                        };
    static constexpr const char* const copiedToast        { "Copied %s"                                                                                                                                                                           };
    static constexpr const char* const commitDetailsTitle { "COMMIT DETAILS [K / Esc to close]"                                                                                                                                                   };
    static constexpr const char* const helpModalTitle     { "HISTORY EXPLORER HELP [\? / Esc to close]"                                                                                                                                           };
    static constexpr const char* const renamedArrow       { "->"                                                                                                                                                                                  };
    static constexpr const char* const stateHistoryFooter { "j/k Move \xe2\x94\x82 l/Enter Inspect \xe2\x94\x82 y Copy SHA \xe2\x94\x82 Y Full SHA \xe2\x94\x82 / Filter \xe2\x94\x82 K Message \xe2\x94\x82 H File History \xe2\x94\x82 \? Help" };
    static constexpr const char* const stateInspectFooter { "h/Esc Back \xe2\x94\x82 j/k Scroll \xe2\x94\x82 y Copy Path \xe2\x94\x82 Y Copy sha:path \xe2\x94\x82 v Full File \xe2\x94\x82 s Split \xe2\x94\x82 / Search \xe2\x94\x82 \? Help"   };
};
/** @brief Texts of the conflict resolver. */
struct Conflict
{
    static constexpr const char* const base     { "BASE"                                                                                                                      };
    static constexpr const char* const current  { "%s (current)"                                                                                                              };
    static constexpr const char* const incoming { "%s (incoming)"                                                                                                             };
    static constexpr const char* const ours     { "OURS (rebased)"                                                                                                            };
    static constexpr const char* const theirs   { "THEIRS (incoming)"                                                                                                         };
    static constexpr const char* const merged   { "%s (merged)"                                                                                                               };
    static constexpr const char* const stashed  { "stashed changes"                                                                                                           };
    static constexpr const char* const unmarked { "[ ]"                                                                                                                       };
    static constexpr const char* const deleted  { "[FILE DELETED IN THIS VERSION]\n\nThis file was deleted in %s.\nThe conflict occurred because the other side modified it." };
};
/** @brief Texts of the branch picker. */
struct Branch
{
    static constexpr const char* const currentMark            { "\xe2\x97\x8f"                 };
    static constexpr const char* const synced                 { "synced"                       };
    static constexpr const char* const local                  { "local"                        };
    static constexpr const char* const heading                { "BRANCH"                       };
    static constexpr const char* const name                   { "Name: %s"                     };
    static constexpr const char* const statusCurrent          { "Status: \xe2\x97\x8f Current" };
    static constexpr const char* const statusOther            { "Status: Not current"          };
    static constexpr const char* const upstream               { "Upstream: %s (%s)"            };
    static constexpr const char* const upstreamNone           { "Upstream: none (local only)"  };
    static constexpr const char* const tipHeading             { "TIP COMMIT"                   };
    static constexpr const char* const hash                   { "Hash: %s"                     };
    static constexpr const char* const author                 { "Author: %s"                   };
    static constexpr const char* const date                   { "Date: %s"                     };
    static constexpr const char* const newBranchName          { "New branch name:"             };
    static constexpr const char* const returnToBranch         { "Return to %s"                 };
    static constexpr const char* const returnToBranchFallback { "Return to branch"             };
};
/** @brief The words of the list of an interactive rebase. */
struct Rebase
{
    static constexpr const char* const pick   { "pick"   };
    static constexpr const char* const squash { "squash" };
    static constexpr const char* const fixup  { "fixup"  };
    static constexpr const char* const reword { "reword" };
    static constexpr const char* const drop   { "drop"   };
};
/** @brief Texts of the setup wizard. */
struct Setup
{
    static constexpr const char* const welcomeTitle   { "Welcome to TIT"                                                                                                                                                                                                              };
    static constexpr const char* const welcomeBody    { "We'll set up SSH authentication for git.\nThis only needs to be done once per machine."                                                                                                                                      };
    static constexpr const char* const continueButton { "Continue"                                                                                                                                                                                                                    };
    static constexpr const char* const gitFound       { "\xe2\x9c\x93 Git found"                                                                                                                                                                                                      };
    static constexpr const char* const gitMissing     { "\xe2\x9c\x97 Git not found"                                                                                                                                                                                                  };
    static constexpr const char* const sshFound       { "\xe2\x9c\x93 SSH found"                                                                                                                                                                                                      };
    static constexpr const char* const sshMissing     { "\xe2\x9c\x97 SSH not found"                                                                                                                                                                                                  };
    static constexpr const char* const installTools   { "Install missing tools:\n  macOS:   brew install git openssh\n  Linux:   sudo apt install git openssh-client\n  Windows: git-scm.com/download"                                                                                };
    static constexpr const char* const recheck        { "Re-check"                                                                                                                                                                                                                    };
    static constexpr const char* const emailPrompt    { "Email (for SSH key comment):"                                                                                                                                                                                                };
    static constexpr const char* const emailInvalid   { "Email must hold @ and ."                                                                                                                                                                                                     };
    static constexpr const char* const emailMark      { "@"                                                                                                                                                                                                                           };
    static constexpr const char* const domainMark     { "."                                                                                                                                                                                                                           };
    static constexpr const char* const generateTitle  { "Generating SSH Key"                                                                                                                                                                                                          };
    static constexpr const char* const keyTitle       { "SSH Key Generated"                                                                                                                                                                                                           };
    static constexpr const char* const keyCopied      { "Your public key has been copied to clipboard"                                                                                                                                                                                };
    static constexpr const char* const providers      { "Add this key to your git provider:\n  \xe2\x80\xa2 GitHub:    github.com/settings/ssh/new\n  \xe2\x80\xa2 GitLab:    gitlab.com/-/user_settings/ssh_keys\n  \xe2\x80\xa2 Bitbucket: bitbucket.org/account/settings/ssh-keys" };
    static constexpr const char* const sshConfigBlock { "Host *\n  AddKeysToAgent yes\n  IdentityFile ~/.ssh/TIT_id_rsa\n  IdentitiesOnly yes"                                                                                                                                        };
    static constexpr const char* const addKeysToAgent { "AddKeysToAgent yes"                                                                                                                                                                                                          };
    static constexpr const char* const identityFile   { "IdentityFile ~/.ssh/TIT_id_rsa"                                                                                                                                                                                              };
    static constexpr const char* const configWritten  { "\xe2\x9c\x93 Configured ~/.ssh/config"                                                                                                                                                                                       };
    static constexpr const char* const configFailed   { "\xe2\x9a\xa0 Could not write config (configure manually)"                                                                                                                                                                    };
    static constexpr const char* const errorTitle     { "\xe2\x9c\x97 Setup Error"                                                                                                                                                                                                    };
    static constexpr const char* const errorHint      { "Press ESC to go back and try again."                                                                                                                                                                                         };
    static constexpr const char* const goBack         { "Go Back"                                                                                                                                                                                                                     };
    static constexpr const char* const completeTitle  { "\xe2\x9c\x93 Setup Complete!"                                                                                                                                                                                                };
    static constexpr const char* const completeBody   { "TIT is ready. You can now init or clone repositories."                                                                                                                                                                       };
};
/** @brief Texts of init, clone, and the remote. */
struct Repository
{
    static constexpr const char* const initialBranchName  { "Initial branch name:"                                  };
    static constexpr const char* const defaultBranch      { "main"                                                  };
    static constexpr const char* const branchNameInvalid  { "Invalid branch name."                                  };
    static constexpr const char* const repositoryName     { "Repository name:"                                      };
    static constexpr const char* const directoryNameEmpty { "Directory name cannot be empty"                        };
    static constexpr const char* const repositoryUrl      { "Repository URL:"                                       };
    static constexpr const char* const urlEmpty           { "Repository URL cannot be empty"                        };
    static constexpr const char* const urlInvalid         { "Invalid URL format. Try: git@github.com:user/repo.git" };
    static constexpr const char* const remoteUrl          { "Remote URL:"                                           };
    static constexpr const char* const remoteUrlOptional  { "Remote URL (optional):"                                };
    static constexpr const char* const newRemoteUrl       { "New remote URL:"                                       };
    static constexpr const char* const remoteUrlEmpty     { "Remote URL cannot be empty"                            };
    static constexpr const char* const schemeSeparator    { "://"                                                   };
    static constexpr const char* const httpPrefix         { "http://"                                               };
    static constexpr const char* const httpsPrefix        { "https://"                                              };
    static constexpr const char* const sshSchemePrefix    { "ssh://"                                                };
    static constexpr const char* const gitSchemePrefix    { "git://"                                                };
    static constexpr const char* const fileSchemePrefix   { "file://"                                               };
    static constexpr const char* const pathPrefix         { "/"                                                     };
    static constexpr const char* const homePathPrefix     { "~/"                                                    };
    static constexpr const char* const relativePathPrefix { "./"                                                    };
    static constexpr const char* const parentPathPrefix   { "../"                                                   };
    static constexpr const char* const repositorySuffix   { ".git"                                                  };
    static constexpr const char* const pathSeparator      { "/"                                                     };
    static constexpr const char* const userSeparator      { "@"                                                     };
};
/** @brief Texts of the Preferences menu. */
struct Preferences
{
    static constexpr const char* const on      { "ON"     };
    static constexpr const char* const off     { "OFF"    };
    static constexpr const char* const minutes { "%s min" };
};
/** @brief The words of the git, git-lfs, and ssh command lines and outputs that tit reads. */
struct Git
{
    static constexpr const char* const gitVersion             { "git --version"                                                                                                                                                                                                     };///< Exits with 0 when git runs.
    static constexpr const char* const sshVersion             { "ssh -V"                                                                                                                                                                                                            };///< Exits with 0 when ssh runs.
    static constexpr const char* const lfsVersion             { "git-lfs version"                                                                                                                                                                                                   };///< Exits with 0 when git-lfs runs.
    static constexpr const char* const lfsFilterProcess       { "git config --get filter.lfs.process"                                                                                                                                                                               };///< Prints the LFS filter command when the LFS filters are registered.
    static constexpr const char* const head                   { "git rev-parse HEAD"                                                                                                                                                                                                };///< Prints the full hash of HEAD. Fails when the repository has no commit.
    static constexpr const char* const headShort              { "git rev-parse --short HEAD"                                                                                                                                                                                        };///< Prints the short hash of HEAD.
    static constexpr const char* const status                 { "git status --porcelain=v2 --branch"                                                                                                                                                                                };///< Prints branch headers and one record for each changed, untracked, or unmerged file.
    static constexpr const char* const branch                 { "git symbolic-ref --short HEAD"                                                                                                                                                                                     };///< Prints the branch of HEAD. Fails when HEAD is detached.
    static constexpr const char* const remote                 { "git remote"                                                                                                                                                                                                        };///< Prints one line for each remote.
    static constexpr const char* const upstream               { "git rev-parse @{u}"                                                                                                                                                                                                };///< Fails when the branch has no upstream.
    static constexpr const char* const revParse               { "git rev-parse"                                                                                                                                                                                                     };///< Fails when the next argument names no object.
    static constexpr const char* const countLeftRight         { "git rev-list --left-right --count"                                                                                                                                                                                 };///< Prints the counts of the commits only on the left and only on the right of the range.
    static constexpr const char* const countHead              { "git rev-list --count HEAD"                                                                                                                                                                                         };///< Prints the count of the commits of HEAD.
    static constexpr const char* const configGet              { "git config --get"                                                                                                                                                                                                  };///< Fails when the next key has no value.
    static constexpr const char* const upstreamRange          { "HEAD...@{u}"                                                                                                                                                                                                       };///< The range of HEAD and its upstream.
    static constexpr const char* const headRange              { "HEAD..."                                                                                                                                                                                                           };///< The start of the range of HEAD and a remote branch.
    static constexpr const char* const remoteBranchPrefix     { "refs/remotes/origin/"                                                                                                                                                                                              };///< The start of the remote branch of a local branch.
    static constexpr const char* const branchConfigPrefix     { "branch."                                                                                                                                                                                                           };///< The start of the config key of a branch.
    static constexpr const char* const remoteConfigSuffix     { ".remote"                                                                                                                                                                                                           };///< The end of the config key of the remote of a branch.
    static constexpr const char* const changedRecordTypes     { "12\?"                                                                                                                                                                                                              };///< The first characters of the status records of a changed or untracked file.
    static constexpr const char* const unmergedRecordTypes    { "u"                                                                                                                                                                                                                 };///< The first character of the status record of an unmerged file.
    static constexpr const char* const lfsFilter              { "filter=lfs"                                                                                                                                                                                                        };///< The attribute of a file that LFS stores.
    static constexpr const char* const detachedBranch         { "DETACHED"                                                                                                                                                                                                          };///< The branch text when HEAD is detached and no time travel marker names a branch.
    static constexpr const char* const sshKeyTypes            { "_rsa _ed25519 _ecdsa _dsa"                                                                                                                                                                                         };///< The name parts of an SSH private key, separated by spaces.
    static constexpr const char* const publicKeyExtension     { ".pub"                                                                                                                                                                                                              };///< The extension of an SSH public key.
    static constexpr const char* const testSetupVariable      { "TIT_TEST_SETUP"                                                                                                                                                                                                    };///< The environment variable that forces needsSetup for a test of the setup wizard.
    static constexpr const char* const testSetupValue         { "1"                                                                                                                                                                                                                 };///< The value of testSetupVariable that forces needsSetup.
    static constexpr const char* const push                   { "git push --progress"                                                                                                                                                                                               };///< Sends the commits of the branch to its upstream.
    static constexpr const char* const pushUpstream           { "git push --progress -u origin"                                                                                                                                                                                     };///< Sends the commits of the next branch to origin and sets its upstream.
    static constexpr const char* const pullMerge              { "git pull --no-rebase --progress"                                                                                                                                                                                   };///< Fetches the upstream and merges it.
    static constexpr const char* const commitNoEdit           { "git commit --no-edit"                                                                                                                                                                                              };///< Makes the merge commit with its prepared message.
    static constexpr const char* const mergeAbort             { "git merge --abort"                                                                                                                                                                                                 };///< Stops a merge and restores the tree.
    static constexpr const char* const resetHard              { "git reset --hard"                                                                                                                                                                                                  };///< Sets the tree and the index to HEAD.
    static constexpr const char* const rebaseContinue         { "git rebase --continue"                                                                                                                                                                                             };///< Continues a rebase after its conflicts are resolved.
    static constexpr const char* const rebaseAbort            { "git rebase --abort"                                                                                                                                                                                                };///< Stops a rebase and restores the branch.
    static constexpr const char* const terminalPromptVariable { "GIT_TERMINAL_PROMPT"                                                                                                                                                                                               };///< The environment variable that stops a credential prompt on the terminal.
    static constexpr const char* const terminalPromptValue    { "0"                                                                                                                                                                                                                 };///< The value of terminalPromptVariable that stops the prompt.
    static constexpr const char* const addAll                 { "git add -A"                                                                                                                                                                                                        };///< Stages every change of the tree.
    static constexpr const char* const commitFile             { "git commit -F .git/COMMIT_EDITMSG"                                                                                                                                                                                 };///< Makes a commit with the message of the file.
    static constexpr const char* const force                  { "--force"                                                                                                                                                                                                           };///< The push option that replaces the remote branch.
    static constexpr const char* const fetchOrigin            { "git fetch --progress origin"                                                                                                                                                                                       };///< Fetches the branches of origin.
    static constexpr const char* const resetHardHead          { "git reset --hard HEAD"                                                                                                                                                                                             };///< Sets the tree and the index to HEAD.
    static constexpr const char* const resetHardOrigin        { "git reset --hard origin/"                                                                                                                                                                                          };///< The start of the reset to the remote branch; the branch name follows with no space.
    static constexpr const char* const clean                  { "git clean -fd"                                                                                                                                                                                                     };///< Removes the untracked files and folders.
    static constexpr const char* const remoteUrl              { "git remote get-url origin"                                                                                                                                                                                         };///< Prints the address of origin.
    static constexpr const char* const historyLog             { "git -c core.quotePath=false log --format=%x1e%H%x1f%h%x1f%P%x1f%an%x1f%ae%x1f%aI%x1f%ar%x1f%D%x1f%s%x1f%b%x1d -n"                                                                                                  };///< The commits of HEAD with metadata fields; the count follows.
    static constexpr const char* const commitFiles            { "git -c core.quotePath=false show --root -M --raw --numstat --format="                                                                                                                                              };///< The status and count lines of the files of one commit; the hash follows.
    static constexpr const char* const rangeLog               { "git -c core.quotePath=false log -M --raw --numstat --format=%x1e%H%x1f%h%x1f%P%x1f%an%x1f%ae%x1f%aI%x1f%ar%x1f%D%x1f%s%x1f%b%x1d"                                                                                  };///< The commits of a range with status and count lines of their files; the range follows.
    static constexpr const char* const functionLog            { "git -c core.quotePath=false log --no-patch --format=%x1e%H%x1f%h%x1f%P%x1f%an%x1f%ae%x1f%aI%x1f%ar%x1f%D%x1f%s%x1f%b%x1d -L"                                                                                       };///< The commits that changed one function, with no patch.
    static constexpr const char* const showPatch              { "git -c core.quotePath=false show --root -M --color=always --word-diff=color --format="                                                                                                                             };///< Prints the diff patch of a commit.
    static constexpr const char* const functionPatch          { "git -c core.quotePath=false log --color=always --word-diff=color --format= -n 1 -L"                                                                                                                                };///< Prints the patch of one function in one commit.
    static constexpr const char* const changes                { "git -c core.quotePath=false diff -M --color=always --word-diff=color HEAD"                                                                                                                                         };///< Prints the patch of the working tree.
    static constexpr const char* const changesCounts          { "git -c core.quotePath=false diff -M --raw --numstat HEAD"                                                                                                                                                          };///< The status and count lines of the changed files of the working tree.
    static constexpr const char* const untrackedPatch         { "git -c core.quotePath=false diff --color=always --word-diff=color --no-index --"                                                                                                                                   };///< Compares two paths of the file system.
    static constexpr const char* const pathOption             { "--"                                                                                                                                                                                                                };///< The option before a path.
    static constexpr const char* const untrackedFiles         { "git -c core.quotePath=false ls-files --others --exclude-standard"                                                                                                                                                  };///< The files that are not tracked and not ignored.
    static constexpr const char* const searchOption           { "-S"                                                                                                                                                                                                                };///< The option of a search text; the text follows with no space.
    static constexpr const char* const incomingPrefix         { "HEAD.."                                                                                                                                                                                                            };///< The start of the range of the commits that a pull gives.
    static constexpr const char* const outgoingSuffix         { "..HEAD"                                                                                                                                                                                                            };///< The end of the range of the commits that a push gives.
    static constexpr const char* const upstreamName           { "@{u}"                                                                                                                                                                                                              };///< The upstream of the branch.
    static constexpr const char* const recordSeparator        { "1e"                                                                                                                                                                                                                };///< The byte that starts a commit record.
    static constexpr const char* const fieldSeparator         { "1f"                                                                                                                                                                                                                };///< The byte between the fields of a commit record.
    static constexpr const char* const headSeparator          { "1d"                                                                                                                                                                                                                };///< The byte that ends the fields of a commit record.
    static constexpr const char* const stashLabel             { "TIT DIRTY-OP SNAPSHOT"                                                                                                                                                                                             };///< The message of every stash that tit makes.
    static constexpr const char* const stashPush              { "git stash push -u -m"                                                                                                                                                                                              };///< Saves the changes and the untracked files; the message follows.
    static constexpr const char* const stashApply             { "git stash apply"                                                                                                                                                                                                   };///< Applies a stash and keeps it.
    static constexpr const char* const stashDrop              { "git stash drop"                                                                                                                                                                                                    };///< Removes a stash.
    static constexpr const char* const stashLog               { "git log -g --first-parent -n 1 --format=%gd refs/stash"                                                                                                                                                            };///< Prints the reference of the newest stash that the next option selects.
    static constexpr const char* const grepOption             { "--grep="                                                                                                                                                                                                           };///< The start of the option that selects by message.
    static constexpr const char* const checkout               { "git checkout"                                                                                                                                                                                                      };///< Checks out the next commit or branch.
    static constexpr const char* const switchBranch           { "git switch"                                                                                                                                                                                                        };///< Switches to the next branch.
    static constexpr const char* const merge                  { "git merge"                                                                                                                                                                                                         };///< Merges the next commit or branch.
    static constexpr const char* const mergeName              { "git name-rev --name-only MERGE_HEAD"                                                                                                                                                                               };///< Prints a name of the commit that a merge brings in.
    static constexpr const char* const commitDate             { "git log -1 --format=%aI"                                                                                                                                                                                           };///< Prints the author date of HEAD.
    static constexpr const char* const showStage              { "git show"                                                                                                                                                                                                          };///< Prints one version of an unmerged file; the stage and the path follow as one arg.
    static constexpr const char* const checkoutStage          { "git checkout-index -f --stage="                                                                                                                                                                                    };///< Writes one version of an unmerged file; the stage number follows with no space.
    static constexpr const char* const add                    { "git add --"                                                                                                                                                                                                        };///< Stages the next path.
    static constexpr const char* const remove                 { "git rm -f --"                                                                                                                                                                                                      };///< Removes the next path from the tree and the index.
    static constexpr const char* const zeroHash               { "0"                                                                                                                                                                                                                 };///< The character of the hash of a version that does not exist.
    static constexpr const char* const branches               { "git for-each-ref --sort=-committerdate refs/heads --format=%(refname:short)%09%(HEAD)%09%(objectname:short)%09%(subject)%09%(authorname)%09%(committerdate:rfc)%09%(upstream:short)%09%(upstream:track,nobracket)" };///< Prints one record for each local branch.
    static constexpr const char* const mergeBase              { "git merge-base HEAD @{u}"                                                                                                                                                                                          };///< Prints the newest commit that HEAD and its upstream share.
    static constexpr const char* const countCommits           { "git rev-list --count"                                                                                                                                                                                              };///< Prints the count of the commits of the next range.
    static constexpr const char* const rangeSeparator         { ".."                                                                                                                                                                                                                };///< The text between the two ends of a range.
    static constexpr const char* const checkBranchName        { "git check-ref-format --branch"                                                                                                                                                                                     };///< Fails when the next name cannot be a branch name.
    static constexpr const char* const createBranch           { "git checkout -b"                                                                                                                                                                                                   };///< Creates the next branch and switches to it.
    static constexpr const char* const deleteBranch           { "git branch -D"                                                                                                                                                                                                     };///< Deletes the next branch.
    static constexpr const char* const rebase                 { "git rebase"                                                                                                                                                                                                        };///< Replays the commits of the branch on the next branch.
    static constexpr const char* const pullRebase             { "git pull --rebase --progress"                                                                                                                                                                                      };///< Fetches the upstream and replays the local commits on it.
    static constexpr const char* const rebaseLog              { "git log --reverse --format=%x1e%H%x1f%aI%x1f%h%x20%s%x1f%B%x1d"                                                                                                                                                    };///< The commits of a range, oldest first, with the message as the last field.
    static constexpr const char* const rebaseInteractive      { "git -c \"sequence.editor=cp .git/TIT_REBASE/todo\" rebase -i"                                                                                                                                                      };///< Runs a rebase with the list file of tit; the base follows.
    static constexpr const char* const rootOption             { "--root"                                                                                                                                                                                                            };///< The base of a rebase of every commit of the branch.
    static constexpr const char* const keepBaseUpstream       { "--keep-base @{u}"                                                                                                                                                                                                  };///< The base of a rebase that keeps the commit that HEAD and its upstream share.
    static constexpr const char* const headName               { "HEAD"                                                                                                                                                                                                              };///< The name of the current commit.
    static constexpr const char* const amendFile              { "exec git commit --amend -F .git/TIT_REBASE/"                                                                                                                                                                       };///< The line of the list that gives a commit the message of the next file.
    static constexpr const char* const editorVariable         { "GIT_EDITOR"                                                                                                                                                                                                        };///< The environment variable of the editor of a commit message.
    static constexpr const char* const editorValue            { "true"                                                                                                                                                                                                              };///< The value of editorVariable: a command that changes nothing and succeeds.
    static constexpr const char* const fetchQuiet             { "git fetch --quiet origin"                                                                                                                                                                                          };///< Fetches the branches of origin and prints nothing.
    static constexpr const char* const fetchAll               { "git fetch --all --progress"                                                                                                                                                                                        };///< Fetches every remote.
    static constexpr const char* const remoteHead             { "git symbolic-ref --short refs/remotes/origin/HEAD"                                                                                                                                                                 };///< Prints the default branch of origin, with its prefix.
    static constexpr const char* const setHeadAuto            { "git remote set-head origin --auto"                                                                                                                                                                                 };///< Sets the default branch of origin from the remote.
    static constexpr const char* const remoteAdd              { "git remote add origin"                                                                                                                                                                                             };///< Adds the next address as origin.
    static constexpr const char* const remoteSetUrl           { "git remote set-url origin"                                                                                                                                                                                         };///< Sets the next address for origin.
    static constexpr const char* const removeOrigin           { "git remote remove origin"                                                                                                                                                                                          };///< Removes origin.
    static constexpr const char* const setUpstreamOrigin      { "git branch --set-upstream-to=origin/"                                                                                                                                                                              };///< The start of the upstream line; the branch name follows with no space.
    static constexpr const char* const lfsFetch               { "git lfs fetch"                                                                                                                                                                                                     };///< Fetches the LFS objects.
    static constexpr const char* const lfsCheckout            { "git lfs checkout"                                                                                                                                                                                                  };///< Writes the content of the LFS files into the tree.
    static constexpr const char* const lfsInstall             { "git lfs install"                                                                                                                                                                                                   };///< Registers the LFS filters.
    static constexpr const char* const init                   { "git init"                                                                                                                                                                                                          };///< Makes a repository in the folder.
    static constexpr const char* const commitInitial          { "git commit -m \"Initialize repository with .gitignore\""                                                                                                                                                           };///< Makes the first commit of a new repository.
    static constexpr const char* const clone                  { "git clone --progress"                                                                                                                                                                                              };///< Clones the next address into the folder after it.
    static constexpr const char* const currentFolder          { "."                                                                                                                                                                                                                 };///< The folder of the command.
    static constexpr const char* const sshKeygen              { "ssh-keygen -t rsa -b 4096 -C"                                                                                                                                                                                      };///< Makes an SSH key; the comment follows.
    static constexpr const char* const keyFileOption          { "-f"                                                                                                                                                                                                                };///< The option before the path of the key.
    static constexpr const char* const emptyPassphrase        { "-N \"\""                                                                                                                                                                                                           };///< A key with no passphrase.
    static constexpr const char* const sshAdd                 { "ssh-add"                                                                                                                                                                                                           };///< Adds the next key to the SSH agent.
    static constexpr const char* const originPrefix           { "origin/"                                                                                                                                                                                                           };///< The start of the short name of a branch of origin.
    static constexpr const char* const lsTree                 { "git -c core.quotePath=false ls-tree -r --name-only"                                                                                                                                                                };///< Lists all tracked files at a revision.
    static constexpr const char* const fileHistoryLog         { "git -c core.quotePath=false log -M --follow --raw --numstat --format=%x1e%H%x1f%h%x1f%P%x1f%an%x1f%ae%x1f%aI%x1f%ar%x1f%D%x1f%s%x1f%b%x1d -n"                                                                      };///< Commits touching a single file across renames.
    static constexpr const char* const compareDiff            { "git -c core.quotePath=false diff -M --color=always --word-diff=color"                                                                                                                                              };///< Compares two revisions or a revision against the working tree.
    static constexpr const char* const compareCounts          { "git -c core.quotePath=false diff -M --raw --numstat"                                                                                                                                                               };///< Status and line counts comparing a revision against HEAD or working tree.
    static constexpr const char* const catFileSize            { "git cat-file -s"                                                                                                                                                                                                   };///< Prints the uncompressed byte size of a git object.
    static constexpr const char* const ignoreWhitespaceOption { "-w"                                                                                                                                                                                                                };///< Ignores whitespace changes in git diff/show.
    static constexpr const char* const statusAdded            { "A"                                                                                                                                                                                                                 };///< Git file status for an added file.
    static constexpr const char* const statusModified         { "M"                                                                                                                                                                                                                 };///< Git file status for a modified file.
    static constexpr const char* const statusDeleted          { "D"                                                                                                                                                                                                                 };///< Git file status for a deleted file.
    static constexpr const char* const statusRenamed          { "R"                                                                                                                                                                                                                 };///< Git file status for a renamed file.
};

/**______________________________END OF NAMESPACE______________________________*/
}// namespace text
namespace map
{
/*_____________________________________________________________________________*/

/** @brief Titles of the confirmation dialogs, in map::Confirmation order. */
static constexpr jam::LookupTable<int, const char*, 27> confirmationTitle {
        "Force Push Confirmation",
        "Replace Local Confirmation",
        "Pull from remote\?",
        "Pull diverged branches\?",
        "Discard Changes (Remote Available)",
        "Discard Changes",
        "DESTRUCTIVE OPERATION",
        "Save your changes\?",
        "Time Travel Confirmation",
        "Return to %s",
        "Stash Not Found",
        "Return to %s with uncommitted changes",
        "Return to %s with uncommitted changes",
        "Switch to %s with uncommitted changes\?",
        "Delete branch %s\?",
        "Merge branch\?",
        "Uncommitted changes",
        "Pin Confirmation",
        "Save your changes\?",
        "Unpin\?",
        "Save your changes\?",
        "Pull with rebase\?",
        "Rebase onto branch\?",
        "Uncommitted changes",
        "Rewrite commits\?",
        "Remove Remote",
        "\xe2\x9a\xa0\xef\xb8\x8f Branch name mismatch",
};
/** @brief Explanations of the confirmation dialogs, in map::Confirmation order. */
static constexpr jam::LookupTable<int, const char*, 27> confirmationExplanation {
        "This will force push to remote, overwriting remote history.\n\nAny commits on the remote that you don't have locally will be permanently lost.\n\nContinue\?",
        "This will discard all local changes and commits, resetting to match the remote exactly.\n\nAll uncommitted changes and untracked files will be permanently lost.\n\nContinue\?",
        "This will merge remote changes into your local branch.\n\nIf both branches modified the same files, conflicts may occur.\nYou'll be able to resolve them interactively.",
        "Your branches have diverged (both have new commits).\n\nThis will merge remote changes into your local branch.\n\nIf both branches modified the same files, conflicts may occur.",
        "You have uncommitted changes. How would you like to reset\?\n\n\xe2\x80\xa2 Reset to HEAD: Discards uncommitted changes, keeps local commits.\n\xe2\x80\xa2 Reset to Remote: Discards EVERYTHING (commits & changes) to match remote.",
        "This will discard all uncommitted changes and untracked files.\n\nYour local commits will be preserved.\n\nContinue\?",
        "This will discard all commits after %s.\nAny uncommitted changes will be lost.\n\nAre you sure you want to continue\?",
        "You have uncommitted changes. To pull, they must be temporarily saved.\n\nAfter the pull, we'll try to reapply them.\n(This may cause conflicts if the changes overlap.)",
        "%s\n\n%s\n\nExplore in read-only mode\?",
        "Any changes you made while time traveling will be STASHED (not discarded).\n\nYour original work (if any) will be restored.\n\nUse 'git stash apply stash@{0}' later to restore time travel changes.",
        "Original stash %s was manually dropped. Continue without restoring stash\?",
        "You have changes during time travel. Choose action:\n(Press ESC to cancel)",
        "You have changes during time travel. Choose action:\n(Press ESC to cancel)",
        "You have uncommitted changes. Choose action:\n(ESC to cancel)",
        "This cannot be undone. Force delete will drop unmerged commits on this branch.",
        "This will merge %s into %s.\n\nConflicts will be handled if they occur.\nBoth branches remain intact.",
        "You have uncommitted changes.\n\nTo merge, they must be temporarily stashed.\nAfter the merge, they'll be reapplied.\n\n(This may cause conflicts if changes overlap.)",
        "This will move %s to commit %s.\n\nThe commits after it stay safe. Unpin returns the branch to where it is now.\n\nYou cannot commit while pinned.\n\nPin here\?",
        "You have uncommitted changes. To pin, they must be temporarily saved.\n\nAfter the pin, we'll try to reapply them.\n(This may cause conflicts if the changes overlap.)",
        "This will return %s to commit %s, where it was before the pin.\n\nContinue\?",
        "You have uncommitted changes. To unpin, they must be temporarily saved.\n\nAfter the unpin, we'll try to reapply them.\n(This may cause conflicts if the changes overlap.)",
        "This will replay your local commits on top of the remote changes.\n\nIf both modified the same files, conflicts may occur.\nYou'll be able to resolve them interactively.",
        "This will replay the commits of %s on top of %s.\n\nConflicts will be handled if they occur.",
        "You have uncommitted changes.\n\nTo rebase, they must be temporarily stashed.\nAfter the rebase, they'll be reapplied.\n\n(This may cause conflicts if changes overlap.)",
        "This will rewrite %s unpushed commits.\n\nConflicts will be handled if they occur.\n\nContinue\?",
        "This will remove the origin remote from your repository.\n\nYou can add a new remote later.\n\nContinue\?",
        "Your local branch: %s\nRemote default branch: %s\n\nThis may cause confusion. Would you like to switch\?",
};
/** @brief Confirm button texts of the confirmation dialogs, in map::Confirmation order. */
static constexpr jam::LookupTable<int, const char*, 27> confirmationYes {
        "Force push",
        "Reset to remote",
        "Proceed",
        "Proceed",
        "Reset to HEAD",
        "Discard changes",
        "Rewind",
        "Save changes",
        "Time travel",
        "Return",
        "Continue",
        "Merge changes",
        "Stash changes",
        "Stash changes",
        "Delete",
        "Merge",
        "Stash and merge",
        "Pin",
        "Save changes",
        "Unpin",
        "Save changes",
        "Proceed",
        "Rebase",
        "Stash and rebase",
        "Rewrite",
        "Remove",
        "Switch to %s",
};
/** @brief Cancel or secondary button texts of the confirmation dialogs, in map::Confirmation order. */
static constexpr jam::LookupTable<int, const char*, 27> confirmationNo {
        "Cancel",
        "Cancel",
        "Cancel",
        "Cancel",
        "Reset to remote",
        "Cancel",
        "Cancel",
        "Discard changes",
        "Cancel",
        "Cancel",
        "Cancel",
        "Discard changes",
        "Discard changes",
        "Discard changes",
        "Cancel",
        "Cancel",
        "Cancel",
        "Cancel",
        "Discard changes",
        "Cancel",
        "Discard changes",
        "Cancel",
        "Cancel",
        "Cancel",
        "Cancel",
        "Cancel",
        "Stay on %s",
};

/**______________________________END OF NAMESPACE______________________________*/
}// namespace map
