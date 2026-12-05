---
name: mh-work
description: Do research on the problem - choose the statement that matters most, try to refute it, prove it, have the proof checked by a fresh referee, repair what the referee finds, record dead ends. Use when asked to work on the problem, to prove or check a statement, to "go on", or to plan a route to the goal.
---

# Working on the problem

The blueprint is the research: one Markdown file per statement in `blueprint/`, linked into a graph that ends
in the goal. Your work counts when a statement on the route to the goal moves forward - from open to claimed
to reviewed - or when a route is shown to be dead. Nothing else counts: not notes, not the number of lemmas.

## 1. Orient

`mh brief` - the goal, the route, what is next, the dead ends, what the mathematician decided. Read
`PROBLEM.md` once per session. `mh show <id>` shows one statement with its status and why.

## 2. Choose: the crux first

`mh next` lists what can be done on the route, most valuable first:

- **fix** a statement whose proof has a hole a referee found;
- **verify / review** a statement whose proof is written and unchecked - unchecked work is debt, clear it before
  you write more;
- **prove** an open statement.

Among the open statements, work on the **crux**: the one the route stands or falls with. It is usually the
hardest and the least pleasant. Easy lemmas around an open crux are worth nothing if the crux fails, so do not
collect them. If you no longer believe the crux, say so and re-plan (step 6); that is progress too.

A statement that the goal does not rest on is off the route. Write one only when a statement on the route will
use it.

**When the crux is the open problem itself** - a conjecture nobody has proved - that is not a reason to stop
or to hand the session back. It is the job. Do not expect to prove it in one sitting; make it smaller:

- Read "What would count as an answer" in `PROBLEM.md`: the partial results named there are targets.
- Split the crux into sharper statements and put them on the route: a special case or sub-family that might
  yield, an equivalent reformulation that brings other tools in, a reduction to fewer cases, the precise
  obstruction that stops the known methods (stated and proved, not just mentioned).
- Find what is known (an `mh-scout` agent), and cite it as statements the route can use.
- Attack the most promising piece with several provers in parallel, and record what each failure teaches.

A session that ends with one new reviewed statement on the route, or one approach shown dead with the reason,
has done its work. A session that ends with only a question or a note has not.

## 3. Refute before you prove

Before any proof attempt, spend minutes, not hours, trying to break the statement: the smallest cases, the
degenerate ones, a quick script in `code/` with exact arithmetic. Check `mh brief` and `mh search <words>` for a
dead end that already killed the idea, and `refs/` for a known result that settles it.

- It broke: keep the statement, let a referee confirm the counterexample (verdict `false`), record
  `mh log --dead-end "..." --why "..."`, and re-plan.
- It survived: now it is worth a proof.

## 4. Prove

Explore freely in `notes/` and `code/`; nothing there is checked. For a hard statement, run two to four
attempts in parallel, each a fresh `mh-prover` agent with a *different* named strategy, and take the best; an
attempt that failed for a reason worth knowing becomes a dead end in the journal.

Then write the result into the statement's file:

```markdown
---
kind: lemma                 # definition · lemma · proposition · theorem · corollary · conjecture · computation · cited
title: Eigenvalues of the path
uses: [adjacency-matrix]    # optional: every [[link]] in statement and proof counts as well
---
The path $P_n$ has the eigenvalues $2\cos(\pi j/(n+1))$ for $j = 1, \dots, n$.

## Proof
By [[chebyshev-recurrence]], … every step justified, in full sentences.

## Notes
What it does not show, why it matters. Not covered by a review.
```

- The text before the first `## ` heading is the statement: complete, every hypothesis and quantifier explicit,
  every object defined or linked. A reader sees it without the proof.
- `## Proof` is the proof. A plan is not a proof: call that section `## Plan`, and the statement stays open.
- Cite another statement as `[[its-id]]`. What you use must be in the blueprint: add the missing lemma as its
  own statement (open, if you cannot prove it now) rather than hiding it in a sentence.
- A **computation** (`kind: computation`) names the command that re-runs it (`check: python3 code/x.py`) and its
  `bounds:` - exactly what was enumerated. It proves that and nothing more; a statement about all n needs a
  proof. `mh verify <id>` runs it.
- A result **from the literature** is `kind: cited` with its `source` in full - author, title, where
  published, year, and the theorem or page. Cite only what you have read. Put the paper, or your exact
  excerpt of it, in `refs/` and name that file in the header (`ref: refs/mordell-1969-ch30.md`): the referee
  compares the statement with that copy, and the comparison is void if the copy is replaced. A citation
  carries nothing until it is compared (`mh-referee`, as for a proof) or the mathematician signs it. A source
  you cannot get is a question for them: `mh ask`, naming it in full.
- Never write a status. `mh` computes it.

`mh check` must pass.

## 5. Have it checked, and repair

A proof you wrote is *claimed*. It becomes *reviewed* only when someone who did not write it tried to break it
and could not.

1. If the statement has a Lean proof or a computation, run `mh verify <id>` first.
2. Start a fresh `mh-referee` agent and give it **only the id** - not your reasoning, not your confidence.
   Several statements: one referee each, started together in one message, in the foreground.
   If your program has no subagents, or a referee reports that it could not run `mh`, use
   `mh review <id> --via claude` instead: it starts a fresh blind referee and records what it finds.
   `mh review <id> --via codex` asks another model family, which is worth it for the crux and the goal.
3. Read the verdict with `mh show <id>`:
   - **pass**: reviewed. Go on.
   - **gap**: the referee named the step. Repair the proof - or, if the gap is real mathematics, split off
     the missing piece as its own open statement and link it. Then a *new* referee reviews the new text.
     After three rounds without a pass, stop: leave it as it is, `mh log` what is missing, and take other work.
   - **false**: the statement is refuted. Do not rescue it by quietly weakening it: write the weaker
     statement as a new file if it is still useful, record the dead end, re-plan.

Do not argue with a referee in the record, and never edit anything under `checks/`.

Lean is for what deserves it - the crux, the goal, a long case analysis - not for everything: the `mh-lean`
skill.

## 6. Plan and re-plan the route

When the goal has no route, or the route's crux is dead:

- Look for the known results first (start an `mh-scout` agent on the literature; cite what it finds).
- Write the goal's proof *modulo* three to seven precise open statements - each one small enough to attack,
  sharp enough to be false - and link them. Say in the goal's `## Notes` which is the crux and why you believe
  it.
- Spend a few minutes trying to kill each new statement (step 3) before investing in any.
- Prefer a route that reduces the problem to *one* hard statement over one that spreads it over many.

**When there are many statements and no route** - existing work was brought into the project, or lemmas
were collected for a long stretch - the job is to find the route in what exists, not to prove more:

1. Read `PROBLEM.md` and list the statements (`mh status --all`; `mh show <id>` for the ones that matter).
   Group them by what they are for; most will turn out to be side results.
2. If the goal is too broad to plan in one piece, propose intermediate goals to the mathematician - the
   concrete targets the work has actually been aiming at - as statements of their own, and ask which to
   pursue first. Several goals may be listed in `mh.toml`.
3. Write the plan of the chosen goal: which existing statements it rests on (link them), and which
   statements are missing between them and the goal (write those as open statements). Name the crux.
4. Show the mathematician `mh status`: what is solid on the route, what is only claimed, what is open, and how
   much lies off the route. Leave the side results where they are; do not delete them.

## 7. Leave a trail

- `mh log "what was learned"` for a finding worth a line; `mh log --dead-end "what" --why "why" --reopen-if
  "what would change it"` for every approach that failed.
- Commit after each statement that moved, with a message that says what moved.
- Only the mathematician can settle it - a choice of direction, a paper you cannot get, whether a weaker goal
  is acceptable? `mh ask "the question" --context "why it matters, and what each answer would do"`; in a live
  session, simply ask them. Then go on with other work.

## Talking to the mathematician

Everything they read stands on its own. Name a statement by its title and say what it claims, never by its id
alone. Cite a source in full with the place in it. Say plainly what is proved, what is only claimed, and what
failed; the status words are `mh`'s, not yours. Mathematics is welcome; process talk is not.

## What the code holds you to

- `PROBLEM.md` is frozen; only the mathematician changes it.
- A status is computed from the checks on record; a check counts only for the exact text it read. Change a
  proof, or the statement of something it uses, and its review is void.
- A statement is solid only when everything it uses is solid.
- A computation proves its bounds, nothing more.
- A Lean proof counts only without `sorry` and extra axioms, and only when a referee compared the Lean
  statement with the words.
- An unattended run stops when its budget is spent.
