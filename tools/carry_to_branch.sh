#!/usr/bin/env bash
# =============================================================================
# tools/carry_to_branch.sh: bring main's work to the branch of a target.
#
#   tools/carry_to_branch.sh layer <slug>...|all   the shared layer alone, file
#                                                  for file (tools/check_shared_layer.sh)
#   tools/carry_to_branch.sh tree <slug>...|all    the shared layer and the target's
#                                                  sources, configuration and documents
#                                                  as main has them (tools/target_tree.py)
#
# For each slug: switch this working tree to its branch, copy, run the three
# scanners over every tracked file and the gate of the branch's one target from
# a clean build directory, then commit. At the end it goes back to the branch
# it began on. It stops at the first failure and leaves that branch checked out as it
# is. A branch that has it all already gets no commit. It never pushes and never tags.
#
# `tree` is for a target that is not released: once <slug>-v1.0.0 exists its
# sources are frozen, a fix is ported by hand as a hotfix, and `tree` refuses.
# README.md is each branch's own and is not touched.
#
# FROM=<ref>         what is carried (default: main)
# PREFIX=<prefix>    the branches are <prefix><slug> (default: none)
# WHY=<text>         a last paragraph for the commit message
#
# The working tree has to be clean and to have .venv, tools/cc/ and baserom/
# (docs/BUILDING.md); a branch checked out in another worktree is refused by git.
# =============================================================================
set -euo pipefail

main() {
    local root mode ref at home slug branch version
    root="$(cd "$(dirname "$0")/.." && pwd)"
    cd "$root"
    mode="${1:-}"
    shift || true
    if [[ "$mode" != layer && "$mode" != tree ]] || [[ $# -eq 0 ]]; then
        sed -n '2,/^# ====.*$/{/^#/p}' "$0" >&2
        sed -n '5,10p' "$0" >&2
        return 2
    fi
    local py=".venv/bin/python -I" shared
    [[ "$*" != all ]] || set -- $($py -c 'import sys; sys.path.insert(0, "tools"); import kuon_version; print(*kuon_version.VERSIONS)')
    mapfile -t shared < <(tools/check_shared_layer.sh --paths)
    ref="$(git rev-parse "${FROM:-main}^{commit}")"
    at="$(git rev-parse --short "$ref")"
    if [[ -n "$(git status --porcelain --untracked-files=no)" ]]; then
        echo "carry_to_branch: the working tree is not clean" >&2
        return 1
    fi
    home="$(git symbolic-ref --short -q HEAD || git rev-parse HEAD)"
    for slug in "$@"; do
        if [[ "$mode" == tree ]] && git rev-parse -q --verify "refs/tags/$slug-v1.0.0" >/dev/null; then
            echo "carry_to_branch: $slug-v1.0.0 exists: its sources are frozen; port the fix by hand, or carry the layer" >&2
            return 1
        fi
    done
    for slug in "$@"; do
        branch="${PREFIX:-}$slug"
        echo "==> carry_to_branch: $mode of $at to $branch"
        git switch --quiet "$branch"
        git restore --source="$ref" --staged --worktree -- "${shared[@]}"
        [[ "$mode" == layer ]] || $py tools/target_tree.py "$slug" "$ref"
        if git diff --cached --quiet; then
            echo "carry_to_branch: $branch has it already"
            continue
        fi
        version="$($py -c 'import sys; sys.path.insert(0, "tools"); import kuon_version; print(*kuon_version.configured_versions())')"
        if [[ "$version" != "$slug" ]]; then
            echo "carry_to_branch: $branch builds '$version', not $slug alone" >&2
            return 1
        fi
        # Given the files by name the scanners read them all, not the staged ones.
        FILES="$(git ls-files)" tools/check_no_rom.sh
        git ls-files -- Seimei src | grep -E '\.(c|h)$' | xargs $py tools/check_dev_native.py
        git ls-files -- Seimei src | grep -E '\.(c|h)$' | xargs $py tools/check_content.py
        tools/build.sh gate-all
        tools/build.sh progress
        git add -- "docs/$slug/PROGRESS.md" "docs/$slug/progress.json"
        if [[ "$mode" == layer ]]; then
            git commit --quiet -m "$slug: carry main's shared layer ($at)" ${WHY:+-m "$WHY"}
        else
            git commit --quiet -m "$slug: the target's tree and the shared layer as main has them ($at)" ${WHY:+-m "$WHY"}
        fi
        MAIN_REF="$ref" tools/check_shared_layer.sh
        echo "carry_to_branch: $branch is at $(git rev-parse --short HEAD)"
    done
    git switch --quiet "$home"
}
# The file changes under the shell when a branch is switched: read it all first.
main "$@"; exit
