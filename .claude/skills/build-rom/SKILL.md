---
name: build-rom
description: Build the Fallen King ROM (and run the test suite when C code changed), then report the real results and the first actionable errors. Use after any change to code, scripts, maps, data or assets, and before committing or opening a PR.
allowed-tools: Bash(make:*), Bash(git diff:*), Bash(git status:*), Bash(nproc), Bash(tail:*), Bash(grep:*)
---

# Build and test

Run from WSL, inside `fallen-king/`.

## 1. Build the ROM

```bash
make -j$(nproc) 2>&1 | tail -n 40
```
Output: `pokeemerald.gba`. Variants if asked: `make debug`, `make release` (LTO).

## 2. Run the tests if C changed

C changed = anything in `src/`, `include/`, `test/`, or data compiled as C
(`src/data/**`, including `trainers.party`):
```bash
git diff --name-only origin/dev...HEAD; git status --short
make check -j$(nproc) 2>&1 | tail -n 40
```
The test runner is headless. A test failing on `dev` too is pre-existing: check before
blaming the branch (say so, do not assume).

## 3. Read errors

Find the **first** error, not the last line:
```bash
make -j$(nproc) 2>&1 | grep -nE 'error|Error|undefined reference' | head
```
Common sources:
- `poryscript` → a `.pory` file (line/column given). Fix the `.pory`, never the generated `.inc`.
- `trainerproc` → `src/data/trainers.party` line.
- `undefined reference` / unknown symbol in `.inc` → a label renamed or a constant not defined.
- `mapjson` → `map.json` / `map_groups.json` / `layouts.json` (Porymap data).
- Missing tool binary (`tools/poryscript/poryscript`…) → see `INSTALL.md`; do not download or
  update tools without approval.

Do not run `make clean` (it deletes tools and generated assets) unless the user asks;
`make tidy` only removes objects.

## 4. Report

- Build: success / failure (+ first error with file:line and the likely cause)
- Tests: passed / failed / skipped counts as printed, or "not run (no C change)"
- Only real results, never assumed ones. Never delete `pokeemerald.sav`.
