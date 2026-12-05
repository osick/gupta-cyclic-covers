#!/bin/sh
# Called by the agent program's hooks (see .claude/settings.json). Finds `mh` and hands over to it.
# Never blocks a session: without `mh` it says how to install it and steps aside.
PATH="$HOME/.local/bin:$PATH"
SOURCE="${MH_SOURCE:-git+https://github.com/osick/mathharness@v1.0.0a3}"
if ! command -v mh >/dev/null 2>&1; then
  # In a cloud session nothing is installed yet: install once, quietly. Elsewhere only if MH_AUTO_INSTALL=1.
  if [ "${CLAUDE_CODE_REMOTE:-}" = "true" ] || [ "${MH_AUTO_INSTALL:-}" = "1" ]; then
    (uv tool install -q "$SOURCE" || pipx install -q "$SOURCE" || python3 -m pip install -q --user "$SOURCE") >/dev/null 2>&1
  fi
fi
if ! command -v mh >/dev/null 2>&1; then
  [ "$1" = "session-start" ] && echo "mathharness: the \`mh\` command is not installed. Install it with: uv tool install $SOURCE"
  exit 0
fi
exec mh hook "$@"
