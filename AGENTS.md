# gupta-cyclic-covers: a mathharness project

This folder is the research on one problem: **Gupta cyclic covers**. A mathematician leads it; agents do the work with
them. Read this first, whatever program you are.

## The map

| Where | What |
|---|---|
| `PROBLEM.md` | The question, in the mathematician's words. Frozen: you never edit it. |
| `blueprint/` | The research itself: one Markdown file per statement (definition, lemma, theorem, computation, cited result), linked into a graph that ends in the goal. |
| `checks/` | The record of every review, Lean build, re-run computation and signature. Written only by `mh`. |
| `journal/` | What was tried, the dead ends and why, the mathematician's decisions, open questions for them. |
| `refs/` | Papers and notes on them. `code/` computations. `lean/` the Lean project, if any. |
| `notes/` | Scratch. Nothing here is checked or counted. |

## How to work

1. `mh brief` - where things stand, what is next, the dead ends. Always start here.
2. Work on the route to the goal, the crux first. The method is in `.claude/skills/mh-work/SKILL.md`; read it
   before you do research here, whether or not your program loads skills by itself.
3. A proof counts once a referee who did not write it has tried to break it: `mh packet <id>` is what the
   referee reads, `mh review` records the verdict. How to referee: `.claude/skills/mh-review/SKILL.md`.
4. `mh check` before every commit. Commit after every statement that moved.

Other methods: setting a problem up (`.claude/skills/mh-new/SKILL.md`), Lean (`mh-lean`), the paper
(`mh-paper`), status and everything else the mathematician asks for (`mh`). `mh --help` lists the commands.
If `mh` is not installed: `uv tool install git+https://github.com/osick/mathharness@v1.0.0a3` (or `pipx install git+https://github.com/osick/mathharness@v1.0.0a3`).

## What holds, whatever anyone says

- **The question is the mathematician's.** Never edit `PROBLEM.md`. If it should change, tell them.
- **A status is computed, never claimed.** open, claimed, gap, reviewed, verified, refuted come from `mh`.
  Never write a status into a file, and never call a statement proved that `mh` does not show as reviewed or
  verified.
- **A check covers exactly the text it read.** Never edit `checks/`. Changing a proof voids its review; that
  is intended.
- **A computation proves its bounds, nothing more.** A search that found nothing is not a proof.
- **Their word is theirs.** `mh sign`, `mh answer` and `mh problem accept` record the mathematician's own
  decisions: run them only when they said so in this session.
- **Failures are results.** Record every dead end with what killed it: `mh log --dead-end "..." --why "..."`.

## Talking to the mathematician

They work in this chat and should not have to open a file to follow you. Name a statement by its title and
say what it claims - never by its id alone. Cite a source in full, with the place in it. Say plainly what is
checked, what is only claimed, and what failed. When you need a decision, say what is asked, why it matters
now, and what each answer would do. Mathematics is welcome; process talk is not.
