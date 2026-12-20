---
name: save-impact
description: Assess whether the current Fallen King branch breaks existing save files (SaveBlock structures, flag/var ranges, trainer, species, move or item IDs). Use before committing C or constant changes, and when filling the "Impact sauvegarde" section of a PR.
allowed-tools: Bash(git diff:*), Bash(git log:*), Bash(git fetch:*), Bash(grep:*)
---

# Save impact check

Read-only. Any change that breaks saves must be **reported explicitly and approved by the user
before implementation** (CLAUDE.md §5). Never delete or overwrite `pokeemerald.sav`.

## 1. Collect the diff

```bash
git diff --stat origin/dev...HEAD
```

## 2. Check each risk

| Area | Where | Breaks saves when… |
|---|---|---|
| Save structures | `include/global.h`: `struct SaveBlock1`, `SaveBlock2`, `SaveBlock3`; also any struct embedded in them (`struct Pokemon`, `BoxPokemon`, `Pokedex`, bag pockets…) | a field is added, removed, resized or reordered |
| Save sizing | `include/save.h`, `src/save.c`, sector layout | anything changes |
| Flags / vars | `include/constants/flags.h`, `vars.h` | a range start/size moves, or an **used** flag/var is renumbered. Renaming an `*_UNUSED_*` slot is safe |
| Trainers | `include/constants/opponents.h` | `MAX_TRAINERS_COUNT_*` changes (shifts trainer flags), or existing IDs are renumbered. Appending within `MAX_TRAINERS_COUNT` is safe |
| Species / moves / items / abilities | `include/constants/species.h`, `moves.h`, `items.h`, `abilities.h` | IDs before the custom insertion points are inserted/removed (shifts stored IDs) |
| Maps | `data/maps/map_groups.json` | maps are inserted in the middle of a group (shifts map numbers stored for warps / respawn) — appending is safe |
| Configs | `include/config/*.h` | options that change saved data layout (e.g. options enabling extra save fields): read the comment of each changed option |

Useful commands:
```bash
git diff origin/dev...HEAD -- include/global.h include/save.h src/save.c
git diff origin/dev...HEAD -- include/constants/ | grep -E '^[-+]#define|^[-+]\s+[A-Z_]+(,| =)'
git diff origin/dev...HEAD -- data/maps/map_groups.json
git diff origin/dev...HEAD -- include/config/
```

If the build has run, `make` also produces `pokeemerald.map`: comparing the sizes of
`gSaveBlock1Ptr`-related structs is possible but optional; say if it was not done.

## 3. Report

Answer in this form (copied into the PR's **Impact sauvegarde**):

- **Verdict**: none / compatible additions only / **breaks existing saves**
- **Details**: the slots used (e.g. `FLAG_UNUSED_0x021 → FLAG_…`), structures touched
- **Verified vs assumed**: what was checked, what was not

If saves break: stop, explain why, and propose an alternative (unused slot, existing
padding, config switch) before going further.
