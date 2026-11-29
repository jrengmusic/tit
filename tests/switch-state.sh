#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_DIR="${SCRIPT_DIR}/repo"
REMOTE_DIR="${SCRIPT_DIR}/remote"
TMP_CLONE="${SCRIPT_DIR}/.tmp-peer"

export GIT_AUTHOR_NAME="TIT Tester"
export GIT_AUTHOR_EMAIL="tester@tit.local"
export GIT_COMMITTER_NAME="TIT Tester"
export GIT_COMMITTER_EMAIL="tester@tit.local"
export GIT_TERMINAL_PROMPT=0

cleanup() {
    rm -rf "${REPO_DIR}" "${REMOTE_DIR}" "${TMP_CLONE}"
}

ensure_clean_sandbox() {
    cleanup
    mkdir -p "${REPO_DIR}"
}

write_sample_files() {
    mkdir -p "${REPO_DIR}/src"
    cat > "${REPO_DIR}/README.md" <<'EOF'
# Test Sandbox Repo

Sandbox repository for TIT runtime QC.
EOF
    cat > "${REPO_DIR}/src/math.cpp" <<'EOF'
#include <iostream>

int add (int a, int b)
{
    return a + b;
}

int multiply (int a, int b)
{
    return a * b;
}
EOF
    cat > "${REPO_DIR}/src/shared.txt" <<'EOF'
line 1: alpha
line 2: beta
line 3: gamma
line 4: delta
EOF
    cat > "${REPO_DIR}/src/config.txt" <<'EOF'
mode=default
retries=3
timeout=30
EOF
}

init_base_repo() {
    ensure_clean_sandbox
    git -C "${REPO_DIR}" init -b main >/dev/null 2>&1
    write_sample_files
    git -C "${REPO_DIR}" add -A
    git -C "${REPO_DIR}" commit -m "chore: initial sandbox commit" >/dev/null 2>&1

    printf "\nint subtract (int a, int b)\n{\n    return a - b;\n}\n" >> "${REPO_DIR}/src/math.cpp"
    git -C "${REPO_DIR}" add -A
    git -C "${REPO_DIR}" commit -m "feat: add subtract helper" >/dev/null 2>&1

    sed -i '' 's/retries=3/retries=5/' "${REPO_DIR}/src/config.txt"
    git -C "${REPO_DIR}" add -A
    git -C "${REPO_DIR}" commit -m "fix: bump default retries to 5" >/dev/null 2>&1
}

attach_bare_remote() {
    git init --bare "${REMOTE_DIR}" >/dev/null 2>&1
    git -C "${REPO_DIR}" remote add origin "${REMOTE_DIR}"
    git -C "${REPO_DIR}" push -u origin main >/dev/null 2>&1
}

make_dirty() {
    printf "\n// uncommitted local edit\n" >> "${REPO_DIR}/src/math.cpp"
    printf "staged change\n" > "${REPO_DIR}/src/staged.txt"
    git -C "${REPO_DIR}" add "${REPO_DIR}/src/staged.txt"
    printf "untracked scratch file\n" > "${REPO_DIR}/untracked.tmp"
}

add_local_commits() {
    local count="${1:-2}"
    for i in $(seq 1 "${count}"); do
        printf "local commit %s\n" "${i}" >> "${REPO_DIR}/README.md"
        git -C "${REPO_DIR}" add README.md
        git -C "${REPO_DIR}" commit -m "feat: local commit ${i}" >/dev/null 2>&1
    done
}

add_remote_commits() {
    local count="${1:-2}"
    local conflict_mode="${2:-no}"
    git clone "${REMOTE_DIR}" "${TMP_CLONE}" >/dev/null 2>&1
    for i in $(seq 1 "${count}"); do
        if [[ "${conflict_mode}" == "yes" && "${i}" == "1" ]]; then
            sed -i '' 's/line 2: beta/line 2: REMOTE_BETA/' "${TMP_CLONE}/src/shared.txt"
            sed -i '' 's/mode=default/mode=remote/' "${TMP_CLONE}/src/config.txt"
        else
            printf "remote update %s\n" "${i}" >> "${TMP_CLONE}/src/remote-notes.txt"
        fi
        git -C "${TMP_CLONE}" add -A
        git -C "${TMP_CLONE}" commit -m "chore: remote commit ${i}" >/dev/null 2>&1
    done
    git -C "${TMP_CLONE}" push origin main >/dev/null 2>&1
    rm -rf "${TMP_CLONE}"
    git -C "${REPO_DIR}" fetch origin >/dev/null 2>&1
}

add_conflicting_local_commit() {
    sed -i '' 's/line 2: beta/line 2: LOCAL_BETA/' "${REPO_DIR}/src/shared.txt"
    sed -i '' 's/mode=default/mode=local/' "${REPO_DIR}/src/config.txt"
    git -C "${REPO_DIR}" add -A
    git -C "${REPO_DIR}" commit -m "feat: local conflicting edits" >/dev/null 2>&1
}

print_list() {
    cat <<'EOF'
Available states for tests/repo/:
  not-repo                   Empty directory (no .git)
  not-repo-files             Directory with files, no .git
  unborn-clean               git init, no commits, clean
  unborn-dirty               git init, no commits, untracked files
  no-remote-clean            Repo with commits, no remote, clean
  no-remote-dirty            Repo with commits, no remote, dirty
  in-sync-clean              Remote attached, in sync, clean
  in-sync-dirty              Remote attached, in sync, dirty
  ahead-clean                2 commits ahead of origin/main, clean
  ahead-dirty                2 commits ahead of origin/main, dirty
  behind-clean               2 commits behind origin/main, clean
  behind-dirty               2 commits behind origin/main, dirty
  diverged-clean             2 ahead / 2 behind (non-conflicting), clean
  diverged-dirty             2 ahead / 2 behind (non-conflicting), dirty
  diverged-conflict-ready    Diverged on same lines (Pull triggers conflict)
  no-upstream-clean          Remote exists, branch has no upstream, clean
  no-upstream-dirty          Remote exists, branch has no upstream, dirty
  remote-unreachable         Remote points to nonexistent path
  merging-resolved           MERGE_HEAD present, all conflicts resolved & staged
  conflicted-merge           Active merge with 2 conflicted files
  conflicted-rebase          Active rebase stopped on conflict
  rebasing-resolved          rebase-merge present, conflict resolved & staged
  rebasing-interactive-ready 4 unpushed commits ready for interactive rebase
  time-travel-clean          Detached HEAD + .git/TIT_TIME_TRAVEL, clean
  time-travel-dirty          Detached HEAD + .git/TIT_TIME_TRAVEL, dirty
  detached-external          Detached HEAD without TIT marker
  pinned-clean               .git/TIT_PIN marker active, clean
  pinned-dirty               .git/TIT_PIN marker active, dirty
  dirty-op-pull              .git/TIT_DIRTY_OP marker + TIT stash active
  multi-branch               4 branches (main, feature/alpha, feature/beta, bugfix/gamma)
  large-history              35 commits across multiple files & functions
  stale-index-lock           in-sync-clean + stale .git/index.lock
  stale-markers              in-sync-clean + stale .git/TIT_TIME_TRAVEL on branch
  lfs-tracked                Repo with .gitattributes LFS filter rules
EOF
}

STATE="${1:-}"
if [[ -z "${STATE}" || "${STATE}" == "--list" || "${STATE}" == "-h" || "${STATE}" == "--help" ]]; then
    print_list
    exit 0
fi

case "${STATE}" in
    not-repo)
        ensure_clean_sandbox
        ;;
    not-repo-files)
        ensure_clean_sandbox
        write_sample_files
        ;;
    unborn-clean)
        ensure_clean_sandbox
        git -C "${REPO_DIR}" init -b main >/dev/null 2>&1
        ;;
    unborn-dirty)
        ensure_clean_sandbox
        git -C "${REPO_DIR}" init -b main >/dev/null 2>&1
        write_sample_files
        ;;
    no-remote-clean)
        init_base_repo
        ;;
    no-remote-dirty)
        init_base_repo
        make_dirty
        ;;
    in-sync-clean)
        init_base_repo
        attach_bare_remote
        ;;
    in-sync-dirty)
        init_base_repo
        attach_bare_remote
        make_dirty
        ;;
    ahead-clean)
        init_base_repo
        attach_bare_remote
        add_local_commits 2
        ;;
    ahead-dirty)
        init_base_repo
        attach_bare_remote
        add_local_commits 2
        make_dirty
        ;;
    behind-clean)
        init_base_repo
        attach_bare_remote
        add_remote_commits 2 no
        ;;
    behind-dirty)
        init_base_repo
        attach_bare_remote
        add_remote_commits 2 no
        make_dirty
        ;;
    diverged-clean)
        init_base_repo
        attach_bare_remote
        add_local_commits 2
        add_remote_commits 2 no
        ;;
    diverged-dirty)
        init_base_repo
        attach_bare_remote
        add_local_commits 2
        add_remote_commits 2 no
        make_dirty
        ;;
    diverged-conflict-ready)
        init_base_repo
        attach_bare_remote
        add_conflicting_local_commit
        add_remote_commits 1 yes
        ;;
    no-upstream-clean)
        init_base_repo
        attach_bare_remote
        git -C "${REPO_DIR}" checkout -b feature/no-upstream >/dev/null 2>&1
        add_local_commits 1
        ;;
    no-upstream-dirty)
        init_base_repo
        attach_bare_remote
        git -C "${REPO_DIR}" checkout -b feature/no-upstream >/dev/null 2>&1
        add_local_commits 1
        make_dirty
        ;;
    remote-unreachable)
        init_base_repo
        git -C "${REPO_DIR}" remote add origin /nonexistent/tit-remote.git
        ;;
    merging-resolved)
        init_base_repo
        attach_bare_remote
        add_local_commits 1
        add_remote_commits 1 no
        git -C "${REPO_DIR}" merge --no-commit --no-ff origin/main >/dev/null 2>&1 || true
        ;;
    conflicted-merge)
        init_base_repo
        attach_bare_remote
        add_conflicting_local_commit
        add_remote_commits 1 yes
        git -C "${REPO_DIR}" merge origin/main >/dev/null 2>&1 || true
        ;;
    conflicted-rebase)
        init_base_repo
        attach_bare_remote
        add_conflicting_local_commit
        add_remote_commits 1 yes
        git -C "${REPO_DIR}" rebase origin/main >/dev/null 2>&1 || true
        ;;
    rebasing-resolved)
        init_base_repo
        attach_bare_remote
        add_conflicting_local_commit
        add_remote_commits 1 yes
        git -C "${REPO_DIR}" rebase origin/main >/dev/null 2>&1 || true
        printf "line 1: alpha\nline 2: RESOLVED_BETA\nline 3: gamma\nline 4: delta\n" > "${REPO_DIR}/src/shared.txt"
        printf "mode=resolved\nretries=5\ntimeout=30\n" > "${REPO_DIR}/src/config.txt"
        git -C "${REPO_DIR}" add src/shared.txt src/config.txt
        ;;
    rebasing-interactive-ready)
        init_base_repo
        attach_bare_remote
        add_local_commits 4
        ;;
    time-travel-clean)
        init_base_repo
        attach_bare_remote
        local_head="$(git -C "${REPO_DIR}" rev-parse HEAD)"
        target_hash="$(git -C "${REPO_DIR}" rev-parse HEAD~2)"
        git -C "${REPO_DIR}" checkout --detach "${target_hash}" >/dev/null 2>&1
        printf "main\n%s\n" "${local_head}" > "${REPO_DIR}/.git/TIT_TIME_TRAVEL"
        ;;
    time-travel-dirty)
        init_base_repo
        attach_bare_remote
        local_head="$(git -C "${REPO_DIR}" rev-parse HEAD)"
        target_hash="$(git -C "${REPO_DIR}" rev-parse HEAD~2)"
        git -C "${REPO_DIR}" checkout --detach "${target_hash}" >/dev/null 2>&1
        printf "main\n%s\n" "${local_head}" > "${REPO_DIR}/.git/TIT_TIME_TRAVEL"
        make_dirty
        ;;
    detached-external)
        init_base_repo
        attach_bare_remote
        target_hash="$(git -C "${REPO_DIR}" rev-parse HEAD~1)"
        git -C "${REPO_DIR}" checkout --detach "${target_hash}" >/dev/null 2>&1
        ;;
    pinned-clean)
        init_base_repo
        attach_bare_remote
        local_head="$(git -C "${REPO_DIR}" rev-parse HEAD)"
        git -C "${REPO_DIR}" reset --hard HEAD~2 >/dev/null 2>&1
        printf "%s\n" "${local_head}" > "${REPO_DIR}/.git/TIT_PIN"
        ;;
    pinned-dirty)
        init_base_repo
        attach_bare_remote
        local_head="$(git -C "${REPO_DIR}" rev-parse HEAD)"
        git -C "${REPO_DIR}" reset --hard HEAD~2 >/dev/null 2>&1
        printf "%s\n" "${local_head}" > "${REPO_DIR}/.git/TIT_PIN"
        make_dirty
        ;;
    dirty-op-pull)
        init_base_repo
        attach_bare_remote
        make_dirty
        git -C "${REPO_DIR}" stash push -u -m "TIT_DIRTY_OP" >/dev/null 2>&1
        printf "pull_merge\n" > "${REPO_DIR}/.git/TIT_DIRTY_OP"
        ;;
    multi-branch)
        init_base_repo
        attach_bare_remote
        git -C "${REPO_DIR}" checkout -b feature/alpha >/dev/null 2>&1
        add_local_commits 2
        git -C "${REPO_DIR}" checkout main >/dev/null 2>&1
        git -C "${REPO_DIR}" checkout -b feature/beta >/dev/null 2>&1
        add_local_commits 1
        git -C "${REPO_DIR}" checkout main >/dev/null 2>&1
        git -C "${REPO_DIR}" checkout -b bugfix/gamma >/dev/null 2>&1
        add_local_commits 1
        git -C "${REPO_DIR}" checkout main >/dev/null 2>&1
        ;;
    large-history)
        init_base_repo
        attach_bare_remote
        for i in $(seq 1 32); do
            printf "entry %s\n" "${i}" >> "${REPO_DIR}/src/notes.md"
            if (( i % 5 == 0 )); then
                sed -i '' "s/return a + b;/return a + b; \/\/ rev ${i}/" "${REPO_DIR}/src/math.cpp"
            fi
            git -C "${REPO_DIR}" add -A
            git -C "${REPO_DIR}" commit -m "chore: history commit ${i}" >/dev/null 2>&1
        done
        git -C "${REPO_DIR}" push origin main >/dev/null 2>&1
        ;;
    stale-index-lock)
        init_base_repo
        attach_bare_remote
        touch "${REPO_DIR}/.git/index.lock"
        ;;
    stale-markers)
        init_base_repo
        attach_bare_remote
        printf "main\n%s\n" "$(git -C "${REPO_DIR}" rev-parse HEAD)" > "${REPO_DIR}/.git/TIT_TIME_TRAVEL"
        ;;
    lfs-tracked)
        init_base_repo
        attach_bare_remote
        printf "*.bin filter=lfs diff=lfs merge=lfs -text\n" > "${REPO_DIR}/.gitattributes"
        git -C "${REPO_DIR}" add .gitattributes
        git -C "${REPO_DIR}" commit -m "chore: track .bin with git lfs" >/dev/null 2>&1
        git -C "${REPO_DIR}" push origin main >/dev/null 2>&1
        ;;
    *)
        echo "Unknown state: ${STATE}" >&2
        print_list >&2
        exit 1
        ;;
esac

echo "tests/repo switched to: ${STATE}"
