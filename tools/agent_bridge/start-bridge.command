#!/bin/bash
# Nemi Agent Bridge: one-click start on macOS (double-click in Finder) and Linux (run in a terminal).
# Starts the store, the TLS device gateway on this computer's LAN address and prints the pairing code.
# Usage: start-bridge.command [GAME_FOLDER] [extra run_bridge.py start options]
#   The game folder is remembered in the bridge home (launcher.conf) after the first run.
# Environment: NEMI_BRIDGE_HOME (default ~/.nemi/agent-bridge), NEMI_BRIDGE_WAKE (e.g. claude),
#   NEMI_BRIDGE_PORT (default 8443). Keeps the computer awake while it runs (caffeinate / systemd-inhibit).
set -u
HERE="$(cd "$(dirname "$0")" && pwd)"
REPO="${NEMI_ENGINE_DIR:-$(cd "$HERE/../.." && pwd)}"
BR="$REPO/tools/agent_bridge"
[ -f "$BR/run_bridge.py" ] || { echo "Engine checkout not found next to this script. Set NEMI_ENGINE_DIR."; read -r -p "Press Enter to close." _; exit 2; }
HOME_DIR="$HOME/.nemi/agent-bridge"
[ -d "$HOME_DIR" ] || [ ! -d "$HOME/.aiverse/agent-bridge" ] || HOME_DIR="$HOME/.aiverse/agent-bridge"   # a store made before 6.0
HOME_DIR="${NEMI_BRIDGE_HOME:-$HOME_DIR}"
mkdir -p "$HOME_DIR" && chmod 700 "$HOME_DIR"
CONF="$HOME_DIR/launcher.conf"
PROJECT="${1:-}"; [ $# -gt 0 ] && shift
if [ -z "$PROJECT" ] && [ -f "$CONF" ]; then PROJECT="$(sed -n 's/^project=//p' "$CONF" | head -1)"; fi
if [ -z "$PROJECT" ]; then
  echo "Game folder for the MARKUP Debug build (the folder with game.json); drag it here and press Enter:"
  read -r PROJECT; PROJECT="${PROJECT%/}"; PROJECT="${PROJECT//\\ / }"; PROJECT="${PROJECT#\'}"; PROJECT="${PROJECT%\'}"
fi
[ -f "$PROJECT/game.json" ] || { echo "No game.json in that folder."; read -r -p "Press Enter to close." _; exit 2; }
( umask 077; printf 'project=%s\n' "$PROJECT" > "$CONF" )
PY="$(command -v python3 || true)"
[ -n "$PY" ] || { echo "python3 not found (install Python 3.10+)."; read -r -p "Press Enter to close." _; exit 2; }
# MCP SDK for the agent side, in a private venv (first run needs internet; the bridge itself does not).
VENV="$HOME_DIR/venv"
if [ ! -x "$VENV/bin/python" ]; then
  echo "First run: creating the bridge Python environment (MCP SDK) ..."
  "$PY" -m venv "$VENV" && "$VENV/bin/python" -m pip install -q --disable-pip-version-check -r "$BR/requirements.txt" \
    || echo "NOTE: MCP SDK install failed (offline?). The device bridge still works; the agent needs: pip install -r tools/agent_bridge/requirements.txt"
fi
[ -x "$VENV/bin/python" ] && "$VENV/bin/python" -c 'import mcp' 2>/dev/null && PY="$VENV/bin/python"
ARGS=(--home "$HOME_DIR" start --project "$PROJECT" --engine "$REPO" --port "${NEMI_BRIDGE_PORT:-8443}")
[ -n "${NEMI_BRIDGE_WAKE:-}" ] && ARGS+=(--wake "$NEMI_BRIDGE_WAKE")
AWAKE=()
if command -v caffeinate >/dev/null 2>&1; then AWAKE=(caffeinate -i)
elif command -v systemd-inhibit >/dev/null 2>&1; then AWAKE=(systemd-inhibit --what=idle:sleep --why="Nemi Agent Bridge")
else echo "NOTE: keep this computer awake while testing (sleep stops the bridge)."; fi
"${AWAKE[@]+"${AWAKE[@]}"}" "$PY" "$BR/run_bridge.py" "${ARGS[@]}" "$@"
rc=$?
[ -t 0 ] && read -r -p "Bridge ended (rc $rc). Press Enter to close." _
exit $rc
