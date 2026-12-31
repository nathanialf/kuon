#!/usr/bin/env bash
# =============================================================================
# build_pages_site.sh: assemble the progress dashboard into _site/
#
# Run by .github/workflows/pages.yml on a push to main. Layout produced:
#   _site/index.html          the dashboard page (docs/index.html)
#   _site/aug2/progress.json  the preview build's data (docs/aug2/, this branch)
#   _site/aug2/PROGRESS.md
#   _site/usa/progress.json   the retail target's data, read from branch `usa`
#   _site/usa/PROGRESS.md     (docs/usa/ there) with `git show`
#   _site/pal/..., jpn/..., kor/...
#                             the same for the European, Japanese and Korean
#                             targets, each on the branch of its own name.
#                             A branch that is absent, or has no data, leaves
#                             a warning and no file, and the page then does
#                             not offer that target
#   _site/progress.json       a root copy of the default target's data, the
#   _site/PROGRESS.md         page's fallback when a <slug>/ fetch misses
#
# Only the files named in DATA_FILES are published from each docs/<slug>/,
# not all of docs/: docs/ also holds the project's documentation, and a Pages
# deploy is public, so the served set is named rather than taken as a
# directory. A target on another branch is a "slug:branch" pair of OTHER.
# =============================================================================
set -euo pipefail

SLUGS="aug2"
DEFAULT_SLUG="aug2"
DATA_FILES="progress.json PROGRESS.md"
OTHER="usa:usa pal:pal jpn:jpn kor:kor"

rm -rf _site
mkdir -p _site

for slug in $SLUGS; do
    mkdir -p "_site/$slug"
    for f in $DATA_FILES; do
        if [ -f "docs/$slug/$f" ]; then
            cp "docs/$slug/$f" "_site/$slug/$f"
        else
            echo "::warning title=Pages::docs/$slug/$f is missing; the page will say so."
        fi
    done
done

# The runner's checkout holds one branch; one commit of each other is enough.
for pair in $OTHER; do
    slug="${pair%%:*}"; branch="${pair##*:}"
    mkdir -p "_site/$slug"
    if git fetch --no-tags --depth=1 origin "+refs/heads/$branch:refs/remotes/origin/$branch"; then
        for f in $DATA_FILES; do
            git show "refs/remotes/origin/$branch:docs/$slug/$f" > "_site/$slug/$f" 2>/dev/null || {
                rm -f "_site/$slug/$f"
                echo "::warning title=Pages::$branch:docs/$slug/$f is missing; the page will say so."
            }
        done
    else
        echo "::warning title=Pages::could not fetch branch $branch; the page will say so."
    fi
done

if [ -d "_site/$DEFAULT_SLUG" ]; then
    cp -R "_site/$DEFAULT_SLUG/." _site/
fi
cp docs/index.html _site/index.html

echo "build_pages_site: assembled site:"
find _site -type f | LC_ALL=C sort | while read -r f; do
    printf '  %s (%s bytes)\n' "$f" "$(wc -c < "$f")"
done
