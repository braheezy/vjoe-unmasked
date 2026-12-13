# Cleaning up a completed checkout

There are two different build directories. On the host, `build/` can contain a
legacy queue, old tools and the Lima configuration. In the VM, `/work/build` is a
mount of `/var/lib/vjoe/build`. The shared Git directory records paths from inside
the VM. **Never prune worktrees from the host.** An apparently missing directory
can still hold a valid checkout in the guest.

## Preview and retire generated data

Stop new factory submissions and let all work finish. Check both file counts
and disk usage. A volume can run out of inodes with many gigabytes free.

```sh
task coverage
task decomp-status
task vm-exec -- df -hi /work/build
task vm-exec -- df -h /work/build
task vm-exec -- git worktree list
task vm-cleanup
```

The last command previews the groups below. It uses the primary VM and the
factory locks. It refuses an incomplete queue, active submissions, queued or
leased runner jobs and unfinished dashboard runs. An installation with no
factory queue has no reason to run it. The VM needs GNU tar, cmp and zstd.
Previewing runner jobs reads and hashes the transport files, which can take
several minutes.

| Group | Retired after verification | Preserved |
| --- | --- | --- |
| `baselines` | Old batch snapshots under the factory baselines directory | Worker patches and attempt records |
| `permuter` | Generated search sessions | Source and configured tools |
| `jobs` | Expanded result directories and matching transport inputs for acknowledged match jobs | Original verified result archives, job metadata, runner databases and all unacknowledged jobs |

To apply a selection, name the groups explicitly. For example, after reviewing
the preview, run `task vm-cleanup -- baselines permuter --apply`. The tool
writes private archives under `local-archives/cleanup-*/`, recomputes a sorted
tar stream and compares it to the decompressed archive before removal. An
error leaves the affected group for inspection. Earlier groups can already
have completed. Accepted transport inputs are disposable and are checked
against the broker's hash before removal. The input archive itself is not
copied into the backup.

## Worktrees and audit records

Review worktrees separately. Verify the full path, detached commit, lock state,
owner and saved result for each checkout. Include untracked and ignored files,
working changes and any staged changes in the backup. Preserve detached commits
that are unreachable from the main branch. Keep the worktree, coordinator and
source locks for inventory changes. Check for running processes and refuse
changed snapshots. Use Git's worktree management in the guest. Recheck the
registrations there after removal.

Keep the live SQLite databases and back them up with SQLite's backup API.
Keep review decisions, attempt receipts, base blobs, patches, current
checkpoints and dashboard summaries. Preserve the pinned Wind Waker fallback
under `scratch/tww-sdk-comparison/upstream` and the runner donor snapshots
under `scratch/donor-snapshots`. Do not use blanket Git cleanup on this project.
Ignored paths also contain the ISO, extracted game, local enrollments, exports
and uncommitted experiments.

## Restore an archive

Archives can contain game data, private review material and local paths.
Keep them private. Use a new empty directory and inspect the listing before
extracting. The following example runs in a directory containing a verified
`baselines.tar.zst` and its checksum.

```sh
sha256sum -c baselines.tar.sha256
tar --zstd -tf baselines.tar.zst | head
mkdir recovered
tar --zstd -xf baselines.tar.zst -C recovered
```

On macOS use `shasum -a 256 -c` and `zstd -dc baselines.tar.zst | tar -tf -`.
The path lists and receipts describe the original locations. Review any
absolute symlinks and nested Git metadata before using restored files. Never
unpack over the live checkout. A partial file is not a verified archive.

After cleanup rerun `task coverage` and `task vm-build`. See
[build verification](building.md) for a complete rebuild.
