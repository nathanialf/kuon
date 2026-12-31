#!/usr/bin/env bash
# =============================================================================
# build_pages_site.sh: assemble the progress dashboard into _site/
#
# Run by .github/workflows/pages.yml on a push to main. Layout produced:
#   _site/index.html          the dashboard page (docs/index.html)
#   _site/<slug>/progress.json   one target's data, from docs/<slug>/: aug2 (the
#   _site/<slug>/PROGRESS.md     preview build), usa, pal, kor, jpn
#                             A target without data has not passed its gate
#                             (tools/progress.py writes none for it, nor for a
#                             held one): that leaves a notice and no file, and
#                             the page then does not offer it
#   _site/progress.json       a root copy of the default target's data, the
#   _site/PROGRESS.md         page's fallback when a <slug>/ fetch misses
#
# Only the files named in DATA_FILES are published from each docs/<slug>/,
# not all of docs/: docs/ also holds the project's documentation, and a Pages
# deploy is public, so the served set is named rather than taken as a
# directory.
# =============================================================================
set -euo pipefail

SLUGS="aug2 usa pal kor jpn"
DEFAULT_SLUG="aug2"
DATA_FILES="progress.json PROGRESS.md"

rm -rf _site
mkdir -p _site

for slug in $SLUGS; do
    if [ ! -f "docs/$slug/progress.json" ]; then
        echo "::notice title=Pages::docs/$slug/progress.json is not there; the page does not offer $slug."
        continue
    fi
    mkdir -p "_site/$slug"
    for f in $DATA_FILES; do
        cp "docs/$slug/$f" "_site/$slug/$f"
    done
done

if [ -d "_site/$DEFAULT_SLUG" ]; then
    cp -R "_site/$DEFAULT_SLUG/." _site/
fi
cp docs/index.html _site/index.html

echo "build_pages_site: assembled site:"
find _site -type f | LC_ALL=C sort | while read -r f; do
    printf '  %s (%s bytes)\n' "$f" "$(wc -c < "$f")"
done
