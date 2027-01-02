#!/usr/bin/env bash
# Build the public compiler and export only the validated installation to later steps.
set -euo pipefail

fail() { printf 'Fledge setup: %s\n' "$1" >&2; exit 1; }

[[ -n ${GITHUB_ENV:-} && ${RUNNER_TEMP:-} == /* && -d $RUNNER_TEMP ]] ||
    fail "expected GITHUB_ENV and an absolute runner temporary directory"
[[ $RUNNER_TEMP != *$'\n'* && $RUNNER_TEMP != *$'\r'* ]] || fail "invalid runner directory"
cd "$(dirname "${BASH_SOURCE[0]}")/../.."

python=""
for candidate in python3 python3.15 python3.14 python3.13 python3.12 python3.11; do
    if "$candidate" -IB -c 'import tomllib' >/dev/null 2>&1; then
        python="$candidate"
        break
    fi
done
[[ -n $python ]] || fail "Python 3.11 or newer is required"

# VERSION is abbreviated. Never fetch a short id or infer a branch from it.
repo=https://github.com/chromealex/fledge
rev=$("$python" -IB - "$repo" <<'PY'
from pathlib import Path
import re, sys, tomllib

root = Path("engine/fledge")
try:
    version = (root / "generated/VERSION").read_text(encoding="utf-8").strip()
    packages = tomllib.loads((root / "fledge.lock").read_text(encoding="utf-8"))["package"]
    pin = re.fullmatch(r"fledge [^\s]+ \(([0-9a-f]{10,40})\)", version)
    pins = {p["rev"] for p in packages if p.get("source") == "git+" + sys.argv[1]
            and re.fullmatch(r"[0-9a-f]{40}", p["rev"]) and pin and p["rev"].startswith(pin[1])}
except (OSError, KeyError, TypeError, ValueError, AttributeError):
    sys.exit("Fledge setup: cannot read VERSION or fledge.lock")
if len(pins) != 1:
    sys.exit("Fledge setup: expected one full public commit matching VERSION")
print(pins.pop())
PY
)

# A persistent runner may have other compiler checkouts or a populated package store.
area=$(mktemp -d "$RUNNER_TEMP/nemi-fledge.XXXXXXXX" 2>/dev/null) || fail "cannot create workspace"
compiler="$area/compiler"
export FLEDGE_HOME="$area/packages" GIT_TERMINAL_PROMPT=0
# A self-hosted runner's personal Git settings must not supply credentials.
export GIT_CONFIG_GLOBAL=/dev/null GIT_CONFIG_NOSYSTEM=1
export FLEDGE="$compiler/target/release/fledge"
export CARGO_TARGET_DIR="$compiler/target"
printf 'Preparing Fledge %s\n' "$rev"
git init -q "$compiler" 2>/dev/null || fail "cannot initialize compiler checkout"
git -C "$compiler" fetch -q --no-tags --depth=1 "$repo" "$rev" 2>/dev/null || fail "fetch failed"
git -C "$compiler" checkout -q --detach FETCH_HEAD 2>/dev/null || fail "checkout failed"
actual=$(git -C "$compiler" rev-parse HEAD 2>/dev/null) || fail "cannot read HEAD"
[[ "$actual" == "$rev" ]] || fail "compiler commit mismatch"
(cd "$compiler" && cargo build --locked --release --bin fledge) >/dev/null 2>&1 || fail "compiler build failed"
version=$("$FLEDGE" --version 2>/dev/null) || fail "cannot read compiler version"
[[ "$version" == "$(tr -d '\r\n' < engine/fledge/generated/VERSION)" ]] || fail "compiler version mismatch"
(cd engine/fledge && "$FLEDGE" fetch --locked) >/dev/null 2>&1 || fail "locked package fetch failed"
# GitHub prints the job environment on subsequent steps.
if [[ ${GITHUB_ACTIONS:-} == true ]]; then
    printf '::add-mask::%s\n' "${area//%/%25}"
fi
printf 'NEMI_FLEDGE_SOURCE=%s\nFLEDGE_HOME=%s\nFLEDGE=%s\n' "$compiler" "$FLEDGE_HOME" "$FLEDGE" >> "$GITHUB_ENV"
echo "Fledge and locked packages ready"
