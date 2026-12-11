"""Recover an interrupted dashboard run while holding the inherited recovery lock."""
from pathlib import Path
import sys

from harness.dashboard import recover_interrupted


if __name__ == "__main__":
    recover_interrupted(Path.cwd(), Path(sys.argv[1]))
