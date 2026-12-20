---
name: start-task
description: Start a new Fallen King task on a fresh branch created from an up-to-date dev, with the project's branch naming convention. Use when beginning any new feature, fix, map, script or chore.
disable-model-invocation: true
argument-hint: "<type>/<short-description>  e.g. feature/42-route-1"
---

# Start a task

Goal: every piece of work starts from an up-to-date `dev`, on its own branch.

## Steps

1. Restate the task in one sentence.
2. Check the working tree in `fallen-king/` (run Git from WSL):
   ```bash
   git status --short
   ```
   If there are uncommitted changes, **stop** and ask the user what to do with them
   (commit on their current branch, stash, or leave). Never discard them.
3. Pick the branch name: `<type>/<kebab-case-description>`, with the ticket number if one
   exists (`feature/42-route-1`).
   Types: `feature`, `fix`, `refactor`, `docs`, `chore`, `test`.
   If `$ARGUMENTS` is given, validate it against this format; otherwise propose a name and
   wait for confirmation.
4. Create the branch from an up-to-date `dev`:
   ```bash
   git checkout dev && git pull
   git checkout -b <type>/<description>
   ```
   If `git pull` fails to authenticate, point `SSH_AUTH_SOCK` at the user's SSH agent socket
   (ask the user if unknown).
5. Check that the name is not already taken on the remote:
   `git branch -r --list 'origin/<type>/<description>'`.
6. Present the plan for the task (files touched, approach, impact on saves / constants / maps,
   risks) and **wait for "OK"** before modifying anything (CLAUDE.md §4).

## Never

- Commit or push on `main` or `dev`.
- Branch from anything other than an up-to-date `dev` (except `chore/sync-upstream-*`,
  which also starts from `dev` and then runs `git merge upstream/master`).
