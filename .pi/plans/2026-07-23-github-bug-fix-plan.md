---
title: "GitHub bug triage and fix plan"
status: in_progress
created: "2026-07-23T19:10:54.476Z"
updated: "2026-12-07T20:20:55.908Z"
type: fix
---

---
title: "GitHub bug triage and fix plan"
status: in_progress
created: "2026-07-23T19:10:54.476Z"
updated: "2026-12-08"
type: fix
---

## Context
Fetched open GitHub issues labeled `bug` from `geraldolsribeiro/microCI`.

Status check (2026-12-08):
- **#53 Error reading .env file — CLOSED.** `LoadEnvironmentFromEnvFile` is now tolerant (skips blanks/comments/lines without `=`). Done.
- **#31 Failure detected but pipeline continues — CLOSED.** Done.
- **#30 Failure when ssh public key is password protected — OPEN.** No ssh-agent/passphrase implementation exists yet; tracked in its own plan (`2026-07-23-ssh-passphrase-support-plan.md`).
- **#61 Provide alternative image for binami git — OPEN.** `bitnamilegacy/git:latest` is still the hardcoded default at `src/FetchPluginStepParser.cpp:47`.

## Remaining work

### #61 Bitnami git image deprecation
- Replace `bitnamilegacy/git:latest` with a maintained image/tag or configurable image default.
- Update docs and test snapshots that hardcode the old image.
- Consider centralizing default image selection to avoid future drift.

### #30 password-protected SSH key
- See `2026-07-23-ssh-passphrase-support-plan.md` for the full implementation plan.

## Verification
- Run the runtime suite for affected plugins after each fix.
- No hardcoded deprecated docker image remains in default paths.