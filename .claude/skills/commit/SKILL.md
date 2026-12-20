---
name: commit
description: Create an atomic Conventional Commit in the Fallen King repo after checking that no generated file, Poryscript-generated .inc, or fake file-mode change is staged. Use whenever changes are ready to be committed.
disable-model-invocation: true
argument-hint: "[optional commit description]"
---

# Commit

Run all Git commands from WSL, inside `fallen-king/`.

## 1. Check the branch

```bash
git branch --show-current
```
If it is `main` or `dev`, **stop**: committing there is forbidden. Propose `/start-task`.

## 2. Review what changed

```bash
git status --short
git diff --stat
```

Reject (never stage) and report:

| Kind | Examples |
|---|---|
| Build output | `build/`, `*.gba`, `*.elf`, `*.map`, `*.sav` |
| Converted assets | `*.4bpp`, `*.8bpp`, `*.1bpp`, `*.gbapal`, `*.lz`, `*.rl`, `*.bin` produced from a PNG/PAL |
| Poryscript output | any `X.inc` that has a sibling `X.pory` (`ls "${f%.inc}.pory"`) |
| Tool binaries | `tools/poryscript/poryscript` |
| Fake mode changes | `old mode 100644 / new mode 100755` with no content diff (`git diff --summary`) |
| Porymap noise | `data/layouts/layouts.json`, `src/data/heal_locations.json`, `src/data/region_map/region_map_sections.json` changed by a Porymap save without being part of the task — see `/porymap-cleanup` |

Never delete `pokeemerald.sav`.

## 3. Keep it atomic

One concern per commit. If the changes mix concerns (e.g. a map and an unrelated config
tweak), propose splitting them and stage file by file (`git add <path>`; no `git add -A`,
no `git add .`). Interactive staging (`git add -p`) is not available: split by file, or ask
the user.

## 4. Write the message

```
<type>(<scope>): <imperative description, lowercase>

<optional body: the why, wrapped at 72 columns>

Co-Authored-By: Claude <noreply@anthropic.com>
```

- Types: `feat`, `fix`, `refactor`, `docs`, `test`, `chore`, `style`, `perf`, `build`, `ci`.
- Usual scopes: `map`, `script`, `battle`, `gfx`, `sound`, `config`, `build`, `trainer`, `text`.
- Use the attribution line given by the current session instructions, if any, instead of the
  generic one above.

## 5. Verify, then commit

```bash
git diff --staged --stat
git diff --staged --summary   # must show no mode changes
git commit -F - <<'EOF'
...
EOF
git log --oneline -1
```

Do **not** push. Pushing always needs the user's explicit approval (CLAUDE.md §6).
