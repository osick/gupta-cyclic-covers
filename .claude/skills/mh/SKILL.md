---
name: mh
description: Say where the research stands and what is worth doing next, then do it. Use when the mathematician opens a session without a task, asks "where are we?", "what next?", "status", or asks for anything the `mh` command does (start an unattended run, show the page, verify, sign, export a paper).
---

# Where things stand, and what next

Run `mh status` and read it. Then tell the mathematician, in a few plain sentences:

1. **The goal and how far it is** - the goal statement by its title, and how many statements on the route to it
   are solid.
2. **What needs them** - every open question, put so that they can answer in one line: what is asked, why it
   matters now, what each answer would do. Record their answer with `mh answer <id> "..."`.
3. **What you would do next and why** - the first items of "next". Name each statement by its title and say what
   it claims; never by its id alone.

Then do what they choose. Do not make them run commands: you run them.

| They want | You do |
|---|---|
| a problem set up | the `mh-new` skill |
| a route laid out through statements that exist already | the `mh-work` skill, "When there are many statements and no route" |
| the research to go on now, in this session | the `mh-work` skill |
| it to go on while they are away | `mh run --hours H --usd D` in the background; say what the budget is and that `mh run --stop` ends it |
| to read everything as one page | `mh view` (or `mh view --serve` for a live page) and give them the path or address |
| to read one statement | `mh show <id>`: quote the statement, its status and the reasons |
| a statement checked by another model family | `mh review <id> --via codex` |
| the Lean proofs and computations re-run | `mh verify` (`--all` re-runs everything from scratch) |
| to sign a statement they read | `mh sign <id>` - only when they said so in this session |
| to change the question | they edit PROBLEM.md; then `mh problem accept --reason "..."` - only when they said so |
| a paper | the `mh-paper` skill |

If `mh` is not installed, install it with the line at the end of "How to work here" in `AGENTS.md`, then
go on.

How far a statement is checked - open, claimed, gap, reviewed, verified, refuted - is computed by `mh` from the
checks on record. Never state a status from memory and never call something proved that `mh` does not show as
reviewed or verified.
