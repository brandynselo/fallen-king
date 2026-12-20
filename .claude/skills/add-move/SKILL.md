---
name: add-move
description: Guide the addition of a new custom move (and if needed a new move effect) to Fallen King by following the expansion's tutorial, with a battle test. Use when the user wants to create a new attack or change how a move works.
argument-hint: "<MOVE_NAME>"
---

# Add a move

The authoritative guide is `docs/tutorials/how_to_new_move.md`. Read its "Key files" section
before starting; the battle engine moves fast between expansion versions.

## 0. Scope with the user first

- Can an **existing effect** do the job (e.g. a stronger `EFFECT_HIT` with a secondary
  effect)? That only needs data. A **new effect** touches battle C code and requires a test.
- Animation: reuse an existing one unless the user provides one.
- Should it be behind a config in `include/config/battle.h`? Optional behaviour goes behind a
  config (CLAUDE.md §5).

## 1. Constant

`include/constants/moves.h`, at the place marked:
```c
    MOVES_COUNT_GEN9,

    // Add any custom moves here, not further down!

    MOVES_COUNT = MOVES_COUNT_GEN9,
```
Add `MOVE_<NAME>,` under the comment and change `MOVES_COUNT = MOVES_COUNT_GEN9,` to a plain
`MOVES_COUNT,` (tutorial example). A move placed after `MOVES_COUNT` that is not a Z/Max move
gets a generic battle message instead of its name. Never insert in the vanilla ranges: move
IDs are stored in saves (Pokémon movesets).

## 2. Data

Entry in `src/data/moves_info.h` (name, description, power, type, accuracy, PP, target,
priority, category, flags, additional effects, animation). Follow the tutorial for every
field rather than copying a neighbour blindly.

## 3. New effect (only if needed)

Files listed by the tutorial: `include/constants/battle_move_effects.h`,
`src/data/battle_move_effects.h`, battle scripts, `src/battle_util.c`, etc. Keep the change
minimal and isolated.

## 4. Test (required when C changes)

Add a test in `test/battle/move_effect/` modelled on an existing one
(`docs/tutorials/how_to_testing_system.md`), then:
```bash
make check -j$(nproc)
```
Report real results (pass/fail counts).

## 5. Distribution

Teach it via learnsets / TM / tutor (`docs/tutorials/teachable_learnsets.md`) as the user
decides. In game: use it in battle, check text, animation, damage and PP.
