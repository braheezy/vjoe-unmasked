# LAN factory runners

Run extra matching slots on another machine without moving or stopping the Lima
factory. The existing coordinator owns reservations, attempt history, reviews,
source integration and final verification. A runner pulls a frozen project
snapshot plus the selected function's history, works in its own Linux checkout,
and returns source, scratch experiments, a review and journal findings.

Remote slots default to **zero**. Existing batches keep their original settings
and process code. Enable this for a subsequent batch after setup.

## First setup

On the current Mac, from the project root:

```sh
python3 tools/factory_runner.py prepare
```

This copies the private original DOL and enrollment token into ignored
`runner-local/`. It does not touch Git or restart any factory process.

Keep these two commands running in separate terminals on the Mac:

```sh
python3 tools/factory_runner.py serve
# Replace this example with the Mac's LAN IP.
python3 tools/factory_runner.py tunnel --bind 192.168.1.10
```

The broker listens on VM loopback port 8766. The SSH forward makes it reachable
on the chosen Mac interface. This HTTP endpoint is for your trusted LAN; use the
broker's `--cert`/`--key` options or a TLS proxy for an untrusted network. Do not
publish the enrollment token or expose this endpoint to the public Internet.

On the second machine:

1. Install Docker Engine/Desktop with Compose. Native x86-64 Linux is the intended
   fast path; the image is `linux/amd64`. ARM hosts need Docker's x86 emulation.
2. Copy the updated project tooling to that machine, or clone it after committing
   these changes. A matching Git checkout is not needed for each batch: the broker
   supplies the current source snapshot, including uncommitted project changes.
3. Copy `runner-local/runner.token` and `runner-local/inputs/main.dol` privately
   into those same paths beside the copied project's `runner/` directory.
4. Configure a unique runner name and the coordinator's reachable address:

```sh
cp runner/.env.example runner/.env
# Edit FACTORY_COORDINATOR, RUNNER_NAME and RUNNER_SLOTS in runner/.env.
cd runner
docker compose build
docker compose run --rm runner codex login --device-auth
docker compose up -d runner
docker compose logs -f runner
```

No Docker account login or OpenAI API key is part of this setup. Codex uses your
ChatGPT login in a persistent named volume. If your account requires it, enable
device-code authentication before login. Keep the second machine's login volume
private. Local and remote agents consume the same subscription allowance.

The image includes Codex 0.164.0, Python, Ninja, PowerPC binutils, the existing
dtk/wibo/compiler pins, and the project's installed decomp-permuter revision.
Compiler profiles still come from the delivered project, not a separate runner
configuration. Game input and authentication are never baked into the image.

## Use it

After the current batch finishes, reload/restart the dashboard server to load
the new controls. Under **Run the factory → Other machines**, set **Extra remote
workers**, then start a new batch. For example: 2 VM workers + 2 remote workers
allows four concurrent matching jobs. Offline machines simply contribute no new
capacity. Status shows each runner's occupied slots and whether it is online.

Equivalent coordinator command inside the VM:

```sh
python3 harness/decompctl.py factory --workers 2 --remote-workers 2 --max-tasks 32
```

The attempt budget covers local and remote matching together. Remote reviews run
in the assigned remote slot. Each agent launch/retry goes through the coordinator's
shared rate-limit and weekly-budget gate; active work may finish after admission
stops. The canonical integrator recompiles returned matches using its normal
checks. Remote workers cannot claim tasks directly or integrate canonical source.

Inspect the broker without starting a batch:

```sh
python3 tools/factory_runner.py status
```

## Optional commits made on the second machine

The default remains uncommitted source integration in your existing checkout.
For a verified commit export, enable the separate integration service:

```sh
cd runner
docker compose --profile commits up -d committer
```

Once the coordinator is idle, request an export from the Mac with your Git
identity (name/email are sufficient; no GitHub/SSH credentials are needed):

```sh
python3 tools/factory_runner.py export \
  --author-name 'Your Name' --author-email 'you@example.com'
```

This first version exports **new, reviewed function replacements only**. Commit
tooling/research edits and journal additions with the existing commit-plan skill
first. An export refuses unrelated dirty files, staged changes, new source units,
renames, missing review evidence or modifications to existing manifest entries.

The integration container independently reconstructs the reviewed source patches
on the committed base, checks every replacement and the full original DOL
checksum, then commits in its **own clone** with you as author and committer.
It produces one short aggregate commit per export and a Git bundle. No push,
host Git write, agent attribution, or shared host `.git` mount is involved.

When status shows that commit job as `returned`, collect and preview it:

```sh
python3 tools/factory_runner.py collect --job JOB_ID
./tools/apply-factory-results.sh runner-local/exports/JOB_ID
# You execute this while source integrations and other Git operations are idle:
./tools/apply-factory-results.sh runner-local/exports/JOB_ID --execute
```

The import requires the recorded base and exact verified contents. It can either
fast-forward a clean checkout or adopt the commit when your shared working tree
already contains exactly those edits. It refuses divergent history or other
changes, preserves the user as author/committer, and is resumable after exact
partial staging or a completed import. It never pushes or deletes index locks.
Agents must not execute the import script on the host.

## Persistence and boundaries

- Only trusted machines should enroll. The container runs Codex in bypass mode
  as a non-root user; it has no Docker socket, host checkout or host Git credentials.
- `/state` retains independent checkouts, logs, compiler cache and result archives.
  `/codex` retains login. `docker compose down` preserves these named volumes;
  `down -v` destroys them. Leave volumes intact for interruption recovery.
- Heartbeats maintain a 3-minute lease. A disconnected/stopped runner preserves
  its files; expired results cannot overwrite a newer reservation. Completed
  uploads tolerate duplicate delivery. A coordinator restart fences old jobs.
- A restart during an attempt does not silently spend another attempt. The
  interrupted workspace stays in `/state/jobs/JOB_ID/`; inspect its `job.log` and
  scratch before manually retrying the task. Ordinary completed blocked attempts
  return their candidates and experiments to the canonical history.
- Results and workspaces are retained rather than automatically pruned in this
  initial version. Monitor disk usage on both machines; remove delivered jobs only
  after their evidence/export is safely collected.
- Full source/history snapshots and private split builds favor independence over
  minimal transfer/startup time. The compiler downloads are cached. The broker
  sends repository history, so enroll only machines trusted with this repository.
- Remote roles currently cover normal matching plus its review. Dedicated passes,
  SDK imports, region research and blocker specialists remain on the coordinator.
- Commit exports are explicitly requested, not automatically enabled for batches.
  Exporting can finish while later matching runs, but import still requires the
  original base and exact source state; new changes can require a fresh export.

This implementation has not yet been exercised on a second machine. The first
deployment should use a one-attempt batch before allocating a larger budget.
