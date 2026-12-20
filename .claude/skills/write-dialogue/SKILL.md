---
name: write-dialogue
description: Write or rework in-game text for Fallen King (NPC dialogue, signs, cutscenes, trainer lines) in Poryscript so it fits the GBA text box and uses only characters the font supports. Use whenever text is added or edited in a .pory script.
---

# Write in-game dialogue

## Format (Poryscript)

Declare texts with `text` blocks and let Poryscript wrap them with `format()`
(`tools/poryscript/README.md`, "format()"):

```
text <Map>_Text_StevenIntro {
    format("Oh, hello. I didn't expect anyone to find this grove.\p"
           "{PLAYER}, let me tell you its story.")
}
```
(Style of `data/maps/FallenKingGrove/scripts.pory`: no "NAME:" prefix in NPC lines.)

- Line width comes from `tools/poryscript/font_config.json` (`1_latin_rse`, 208 px): with
  `format()`, do not insert `\n` / `\l` by hand.
- `\p` = new text box (wait for A). Use it between ideas, roughly every 2 lines.
- `\N` inside `format()` = forced line break (Poryscript picks `\n` or `\l`).
- No trailing `$` in `.pory` texts: Poryscript adds it.
- Name labels: `<Map>_Text_<Speaker><Purpose>`, PascalCase pieces.

## Characters

Only characters defined in `charmap.txt` exist in the font. French accents used in the
project are available (`é è ê à ç ô œ É …`); check any other special character with
`grep -n "^'<char>'" charmap.txt` before using it.

Placeholders and control codes (from `charmap.txt`), never typed by hand as bytes:
`{PLAYER}`, `{STR_VAR_1}`…`{STR_VAR_3}`, `{COLOR …}`, etc.

## Style

- Names of characters in CAPS as in vanilla (`STEVEN`, `{PLAYER}`), unless the project's
  existing texts do otherwise: check the map's neighbouring scripts.
- Keep the voice consistent with existing Fallen King texts (`data/maps/FallenKingGrove/scripts.pory`).
- Short sentences; a text box holds two lines.
- Text language: match the rest of the game's texts; ask if unsure.

## Verify

Build (`/build-rom`) — Poryscript errors on unknown characters or bad `format()` use. In game,
read every box: no overflow, no cut words, `{PLAYER}` replaced.
