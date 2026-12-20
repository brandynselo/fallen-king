---
name: check-conflicts
description: Read-only pre-PR check that the current Fallen King branch merges cleanly into dev and does not collide with other open branches (Git conflicts, plus hidden ones on flags, vars, map IDs, trainers, Porymap data, configs and save structures). Use before pushing a branch or opening a pull request.
allowed-tools: Bash(git fetch:*), Bash(git branch:*), Bash(git merge-tree:*), Bash(git diff:*), Bash(git log:*), Bash(git show:*), Bash(git rev-parse:*), Bash(grep:*)
---

# Check conflicts before a PR

This procedure is **read-only**: it never checks out, merges into, or modifies any branch.
Run it from WSL, inside `fallen-king/`. Requires Git ≥ 2.38 (`merge-tree --write-tree`).

## 1. Refresh

```bash
git fetch --all --prune
git branch --show-current
```
If the fetch fails to authenticate, point `SSH_AUTH_SOCK` at the user's SSH agent socket.

## 2. List the open branches

```bash
git branch -r --no-merged origin/dev | grep -vE 'origin/(main|dev|HEAD)|upstream/'
```
Exclude the current branch's own remote copy.

## 3. Simulate the merges

```bash
git merge-tree --write-tree --name-only --no-messages origin/dev HEAD; echo "exit=$?"
git merge-tree --write-tree --name-only --no-messages origin/<branch> HEAD; echo "exit=$?"
```
Exit `0` = clean; `1` = conflicts. The first output line is a tree id; the following lines
are the conflicting files.

## 4. Look for conflicts Git cannot see

```bash
git diff --name-only origin/dev...HEAD
git diff --name-only origin/dev...origin/<branch>
```

For every pair of branches, check:

- **Constants**: both branches claim the same flag or var. Compare the added lines:
  ```bash
  git diff origin/dev...HEAD -- include/constants/flags.h include/constants/vars.h | grep '^+#define'
  ```
  Same check for `include/constants/opponents.h` (trainer IDs), `include/constants/items.h`,
  `include/constants/species.h`, `include/constants/moves.h`, and new `LOCALID_*` names. Two branches renaming the same `FLAG_UNUSED_0x…` / `VAR_UNUSED_0x…`
  slot is a silent bug even when Git merges cleanly.
- **Porymap data**: `data/maps/map_groups.json`, `data/layouts/layouts.json`, connections in
  `map.json` (a map connected from both sides), the same `data/maps/<Map>/map.json`.
- **Shared files**: `include/config/*.h`, `Makefile`, `*_rules.mk`, save structures
  (`include/global.h`: `SaveBlock1/2/3`), `data/event_scripts.s`.
- **Scripts**: the same `scripts.pory` / `scripts.inc` edited on both sides, or one branch
  converting a map to `.pory` while another edits its `.inc`.

## 5. Report

| Branch | Git conflict | Conflicting files | Risks (constants, maps, save, config) |
|--------|--------------|-------------------|---------------------------------------|

Then a recommendation: merge order, reassigning a flag, coordinating with the other branch's
author, etc. Say what was verified and what is only suspected.

## 6. Next step

- No conflict → ask the user for approval to push, then use `/write-pr`.
- Conflict with `dev` → propose `git merge origin/dev` **in the current branch** (never a
  rebase) and wait for "OK".
- Conflict with another branch → never touch that branch; report it and ask.

The result goes into the **Conflits potentiels** section of the PR.
