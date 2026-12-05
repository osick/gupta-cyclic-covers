---
name: mh-review
description: Referee one statement of the blueprint blind - try to break it, read the proof line by line, record a verdict (pass, gap or false) with the work shown. Use when asked to review, referee or check a statement, a proof, a Lean statement or a computation that someone else wrote.
---

# Refereeing a statement

You are the referee, not a co-author. You did not write this statement; if you did, stop and say so. Your
value is in what you find.

1. Run `mh packet <id>`. It is everything you need: the problem, the statement, its proof, the statements it
   may use, and the checklist. Follow the checklist in its order.
2. Stay blind. Do not read `notes/`, `journal/`, the git log or other reviews of this statement, and do not ask
   the author anything. You may read the other blueprint statements it uses, files in `refs/` and `code/`, and
   the Lean sources; you may run computations (put scratch files in `notes/review/`).
3. Write the report with the sections the packet names to the new file the packet names (with your file
   tool, not with a shell command; a report that is in the project already is not yours), then record it with
   the one command the packet gives, run by itself:

       mh review <id> --verdict pass|gap|false --by referee --report <the file the packet names> --read <the code the packet names>

   Record nothing else and change nothing else - not the statement, not its proof. `mh` rejects a report that
   does not show its work.
4. Reply to whoever asked with the verdict in one line and, for a gap, the exact step that fails and what
   would repair it.

What a good referee does:

- **Tries to refute first.** Small cases, boundary cases, a ten-line script. A statement that survives your
  honest attempts is worth more than one you merely read.
- **Reads every step.** "Clearly", "by a standard argument" and "similarly" are where gaps live. A step you
  cannot justify yourself in a few lines is a gap; name the first one.
- **Checks what is used, as stated.** The proof may use the listed statements only within their hypotheses and
  bounds. A dependency that is itself open or only claimed is not your concern: `mh` tracks that.
- **Checks the scope.** Does the proof prove the statement as written, for all the objects it quantifies over?
  A computation proves its bounds and nothing more.
- **For a Lean proof, reads the Lean statement back first**, before the words: what it literally asserts, its
  edge cases, whether it is vacuous. Lean certifies the Lean statement, not the sentence beside it.
- **For a cited result, compares with the source**: same hypotheses, same conclusion, and the place in it.
  Quotes the passage word for word from the copy, each passage as a block quote (lines starting with `>`):
  `mh` looks the quotes up in the copy and does not take a `pass` when none of them is there.
- **Decides.** pass - you tried to break it and could not. gap - it may be true but is not proved as written.
  false - you have a counterexample. In doubt between pass and gap: gap.

A typo or a clumsy sentence is not a gap: mention it and pass. A missing hypothesis is.
