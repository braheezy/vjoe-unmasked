# LAN factory runners

Run extra matching slots on another machine without moving or stopping the Lima
factory. The existing coordinator owns reservations, attempt history, reviews,
source integration and final verification. A runner pulls a frozen project
snapshot plus the selected function's history, works in its own Linux checkout,
and returns source, scratch experiments and journal findings for independent
read-only review on the Lima coordinator.

Machine capacity is independent of batch scope and budgets. New dashboard batches
use online machines automatically. Under **Worker machines**, set concurrency
once for Lima and each enrolled runner; changes are read while an automatic
batch is running. Zero pauses new assignments on that machine while active
attempts finish. Machines joining later contribute their available capacity.
Automatic dashboard batches admit matching independently of an older batch's
coordinator lock. A shared machine-slot ledger prevents double booking across
batches. Each batch uses a private attempt ledger and atomic canonical function
reservations, preserving its scope, attempt budget and usage floor. Reviewed
results acquire the coordinator/source locks only for serial integration and
full original-DOL verification. Existing legacy processes retain their scheduler
code; new sessions respect the legacy batch's declared Lima capacity.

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

The image includes Codex 0.171.0, Python, Ninja, PowerPC binutils, the existing
dtk/wibo/compiler pins, and the project's installed decomp-permuter revision.
Compiler profiles still come from the delivered project, not a separate runner
configuration. Game input and authentication are never baked into the image.

## Use it

Reload the dashboard control server after installing this version; independent
factory processes keep running. Under **Worker machines**, set each machine's
concurrent-function limit. Then queue a batch with its source scope, attempt
budget, and optional weekly remaining floor. There is no remote-worker field on
the batch. For example, Lima 2 and desktop 8 provide up to ten matching slots.
Offline or paused machines contribute no new capacity. Status shows occupied
slots for each machine; newly connected machines join an automatic batch.

Legacy single-coordinator command inside the VM (uses live machine limits but holds its batch lock):

```sh
python3 harness/decompctl.py factory --shared-workers --max-tasks 32
```

The dashboard's automatic session is `harness.batch_session`; normal CLI
coordinators still serialize their full factory lifecycle. CLI `--workers N`
still sets a local count when `--shared-workers` is omitted.
Remote capacity is automatic by default (`--remote-workers -1`); an explicit
`--remote-workers 0` disables it, and a positive value is a legacy remote cap.
`--shared-workers` uses the dashboard's live machine settings instead. All
machine limits are admission limits: lowering them does not cancel active jobs.
The coordinator has an overall safety ceiling of 256 simultaneous matching slots;
each enrolled runner permits 0–32. Reviewer/integration limits remain separate.

The attempt budget covers local and remote matching together. Read-only reviews run on the Lima coordinator. Docker workers do not need
nested sandbox privileges; compatibility handling defers reviewer calls from old
snapshots without starting another agent. Each job receives a private compiler
copy under a short physical path, and a bootstrap compile probe must produce a
real object before any matching agent starts. Each agent launch/retry goes through the coordinator's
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
- Runners report disk headroom before accepting jobs. Hourly bounded cleanup
  removes generated checkouts, extracted input packages and input archives only
  for acknowledged jobs older than 24 hours with an intact, hash-verified result
  archive. Results, outputs, logs and interrupted/unacknowledged jobs remain.
  Keep the deployed runner image updated to receive these protections.
- Full source/history snapshots and private split builds favor independence over
  minimal transfer/startup time. The compiler downloads are cached. The broker
  sends repository history, so enroll only machines trusted with this repository.
- Remote roles currently cover normal matching; reviews run on Lima. Dedicated passes,
  SDK imports, region research and blocker specialists remain on the coordinator.
- Commit exports are explicitly requested, not automatically enabled for batches.
  Exporting can finish while later matching runs, but import still requires the
  original base and exact source state; new changes can require a fresh export.

The desktop deployment has verified ChatGPT login and authenticated broker connectivity.
An end-to-end remote function attempt should pass before allocating a large budget.
