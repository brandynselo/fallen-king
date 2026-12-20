---
name: add-pokemon
description: Guide the addition of a new custom species (fakemon or regional form) to Fallen King by following the expansion's tutorial. Use when the user wants to add a new Pokémon, form or evolution.
argument-hint: "<SPECIES_NAME>"
---

# Add a Pokémon

The authoritative guide is `docs/tutorials/how_to_new_pokemon.md` (expansion 1.7.x onward).
Read the relevant section before each step instead of relying on memory: species data
structures change between expansion versions.

## 0. Scope with the user first

- New species, or a form of an existing one (regional / mega / cosmetic)? Forms follow
  different paths in the tutorial.
- Do the graphics exist? (front, back, icon, footprint, overworld sprite if
  `OW_POKEMON_OBJECT_EVENTS`, palettes normal + shiny). Assets are the user's: never
  fabricate or download them.
- Cry: reuse an existing one unless a sound file is provided.

## 1. Data (tutorial "The Data")

1. Constant: in `include/constants/species.h`, between `SPECIES_CUSTOM_START` and
   `SPECIES_CUSTOM_END` ("Add any custom species between here and SPECIES_CUSTOM_END").
   Never insert inside the vanilla range: it renumbers species and breaks saves.
2. `SpeciesInfo` entry (base stats, types, abilities, egg groups, name, cry, Pokédex entry…)
   as the tutorial describes, in the appropriate `src/data/pokemon/species_info/*.h` file.
3. Learnsets (level-up, TM/tutor, egg moves) — see also `docs/tutorials/teachable_learnsets.md`.
4. Evolutions, if any.

## 2. Graphics (tutorial "The Graphics")

Add the PNGs/palettes under `graphics/pokemon/<name>/` and declare them as the tutorial says.
Only commit source files (`.png`, `.pal`), never converted ones (`.4bpp`, `.gbapal`, `.lz`).

## 3. Save impact

A species added at the end of the custom range does not change existing saves. Changing the
order or count of existing species does: stop and ask.

## 4. Verify

`/build-rom` then `make check` (C data changed). In game: obtain it (debug menu or a temporary
script that is **not** committed), check summary screen, Pokédex, battle sprites, cry,
icon and evolution.
