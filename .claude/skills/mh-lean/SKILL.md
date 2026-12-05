---
name: mh-lean
description: Formalize a blueprint statement in Lean 4 and have the harness verify it (builds, no sorry, standard axioms only). Use when asked to formalize, to prove something in Lean, or to machine-check a statement.
---

# A statement in Lean

Lean is for what deserves it: the goal, the crux, a long case analysis nobody will read. Formalize a statement
only after its proof in words is reviewed, unless the mathematician asks otherwise.

1. **The project.** Lean lives in `lean/` (`mh.toml` can name another folder). If there is none, create one with
   `lake init` (add Mathlib only if needed: it is a long first build) and say so. Check `mh doctor` for `lake`.
2. **State it first.** Write the Lean statement so that it says exactly what the words say: same quantifiers,
   same hypotheses. Watch the traps: subtraction on ℕ truncates, `x / 0 = 0`, an empty index type, a hypothesis
   that can never hold makes the theorem vacuous. Put the statement in the file its name suggests
   (`Lattice.Path.eigenvalues` in `lean/Lattice/Path.lean`).
3. **Prove it.** No `sorry`, no new `axiom`, no `native_decide` unless the mathematician accepted it. Build
   with `lake build <Module>` as you go.

   Proving by rebuilding after every edit is slow. Use what the session has:
   - **Lean language-server tools** (the `lean-lsp-mcp` server): the goal at a position, diagnostics without
     a full build, several tactics tried at once, search in Mathlib by name or by statement. Use them at every
     step; state the goal before you try to close it.
   - **A Lean skill pack**, if one is installed (for example `lean4-skills`): follow its workflow for
     repairing a proof and for working down `sorry`s.
   - Neither? Search Mathlib before proving anything standard (`grep` in `.lake/packages/mathlib`, or the
     online search), keep lemmas small, and build one module at a time. Tell the mathematician once that the
     language-server tools would make this several times faster.

   These tools help you write the proof. They decide nothing: `mh verify` does.
4. **Link it.** Add `lean: Full.Declaration.Name` to the statement's header (a list for several). Every
   definition of your own that the Lean statement mentions needs its own blueprint statement of kind
   `definition` with its `lean:` name, linked (`[[id]]`) from each statement that uses it: `mh verify` then
   records what the Lean definition says next to the statement, and the referee compares both with the words.
   A Lean definition without a blueprint statement is one nobody has compared.
5. **Verify.** `mh verify <id>` builds the module, prints the axioms and records what Lean actually checked.
   A failure tells you why.
6. **Have the statement compared.** A fresh `mh-referee` reviews the statement again: the packet now shows the
   Lean statement, and the referee reads it back against the words. Only then does `mh` show the statement as
   *verified (Lean)*.

If the formalization shows that the statement in words was wrong or imprecise, fix the words - that is the
formalization doing its job - and the review starts again for the new text.

If you cannot finish: leave the Lean file without `sorry` up to where it holds, remove the `lean:` line from
the header again, and `mh log` what is missing.
