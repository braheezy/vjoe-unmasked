"""VM-local batch baselines for isolated worktrees.

The baseline is read-only to workers. Each checkout gets independent copies,
never writable hardlinks. Canonical integration refreshes changed files under
the source lock. Compiler/split inputs retain the existing shared build layout.
"""
from pathlib import Path
import shutil
import subprocess
import tempfile
import threading
import uuid

from harness.source_lock import SourceLock


def worktree_lock(root):
    # Separate Git worktree bookkeeping from canonical source mutations.
    from harness.source_lock import _guard, _locks
    path = root.resolve() / "build/GVJE08/harness/worktrees.lock"
    with _guard:
        return _locks.setdefault(str(path), SourceLock(path))


def share_inputs(root, workspace):
    build = root / "build"
    destination = workspace / "build"
    if build.exists() and not destination.exists():
        destination.mkdir()
        for child in build.iterdir():
            (destination / child.name).symlink_to(child, target_is_directory=child.is_dir())
    for name in ("out", "Viewtiful-Joe.iso"):
        source, target = root / name, workspace / name
        if source.exists() and not target.exists():
            target.symlink_to(source, target_is_directory=source.is_dir())


class WorkspaceCache:
    def __init__(self, root):
        self.root = root
        directory = root / "build/GVJE08/harness/baselines"
        directory.mkdir(parents=True, exist_ok=True)
        self.directory = Path(tempfile.mkdtemp(prefix="batch-", dir=directory))
        self.tree = self.directory / "tree"
        self.lock = threading.RLock()
        self.head = None
        self.dirty = False
        self.overlays = {}

    def prepare(self):
        """Caller holds the source lock. Capture staged, unstaged and untracked inputs."""
        with self.lock:
            if self.head is not None and not self.dirty:
                return
            head = subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=self.root).decode().strip()
            # Prior generations stay immutable until all batch workers finish.
            # A checkout can copy locally without holding the source/cache lock.
            tree = self.directory / ("tree-" + uuid.uuid4().hex)
            names = subprocess.check_output(
                ["git", "ls-files", "-z", "--cached", "--others", "--exclude-standard"], cwd=self.root)
            tree.mkdir()
            for raw in sorted(set(names.split(b"\0"))):
                if not raw:
                    continue
                name = raw.decode()
                path = Path(name)
                # Generated region inventories are not matching inputs. Reports,
                # probe sources and compiler receipts remain available.
                if path.parts[:2] == ("research", "regions") and "artifacts" in path.parts:
                    continue
                if path.parts[0] in {"build", "scratch", "out", "commit-plans", ".git"}:
                    continue
                source, target = self.root / name, tree / name
                if source.is_file() or source.is_symlink():
                    target.parent.mkdir(parents=True, exist_ok=True)
                    shutil.copy2(source, target, follow_symlinks=False)
            self.tree = tree
            self.head = head
            self.overlays = {}
            self.dirty = False

    def refresh(self, names):
        """Caller holds the source lock, after canonical verification."""
        with self.lock:
            if self.head is not None:
                for name in names:
                    source = self.root / name
                    if source.is_symlink():
                        self.overlays[name] = ("link", source.readlink(), None)
                    elif source.is_file():
                        self.overlays[name] = ("file", source.read_bytes(), source.stat().st_mode & 0o777)
                    else:
                        self.overlays[name] = ("deleted", None, None)

    def invalidate(self):
        with self.lock:
            self.dirty = True

    def create(self, row):
        workspace = Path(row["worktree_path"])
        workspace.parent.mkdir(parents=True, exist_ok=True)
        with self.lock:
            if self.head is None:
                raise RuntimeError("Batch baseline was not prepared under the source lock")
            head, tree, overlays = self.head, self.tree, dict(self.overlays)
        with worktree_lock(self.root):
            subprocess.run(["git", "worktree", "add", "--detach", "--no-checkout", str(workspace), head],
                           cwd=self.root, check=True, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE)
            subprocess.run(["git", "read-tree", head], cwd=workspace, check=True)
        shutil.copytree(tree, workspace, dirs_exist_ok=True, symlinks=True)
        for name, (kind, contents, mode) in overlays.items():
            target = workspace / name
            target.unlink(missing_ok=True)
            if kind == "deleted":
                continue
            target.parent.mkdir(parents=True, exist_ok=True)
            if kind == "link":
                target.symlink_to(contents)
            else:
                target.write_bytes(contents)
                target.chmod(mode)
        share_inputs(self.root, workspace)
        return workspace

    def close(self):
        shutil.rmtree(self.directory, ignore_errors=True)
