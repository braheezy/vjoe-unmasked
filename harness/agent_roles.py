"""Use the same project role definitions in Codex subagents and factory sessions."""
from __future__ import annotations

import json
from pathlib import Path


def load_role(root: Path, name: str) -> dict:
    path = root / ".codex/agents" / f"{name}.toml"
    if not path.is_file():
        return {}
    # The guest runs Python 3.11. Keep dashboard imports compatible with older
    # host Python versions; roles are loaded only by guest agent execution.
    import tomllib
    role = tomllib.loads(path.read_text())
    for key in ("name", "description", "developer_instructions"):
        if not isinstance(role.get(key), str) or not role[key].strip():
            raise ValueError(f"{path}: {key} must be a nonempty string")
    if role["name"] != name:
        raise ValueError(f"{path}: role name must be {name}")
    return role


def role_arguments(root: Path, name: str, model: str | None = None) -> list[str]:
    role = load_role(root, name)
    # The harness owns concurrency and budget admission. Nested agent sessions
    # would escape those slot limits. Interactive use can still spawn these roles.
    arguments = ["-c", "agents.enabled=false"]
    selected = model or role.get("model")
    if selected:
        arguments.extend(["--model", selected])
    for key in ("model_reasoning_effort", "developer_instructions"):
        if key in role:
            arguments.extend(["-c", f"{key}={json.dumps(role[key])}"])
    arguments.extend(["-c", 'approval_policy="never"'])
    return arguments
