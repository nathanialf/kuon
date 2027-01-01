#!/usr/bin/env bash
# Format (or check) the tracked C. The game's sources that stand on the base's
# lines are laid out by tools/layout_lines.py, which uses clang-format within
# the line; the rest is clang-format's, with the tracked .clang-format.
#   tools/format.sh            # rewrite every tracked .c and .h under Seimei/ and src/
#   tools/format.sh --check    # exit 1 if any is not formatted (pre-commit)
#   tools/format.sh FILE...    # just these files
# Whitespace and line breaks only; run the gate after it all the same.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CF="$ROOT/.venv/bin/clang-format"
if [[ ! -x "$CF" ]]; then
    echo "format: $CF not found; run tools/setup.sh" >&2
    exit 1
fi
mode=format
if [[ "${1:-}" == "--check" ]]; then mode=check; shift; fi
cd "$ROOT"
if [[ $# -gt 0 ]]; then
    files=("$@")
else
    mapfile -t files < <(git ls-files --cached --others --exclude-standard 'Seimei/*.c' 'Seimei/*.h' 'src/*.c' 'src/*.h')
fi
[[ ${#files[@]} -gt 0 ]] || exit 0
owned="$(.venv/bin/python -I tools/layout_lines.py --owns)"
laid=(); rest=()
for f in "${files[@]}"; do
    [[ -f "$f" ]] || continue
    f="$(realpath --relative-to=. "$f")"
    if grep -qxF -- "$f" <<<"$owned"; then laid+=("$f"); else rest+=("$f"); fi
done
if [[ "$mode" == check ]]; then
    bad=0
    for f in "${rest[@]}"; do
        if ! "$CF" --dry-run -Werror "$f" >/dev/null 2>&1; then
            echo "format: $f is not clang-formatted (run tools/format.sh $f)" >&2
            bad=1
        fi
    done
    if [[ ${#laid[@]} -gt 0 ]]; then
        .venv/bin/python -I tools/layout_lines.py --check "${laid[@]}" || bad=1
    fi
    exit $bad
fi
[[ ${#rest[@]} -eq 0 ]] || "$CF" -i "${rest[@]}"
[[ ${#laid[@]} -eq 0 ]] || .venv/bin/python -I tools/layout_lines.py "${laid[@]}"
