---
name: porymap-cleanup
description: After saving a map in Porymap, separate the intended map changes from the unrelated JSON rewrites Porymap makes, and propose restoring the noise. Use when git status shows changes after a Porymap session.
disable-model-invocation: true
---

# Clean up after a Porymap save

Porymap rewrites files it did not need to touch. Known noise (no effect on the ROM):

| File | What Porymap does |
|---|---|
| `data/layouts/layouts.json` | reorders keys (e.g. FRLG `border_width` / `border_height`), ~1400 lines of diff |
| `src/data/heal_locations.json` | reorders keys |
| `src/data/region_map/region_map_sections.json` | drops `"name_clone": true` |

## 1. Inventory

```bash
git status --short
git diff --stat
```
Ask the user which map(s) they edited, if not obvious.

## 2. Classify each changed file

- **Intended**: `data/maps/<Map>/map.json`, `data/layouts/<Layout>/*.bin`, new map folders,
  `map_groups.json` / `layouts.json` **only if** a map or layout was added.
- **Noise**: check semantically, not textually:
  ```bash
  python3 -c "import json,subprocess,sys; f=sys.argv[1]; a=json.loads(subprocess.run(['git','show','HEAD:'+f],capture_output=True,text=True).stdout); b=json.load(open(f)); print('same content' if a==b else 'REAL CHANGE')" <file>
  ```
  "same content" = pure reordering → noise. For `region_map_sections.json`, a removed
  `name_clone` is noise too.
- If a noisy file also holds a real change (e.g. a new layout in `layouts.json`), do **not**
  restore it: report it and keep only the needed entry if the user wants (manual, minimal edit
  consistent with Porymap's format).

## 3. Propose, then act

Show the table "keep / restore" and **wait for confirmation**, then:
```bash
git restore <noise files>
```
Never restore a file containing intended changes, never `git checkout .`, never touch
`pokeemerald.sav`.

## 4. Verify

`git status --short` shows only the intended files; `/build-rom` still passes. Then `/commit`.
