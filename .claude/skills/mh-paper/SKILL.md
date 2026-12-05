---
name: mh-paper
description: Write the research up as a paper or a draft in LaTeX from the blueprint - the frame around the exported statements, for a mathematician new to the work. Use when asked for a write-up, a draft, a preprint, a report or a paper.
---

# From the blueprint to a paper

1. `mh paper` writes `paper/main.tex` and `paper/statements.tex`: every statement in the order of the
   argument, as a theorem environment with its proof, with a footnote saying how far it is checked. Add
   `--solid-only` for a version that contains only what is checked. `paper/statements.tex` is regenerated
   every time; never edit it.
2. You write the frame in `paper/main.tex`: the introduction (the question, why it matters, what is new, what
   is known - with real citations), the overview of the argument (which statement is the heart, how the pieces
   fit), and the discussion (what stays open, what failed and why - the dead ends in the journal are worth a
   section).
3. Rules:
   - Add no mathematics that is not in the blueprint. A new lemma goes into the blueprint first.
   - Say of each main result how far it is checked, in the words `mh` uses: reviewed, verified in Lean,
     re-run computation. Never "proved" for something that is only claimed.
   - A reader who has never seen this project understands every sentence: no ids, no file names, no process.
   - Disclose the use of AI agents and what checked their work.
4. Compile if TeX is installed (`latexmk -pdf paper/main.tex` or `tectonic`), and fix what it reports.
