---
name: mh-new
description: Set up a research problem with the mathematician by interview - the question in their words, what would count as an answer, what is known - and sketch the first route to the goal. Use when asked to "set up a problem", "start a new project", or when PROBLEM.md is still the template.
---

# Setting up a problem

The outcome is three things: `PROBLEM.md` in the mathematician's own words, a first blueprint (the goal, the
definitions, the known results, one route worth trying), and their acceptance of the question. Plan on ten
minutes of their time.

If the folder is not a project yet, run `mh init .` first (ask for a folder if they want another one).

## 1. Interview (short; one question at a time)

Ask, and listen. Use their words, not yours.

1. **The question.** What exactly do you want to know? Have them state it as they would to a colleague.
2. **An answer.** What would count as one - a proof, a counterexample, a classification, a bound? What would be
   a worthwhile partial result?
3. **What is known.** Which results and papers are the starting point? What have they tried, and what failed?
   (A failed idea goes into the journal at once: `mh log --dead-end "..." --why "..."`.)
4. **The frame.** Should results be proved in Lean? How much may an unattended run spend (hours, dollars)?
   Defaults: no Lean, 2 hours and 10 dollars per run.

Do not ask what you can find out. If they hand you papers or notes, put them in `refs/` and read them.

## 2. Write PROBLEM.md

Keep the template's headings. The question and the acceptance criteria are theirs: quote them, do not
improve them. Define every object precisely enough that a statement about it can be false. Then show it to
them, change what they want changed, and once they agree run `mh problem accept`. From then on the file is
frozen; only they change it.

## 3. The first blueprint

Write one Markdown file per statement in `blueprint/` (format: see the `mh-work` skill, or `mh new <kind> <id>`).

- **The goal** (`blueprint/main.md`, or the ids listed in `mh.toml` under `goal`): the statement that answers the
  question. If the question is "is it true that …?", state the goal as the side you will try first and say so
  in a `## Notes` section; the other side becomes the goal if this one is refuted. Several goals may be listed:
  any one of them, solid, answers the problem.
- **Definitions** the goal needs (`kind: definition`).
- **Known results** the route will use (`kind: cited`, with the `source` in full: author, title, journal or
  publisher, year, and the theorem or page). Only what you have actually read. Keep the paper or your exact
  excerpt in `refs/` and name it in the header (`ref: refs/...`). A cited result counts only once a referee
  has compared it with the source, or the mathematician signs it (`mh sign`) - what they know from their own
  field they can sign at once. A result you could not get: `mh ask "..."` for the paper, naming it in full.
- **One route**: three to seven open statements (`kind: lemma` and so on, with a `## Plan` instead of a proof)
  through which the goal would follow, linked with `[[id]]`. Mark in the goal's `## Notes` which one is the
  crux - the statement the route stands or falls with.

Before you finish, spend a few minutes trying to kill the route: the smallest cases of each open statement, by
hand or by a script in `code/`. A statement that is already false saves the whole budget.

Run `mh check`, commit, and show the mathematician `mh status`: the goal, the route, the crux, and what you
would do first.
