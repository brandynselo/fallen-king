---
name: add-trainer
description: Add a new trainer to Fallen King (constant, party in trainers.party, overworld NPC and battle script) following the expansion's conventions. Use when the user wants a new trainer battle, rival fight, gym leader or boss.
argument-hint: "<TRAINER_NAME> [map]"
---

# Add a trainer

Read before starting:
- the header comment of `src/data/trainers.party` (all trainer and Pokémon fields, Showdown
  format) — it is compiled by `tools/trainerproc` at build time;
- `docs/tutorials/how_to_trainer_front_pic.md` / `how_to_trainer_back_pic.md` if new
  graphics are needed, `how_to_trainer_party_pool.md` for random party pools,
  `how_to_dynamic_trainer_script.md` for scripted variants.

First ask: **is a new trainer really needed?** Editing an existing, unused vanilla trainer
keeps IDs and save flags unchanged.

## 1. Constant — watch the save impact

`include/constants/opponents.h`:
```c
#define TRAINER_MAY_PLACEHOLDER             854
// NOTE: … only space for 9 additional trainers before trainer flag space overflows
#define TRAINERS_COUNT_EMERALD     855
#define MAX_TRAINERS_COUNT_EMERALD 864
```
- Add `#define TRAINER_<NAME> <TRAINERS_COUNT_EMERALD>` after the last trainer and increment
  `TRAINERS_COUNT_EMERALD`.
- Each trainer uses a "defeated" flag in `TRAINER_FLAGS_START…TRAINER_FLAGS_END`
  (`include/constants/flags.h`). While `TRAINERS_COUNT_EMERALD ≤ MAX_TRAINERS_COUNT_EMERALD`
  (currently 9 free slots) saves are unaffected.
- **Raising `MAX_TRAINERS_COUNT_EMERALD` shifts flags and costs save space: it breaks
  existing saves. Stop and ask** (CLAUDE.md §5) before doing it.
- Trainer IDs are a classic hidden conflict between branches: run `/check-conflicts`.

## 2. Party — `src/data/trainers.party`

Append a block (blank line between trainer and each Pokémon):
```
=== TRAINER_<NAME> ===
Name: <NAME IN GAME>
Class: <Existing Class>
Pic: <Existing Pic>
Gender: Male
Music: <Existing Music>
Double Battle: No
AI: Basic Trainer

Species @ Item
Level: 12
Ability: …
- Move 1
- Move 2
```
Use only classes, pics, music and AI flags that already exist (check the existing entries and
`include/constants/battle_ai.h`); do not invent names.

## 3. Overworld NPC and script

- Place the object event with Porymap: trainer type `TRAINER_TYPE_NORMAL`, sight range, a
  `LOCALID_*` name.
- In the map's `scripts.pory` (convert with `/convert-to-pory` if needed):
  ```
  script <Map>_EventScript_<Name> {
      trainerbattle_single(TRAINER_<NAME>, <Map>_Text_<Name>Intro, <Map>_Text_<Name>Defeat)
      msgbox(<Map>_Text_<Name>PostBattle, MSGBOX_AUTOCLOSE)
  }
  ```
  Macro signature (`asm/macros/event.inc`): `trainerbattle_single trainer, intro_text, lose_text, event_script=NULL, music=TRUE`.
- Write texts with `/write-dialogue`.

## 4. Verify

`/build-rom` (trainerproc errors point to the `.party` line). In game: walk into sight range,
fight, check that the trainer does not re-battle after the win.
