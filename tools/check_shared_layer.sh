#!/usr/bin/env bash
# =============================================================================
# tools/check_shared_layer.sh
#
# The shared layer (tools/ without its two allow lists, build.sh, .github/,
# docs/index.html, .clang-format and .gitignore) is the same, file for file, on
# main, which builds every target, and on the branch of each target (aug2,
# usa, pal, jpn, kor; README.md, "Targets and branches"). The target is chosen
# by the configuration a tree holds (tools/kuon_version.py), never by a
# branch's own copy of a tool. A change to the shared layer lands on main
# first; tools/carry_to_branch.sh copies it to the others.
# tools/dev_native_allow.txt and tools/content_allow.txt are left out: they
# hold the allowed sites of the branch's own sources.
#
#   tools/check_shared_layer.sh                  the checked-out branch and the
#                                                working tree, against local
#                                                main, or origin/main where
#                                                there is no local one
#   tools/check_shared_layer.sh BRANCH COMMIT    BRANCH's name and COMMIT's tree
#                                                against origin/main, fetched
#                                                (the pre-push hook, for each
#                                                target branch pushed)
#   tools/check_shared_layer.sh --paths          the pathspecs, one a line
#
# MAIN_REF=<ref> compares with another commit. On main there is nothing to
# compare and it passes. Exit 1: a file differs; 2: no main to compare with.
# =============================================================================
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

SHARED=(tools ':(exclude)tools/dev_native_allow.txt' ':(exclude)tools/content_allow.txt'
        build.sh .github docs/index.html .clang-format .gitignore)

if [[ "${1:-}" == --paths ]]; then printf '%s\n' "${SHARED[@]}"; exit 0; fi

branch="${1:-$(git symbolic-ref --short -q HEAD || echo HEAD)}"
commit="${2:-}"
if [[ "$branch" == main ]]; then
    echo "check_shared_layer: OK (main, the shared layer's home)"
    exit 0
fi

ref="${MAIN_REF:-}"
if [[ -z "$ref" && -z "$commit" ]] && git rev-parse -q --verify 'refs/heads/main^{commit}' >/dev/null; then
    ref=main
fi
if [[ -z "$ref" ]]; then
    if ! git fetch --quiet origin main; then
        echo "check_shared_layer: git fetch origin main failed; nothing to compare $branch with" >&2
        exit 2
    fi
    ref=origin/main
fi
at="$(git rev-parse --short "$ref^{commit}")" || exit 2

stat="$(git diff --stat "$ref" ${commit:+"$commit"} -- "${SHARED[@]}")"
if [[ -n "$stat" ]]; then
    echo "check_shared_layer: $branch differs from $ref ($at) in the shared layer:" >&2
    printf '%s\n' "$stat" | sed 's/^/  /' >&2
    echo "  Land the change on main first, then run tools/carry_to_branch.sh (docs/BUILDING.md, \"The target branches\")." >&2
    exit 1
fi
echo "check_shared_layer: OK ($branch has the shared layer of $ref, $at)"
