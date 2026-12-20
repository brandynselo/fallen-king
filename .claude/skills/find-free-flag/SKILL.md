---
name: find-free-flag
description: Find an unused event flag or var slot (FLAG_UNUSED_* / VAR_UNUSED_*) in Fallen King that no other open branch has already claimed, and propose how to rename it. Use whenever a script, map or feature needs a new flag or var.
argument-hint: "flag|var [NEW_NAME] [purpose]"
---

# Find a free flag or var

Rule (CLAUDE.md §5): reuse existing `*_UNUSED_*` slots; never invent new IDs or shift ranges.

## 1. Decide if a saved slot is really needed

| Need | Use | Saved? |
|---|---|---|
| State that only matters while on the current map | `FLAG_TEMP_1`…`FLAG_TEMP_1F`, `VAR_TEMP_0`…`VAR_TEMP_F` | No, cleared on map change |
| Hide/show an object event permanently | a `FLAG_HIDE_*` style flag (from an unused slot) | Yes |
| Story progress, one-off events | an unused flag (bool) or var (step counter) | Yes |

Prefer temp flags/vars when they suffice: they cost no save space.

## 2. List the candidates on the current branch

```bash
grep -n 'FLAG_UNUSED_0x' include/constants/flags.h | head -20
grep -n 'VAR_UNUSED_0x'  include/constants/vars.h  | head -20
```

Only take slots from the regular event ranges with the `// Unused Flag` / `// Unused Var`
comment. Do not touch the trainer flag range (`TRAINER_FLAGS_START`…`TRAINER_FLAGS_END`), the
system flags, or anything under `#if IS_FRLG` unless the task is about FRLG.

## 3. Exclude slots claimed elsewhere

A slot free on this branch may already be renamed on `dev` or on another open branch:

```bash
git fetch --all --prune
for ref in origin/dev $(git branch -r --no-merged origin/dev | grep -vE 'origin/(main|dev|HEAD)|upstream/'); do
  echo "== $ref"
  git diff HEAD...$ref -- include/constants/flags.h include/constants/vars.h | grep '^-#define .*UNUSED'
done
```
Every `-#define FLAG_UNUSED_0x…` line in that output is a slot taken by that branch: skip it.

Also make sure the slot value is not referenced anywhere as a raw number
(`grep -rn '0x<value>' data/ src/ --include='*.pory' --include='*.inc' --include='*.c'` on the
exact value, then judge the hits).

## 4. Propose the change

Rename in place, keeping alignment and the value, with a comment saying **what sets it**
(project convention):

```c
#define FLAG_SAW_FALLEN_KING_GROVE_STORY    0x20 // Set after STEVEN tells the story of AZ in FallenKingGrove
```

Name in `CAPS_WITH_UNDERSCORES`, prefixed `FLAG_` / `VAR_`, descriptive of the event.
Show the proposed slot and name, then wait for "OK" before editing.

## 5. Report

State the chosen slot, which branches were checked, and remind that this slot must appear in
the **Impact sauvegarde** / **Conflits potentiels** sections of the PR. Using an unused slot
does not break existing saves.
