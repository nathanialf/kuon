#!/usr/bin/env bash
# Install the git hooks:
#   pre-commit  IP scan, crutch check, typed-table check, format check, then the gate of every
#               configured target and a refresh of the progress files
#   pre-push    the gate again on the tip being pushed (the backstop for a
#               commit made with --no-verify); for the branch of a target also
#               the shared layer, which has to be that of origin/main
# Re-run whenever a hook body changes.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
GITDIR="$(cd "$ROOT" && git rev-parse --git-common-dir)"
case "$GITDIR" in /*) ;; *) GITDIR="$ROOT/$GITDIR" ;; esac
mkdir -p "$GITDIR/hooks"

cat > "$GITDIR/hooks/pre-commit" <<'EOF'
#!/usr/bin/env bash
# Installed by tools/install_hooks.sh.
set -e
ROOT="$(git rev-parse --show-toplevel)"
cd "$ROOT"
PY=".venv/bin/python -I"

tools/check_no_rom.sh
$PY tools/check_dev_native.py
if [[ -f tools/check_content.py ]]; then  # a branch from before it has none
    $PY tools/check_content.py
fi

STAGED_C=$(git diff --cached --name-only --diff-filter=ACMR | grep -E '^(Seimei|src)/.*\.(c|h)$' || true)
if [[ -n "$STAGED_C" ]]; then
    # shellcheck disable=SC2086
    tools/format.sh --check $STAGED_C
fi

if ! git diff --cached --name-only | grep -qE '^(Seimei/|src/|config/|tools/|build\.sh)'; then
    exit 0
fi
echo "pre-commit: tools/build.sh gate-all ..."
if ! tools/build.sh gate-all; then
    echo "pre-commit: GATE FAILED: the staged tree does not rebuild the base ELF." >&2
    exit 1
fi
tools/build.sh progress-all
git add docs/*/PROGRESS.md docs/*/progress.json
EOF

cat > "$GITDIR/hooks/pre-push" <<'EOF'
#!/usr/bin/env bash
# Installed by tools/install_hooks.sh.
set -e
ROOT="$(git rev-parse --show-toplevel)"
cd "$ROOT"
failed=0
while read -r local_ref local_sha remote_ref remote_sha; do
    [[ "$local_sha" =~ ^0+$ ]] && continue
    if [[ "$(git rev-parse HEAD)" != "$(git rev-parse "$local_sha^{commit}")" ]] || ! git diff --quiet HEAD -- Seimei src config tools; then
        echo "pre-push: the working tree is not the tip being pushed ($local_ref); check it out clean first." >&2
        failed=1
        continue
    fi
    case "$remote_ref" in
        refs/heads/aug2|refs/heads/usa|refs/heads/pal|refs/heads/jpn|refs/heads/kor)
            if [[ -x tools/check_shared_layer.sh ]] &&
               ! tools/check_shared_layer.sh "${remote_ref#refs/heads/}" "$local_sha"; then failed=1; fi ;;
    esac
    if ! tools/build.sh gate-all >/dev/null 2>&1; then
        echo "pre-push: GATE FAILED on $local_ref: refusing push (run tools/build.sh gate-all)." >&2
        failed=1
    fi
done
exit $failed
EOF
chmod +x "$GITDIR/hooks/pre-commit" "$GITDIR/hooks/pre-push"
echo "install_hooks: pre-commit and pre-push installed in $GITDIR/hooks"
