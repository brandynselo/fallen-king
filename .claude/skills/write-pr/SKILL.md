---
name: write-pr
description: Draft the pull request description for a Fallen King branch targeting dev, using the project's mandatory sections (Contexte, Changements, Impact sauvegarde, Conflits potentiels, Comment tester, Checklist). Use when a branch is ready for review.
---

# Write a pull request

Target: **always `dev`**, on `origin` (`brandynselo/fallen-king`). Never `main`, never
`upstream` (rh-hideout forbids AI-assisted contributions).

## Before writing

1. The branch must have passed `/check-conflicts`. If not, run it first.
2. Gather facts, do not guess:
   ```bash
   git log --oneline origin/dev..HEAD
   git diff --stat origin/dev...HEAD
   ```
3. Build results must be real: if `make` (and `make check` when C changed) was not run on the
   last commit, say so or run `/build-rom`.

## Template (in French, the team's language)

```markdown
## Contexte
Why this change: the goal, the ticket (#N) if any.

## Changements
- One bullet per meaningful change, grouped by area (map, script, battle, config…).

## Impact sauvegarde
"Aucun" or the exact change (SaveBlock fields, flags/vars newly used, MAX_TRAINERS_COUNT…)
and whether existing saves still load. See /save-impact.

## Conflits potentiels
The /check-conflicts table and recommendation.

## Comment tester (en jeu)
Step-by-step: start from which save or warp, where to go, what to do, what to expect.

## Checklist
- [ ] Branche issue de `dev`, commits Conventional Commits
- [ ] `make` passe (et `make check` si code C modifié)
- [ ] Aucun fichier généré, faux positif de mode ou `.inc` issu d'un `.pory` committé
- [ ] Impact sauvegarde évalué
- [ ] Conflits vérifiés avec `dev` et les branches en cours
```

End the description with the attribution line required by the current session instructions.

## Publishing

- Pushing needs the user's explicit approval each time.
- Create the PR with `gh pr create --base dev --head <branch> --title "<conventional title>" --body-file <file>`
  only after approval. Never merge it: integration is done by a human.
