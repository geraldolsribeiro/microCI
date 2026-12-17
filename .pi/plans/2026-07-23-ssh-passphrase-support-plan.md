---
title: "Support passphrase-protected SSH keys via ssh-agent"
status: draft
created: "2026-07-23T20:05:39.881Z"
updated: "2026-07-23T20:07:43.375Z"
type: feature
---

## Goal
Allow microCI to work with passphrase-protected SSH keys instead of rejecting them outright.

## Context
Issue #30 currently fails when the detected SSH private key is encrypted. The current behavior exits early with a message asking the user to use an unprotected key.

## Phase 1: Confirm target behavior
- Decide the supported workflow:
  - prompt the user for the passphrase on the host
  - unlock the key with `ssh-agent`
  - forward the agent into the docker container
- Keep private keys out of the container filesystem.

## Phase 2: Implementation

- Detect when the available SSH key is passphrase-protected.
- In interactive mode, prompt the user for the passphrase.
- Auto-start `ssh-agent` if no agent is running.
- Add the unlocked key to the agent.
- Forward the agent socket into the docker container only for steps that explicitly request SSH.
- Ensure `SSH_AUTH_SOCK` is available inside the container for those steps.
- Keep the existing unencrypted-key path working unchanged.

## Phase 3: Safety and UX
- Fail gracefully if `ssh-agent` is unavailable.
- Provide clear messages when the user cancels or enters a wrong passphrase.
- Avoid storing decrypted key material on disk.
- Consider limiting support to interactive mode only.

## Phase 4: Tests
- Add a runtime test for the protected-key path.
- Add a test for the unprotected-key path to ensure no regression.
- Add a negative test for missing `ssh-agent` or cancelled prompt if feasible.

## Verification
- Run the new SSH runtime tests.
- Run the relevant existing runtime suite for SSH/fetch/git steps.
- Manually validate with a real encrypted key and a repo that needs SSH access.

## Open questions
- Should this work only in interactive terminal mode?
- Should microCI auto-start `ssh-agent`, or only reuse an existing agent?
- Should the agent be forwarded only for steps that request SSH?