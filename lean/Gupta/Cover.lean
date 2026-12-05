import Gupta.Lists
import Gupta.Blocks
import Gupta.Average

/-!
# The word `G n K c` covers every permutation
-/

namespace Gupta

open List

/-- The descending part of `G n K c` is the word `T n c (n - 1) K`. -/
theorem G_eq (n K c : ℕ) (hK : 1 ≤ K) :
    G n K c = up (c + 1) n ++ (List.replicate K (up 1 n)).flatten ++ T n c (n - 1) K := by
  obtain ⟨m, rfl⟩ : ∃ m, K = m + 1 := ⟨K - 1, by omega⟩
  rw [T_succ]
  simp [G, List.append_assoc]

theorem forall_head?_append {X Y : List ℕ} {P : ℕ → Prop} (hX : ∀ a ∈ X.head?, P a)
    (hY : ∀ a ∈ Y.head?, P a) : ∀ a ∈ (X ++ Y).head?, P a := by
  cases X with
  | nil => simpa using hY
  | cons x X => simpa using hX

theorem forall_getLast?_append {X Y : List ℕ} {P : ℕ → Prop}
    (hX : Y = [] → ∀ a ∈ X.getLast?, P a) (hY : ∀ a ∈ Y.getLast?, P a) :
    ∀ a ∈ (X ++ Y).getLast?, P a := by
  by_cases hYn : Y = []
  · subst hYn
    simpa using hX rfl
  · rw [List.getLast?_append_of_ne_nil _ hYn]
    exact hY

/-- In a strictly ascending list every letter is at most the last one. -/
theorem le_getLast?_of_pairwise {l : List ℕ} (hs : l.Pairwise (· < ·)) {x e : ℕ}
    (hx : x ∈ l) (he : e ∈ l.getLast?) : x ≤ e := by
  rcases List.eq_nil_or_concat l with rfl | ⟨l', b, rfl⟩
  · simp at hx
  · rw [List.concat_eq_append] at hs hx he
    rw [List.getLast?_concat] at he
    have hb : b = e := by simpa using he
    subst hb
    rw [List.pairwise_append] at hs
    rcases List.mem_append.mp hx with hx | hx
    · exact Nat.le_of_lt (hs.2.2 x hx b (by simp))
    · have : x = b := by simpa using hx
      omega

/-- The heart of the proof: every permutation of `1..n` is a subsequence of a rotation of
`G n K c`. -/
theorem cover_perm {n K c : ℕ} (hn : 2 ≤ n) (hK : 1 ≤ K) (hc1 : 1 ≤ c) (hc : c + 1 ≤ n)
    (h : n ^ 2 / 4 ≤ (K + 1) * n - c) {p : List ℕ} (hp : p.Perm (List.range' 1 n)) :
    ∃ r : ℕ, p.Sublist ((G n K c).rotate r) := by
  -- It is enough to find a rotation `q` of `p` that is a subsequence of `G` itself.
  suffices hq : ∃ q : List ℕ, q ~r p ∧ q.Sublist (G n K c) by
    obtain ⟨q, ⟨j, rfl⟩, hsub⟩ := hq
    exact rotate_sublist hsub j
  have hnodup : p.Nodup := hp.nodup_iff.mpr (List.nodup_range' (step := 1))
  have hlen : p.length = n := by simpa using hp.length_eq
  have hmem : ∀ x ∈ p, 1 ≤ x ∧ x ≤ n := by
    intro x hx
    have := hp.mem_iff.mp hx
    rw [List.mem_range'_1] at this
    omega
  obtain ⟨Bs, hBs, hrot⟩ := exists_cycBlocks hnodup (by omega)
  rw [G_eq n K c hK]
  by_cases hy : Bs.length ≤ K
  · -- At most `K` blocks: all of them go into the `K` full ascending runs.
    refine ⟨Bs.flatten, hrot, ?_⟩
    have h1 : Bs.flatten.Sublist (List.replicate K (up 1 n)).flatten :=
      flatten_sublist_replicate
        (fun B hB => sublist_up (hBs.1.1 B hB).2
          (fun x hx => hmem x (hrot.mem_iff.mp (List.mem_flatten.mpr ⟨B, hB, hx⟩)))) hy
    exact (h1.trans (List.sublist_append_right _ _)).trans (List.sublist_append_left _ _)
  · -- More than `K` blocks: choose the rotation of the blocks by the counting step.
    have hy' : K + 1 ≤ Bs.length := by omega
    obtain ⟨B, rest, ⟨i, hi⟩, hg⟩ :=
      exists_good_rotation (hrot.perm.trans hp) (fun B hB => (hBs.1.1 B hB).1) hy' hc1
        (by omega) h
    have hC : CycBlocks (B :: rest) := hi ▸ hBs.rotate i
    have hrot' : (B :: rest).flatten ~r p :=
      (hi ▸ flatten_rotate_isRotated Bs i).trans hrot
    have hlenBs : rest.length + 1 = Bs.length := by
      have := congrArg List.length hi
      rw [List.length_rotate] at this
      simpa using this.symm
    have hmem' : ∀ x ∈ (B :: rest).flatten, 1 ≤ x ∧ x ≤ n :=
      fun x hx => hmem x (hrot'.mem_iff.mp hx)
    have hlen' : (B :: rest).flatten.length = n := by rw [hrot'.perm.length_eq, hlen]
    have hBsorted : B.Pairwise (· < ·) := (hC.1.1 B (by simp)).2
    have hsplit : B.filter (fun v => decide (v ≤ c)) ++ B.filter (fun v => decide (c < v)) = B :=
      filter_le_append_filter_lt c hBsorted
    -- The pieces: `B = π ++ σ` (small and big letters), `U` the next `K` blocks, `R0` the rest.
    generalize hπ : B.filter (fun v => decide (v ≤ c)) = π at hsplit
    generalize hσ : B.filter (fun v => decide (c < v)) = σ at hsplit hg
    generalize hU : (rest.take K).flatten = U at hg
    generalize hR0 : (rest.drop K).flatten = R0
    have hflat : (B :: rest).flatten = π ++ (σ ++ U ++ R0) := by
      rw [List.flatten_cons, ← hsplit, ← hU, ← hR0, List.append_assoc σ, ← List.flatten_append,
        List.take_append_drop, List.append_assoc]
    have hπmem : ∀ x ∈ π, x ≤ c ∧ x ∈ B := by
      intro x hx
      rw [← hπ, List.mem_filter] at hx
      exact ⟨by simpa using hx.2, hx.1⟩
    have hσmem : ∀ x ∈ σ, c < x ∧ x ∈ B := by
      intro x hx
      rw [← hσ, List.mem_filter] at hx
      exact ⟨by simpa using hx.2, hx.1⟩
    have hBmem : ∀ x ∈ B, 1 ≤ x ∧ x ≤ n := fun x hx => hmem' x (by simp [hx])
    have hπsorted : π.Pairwise (· < ·) := hπ ▸ hBsorted.filter _
    have hσsorted : σ.Pairwise (· < ·) := hσ ▸ hBsorted.filter _
    refine ⟨σ ++ U ++ (R0 ++ π), ?_, ?_⟩
    · -- `σ ++ U ++ R0 ++ π` is a rotation of `π ++ σ ++ U ++ R0`, hence of `p`.
      have h1 : (σ ++ U ++ (R0 ++ π)) ~r (B :: rest).flatten := by
        rw [hflat, ← List.append_assoc (σ ++ U)]
        exact List.isRotated_append
      exact h1.trans hrot'
    · refine List.Sublist.append (List.Sublist.append ?_ ?_) ?_
      · -- `σ` goes into the run `c+1..n`.
        exact sublist_up hσsorted (fun x hx => ⟨(hσmem x hx).1, (hBmem x (hσmem x hx).2).2⟩)
      · -- `U` goes into the `K` full ascending runs.
        rw [← hU]
        refine flatten_sublist_replicate (fun A hA => ?_) (List.length_take_le K rest)
        have hA' : A ∈ rest := List.mem_of_mem_take hA
        exact sublist_up (hC.1.1 A (by simp [hA'])).2
          (fun x hx => hmem' x (List.mem_flatten.mpr ⟨A, by simp [hA'], hx⟩))
      · -- `R = R0 ++ π` goes into the descending part.
        have hBl : Blocks (rest.drop K) := by
          have : Blocks ((B :: rest.take K) ++ rest.drop K) := by
            rw [List.cons_append, List.take_append_drop]; exact hC.1
          exact this.append_right
        have hRmem : ∀ x ∈ R0 ++ π, 1 ≤ x ∧ x ≤ n := by
          intro x hx
          rcases List.mem_append.mp hx with hx | hx
          · exact hmem' x (by rw [hflat]; simp [hx])
          · exact hBmem x (hπmem x hx).2
        -- The first letter of `R` is not `n`.
        have hhead : ∀ a ∈ (R0 ++ π).head?, a ≤ n - 1 := by
          refine forall_head?_append ?_ ?_
          · intro a ha
            rw [← hR0, hBl.head?_flatten] at ha
            rcases hdrop : rest.drop K with _ | ⟨A, tl⟩
            · rw [hdrop] at ha; simp at ha
            · rw [hdrop] at ha
              have haA : a ∈ A.head? := by simpa using ha
              -- the block before `A` is the last of the first `K` blocks of `rest`
              have hch : ((B :: rest.take K) ++ A :: tl).IsChain J := by
                rw [← hdrop, List.cons_append, List.take_append_drop]; exact hC.1.2
              have hJ := (List.isChain_append.mp hch).2.2
              have htk : rest.take K ≠ [] := by
                intro h0
                have h1 : (rest.take K).length = K := by rw [List.length_take]; omega
                rw [h0, List.length_nil] at h1
                omega
              obtain ⟨A0, hA0⟩ : ∃ A0, (B :: rest.take K).getLast? = some A0 := by
                cases hgl : (B :: rest.take K).getLast? with
                | none => simp at hgl
                | some A0 => exact ⟨A0, rfl⟩
              have hA0mem : A0 ∈ rest := by
                have h1 : A0 ∈ (B :: rest.take K).getLast? := hA0
                have h2 : (B :: rest.take K).getLast? = (rest.take K).getLast? := by
                  rw [← List.singleton_append, List.getLast?_append_of_ne_nil _ htk]
                rw [h2] at h1
                exact List.mem_of_mem_take (List.mem_of_mem_getLast? h1)
              obtain ⟨a0, ha0, b, hb, hlt⟩ := hJ A0 hA0 A (by simp)
              have hba : b = a := by
                have h1 : b ∈ A.head? := hb
                have h2 : a ∈ A.head? := haA
                rw [Option.mem_def] at h1 h2
                rw [h1] at h2
                exact Option.some.inj h2
              have ha0n : a0 ≤ n :=
                (hmem' a0 (List.mem_flatten.mpr
                  ⟨A0, by simp [hA0mem], List.mem_of_mem_getLast? ha0⟩)).2
              omega
          · intro a ha
            have := (hπmem a (List.mem_of_mem_head? ha)).1
            omega
        -- The last block of `rest.drop K`, if any, is the last block of all, and descends to `B`.
        have hJlast : ∀ A ∈ (rest.drop K).getLast?, J A B := by
          intro A hA
          apply hC.2 A _ B (by simp)
          have hne : rest.drop K ≠ [] := by
            intro h0; rw [h0] at hA; simp at hA
          have : B :: rest = (B :: rest.take K) ++ rest.drop K := by
            rw [List.cons_append, List.take_append_drop]
          rw [this, List.getLast?_append_of_ne_nil _ hne]
          exact hA
        have hdroplen : (rest.drop K).length + (K + 1) = Bs.length := by
          rw [List.length_drop]; omega
        have hRlen : (R0 ++ π).length + (σ.length + U.length) = n := by
          rw [← hlen', hflat]; simp only [List.length_append]; omega
        by_cases hπe : π = []
        · -- No small letter in `B`.
          subst hπe
          have hcB : c ∉ B := by
            intro hcB
            have : c ∈ B.filter (fun v => decide (v ≤ c)) := by
              rw [List.mem_filter]; exact ⟨hcB, by simp⟩
            rw [hπ] at this
            simp at this
          simp only [hcB, ↓reduceIte] at hg
          rw [List.append_nil] at hRmem hhead hRlen ⊢
          have hasc : asc R0 ≤ K := by
            have := hBl.asc_le
            rw [hR0] at this
            omega
          refine sublist_T n c R0 (n - 1) K hRmem hhead hasc ?_
          intro e he
          rw [← hR0, hBl.getLast?_flatten] at he
          rcases hgl : (rest.drop K).getLast? with _ | A
          · rw [hgl] at he; simp at he
          · rw [hgl] at he
            have heA : e ∈ A.getLast? := by simpa using he
            obtain ⟨a, ha, b, hb, hlt⟩ := hJlast A hgl
            have hae : a = e := by
              have h1 : a ∈ A.getLast? := ha
              rw [Option.mem_def] at h1 heA
              rw [h1] at heA
              exact Option.some.inj heA
            have hbB : b ∈ B := List.mem_of_mem_head? hb
            have hbσ : b ∈ σ := by
              rw [← hsplit] at hbB
              simpa using hbB
            have := (hσmem b hbσ).1
            omega
        · -- `B` has small letters: `π` is one more block after those of `rest.drop K`.
          have hBl' : Blocks (rest.drop K ++ [π]) := by
            refine hBl.concat hπe hπsorted ?_
            intro A hA
            obtain ⟨a, ha, b, hb, hlt⟩ := hJlast A hA
            refine ⟨a, ha, b, ?_, hlt⟩
            rw [← hsplit, List.head?_append_of_ne_nil _ hπe] at hb
            exact hb
          have hasc0 := hBl'.asc_le
          have hfl : (rest.drop K ++ [π]).flatten = R0 ++ π := by
            rw [List.flatten_append, hR0]; simp
          rw [hfl] at hasc0
          rw [List.length_append] at hasc0
          simp only [List.length_cons, List.length_nil] at hasc0
          by_cases hcB : c ∈ B
          · -- `c` is the last letter of `π`, hence of `R`.
            simp only [hcB, ↓reduceIte] at hg
            have hasc : asc (R0 ++ π) ≤ K := by omega
            refine sublist_T n c (R0 ++ π) (n - 1) K hRmem hhead hasc ?_
            refine forall_getLast?_append (fun h0 => absurd h0 hπe) ?_
            intro e he
            have hcπ : c ∈ π := by
              rw [← hπ, List.mem_filter]; exact ⟨hcB, by simp⟩
            exact le_getLast?_of_pairwise hπsorted hcπ he
          · -- One run less is needed, so the last run `n..c` is not used.
            simp only [hcB, ↓reduceIte] at hg
            obtain ⟨m, rfl⟩ : ∃ m, K = m + 1 := ⟨K - 1, by omega⟩
            have hasc : asc (R0 ++ π) ≤ m := by omega
            have h1 : (R0 ++ π).Sublist (T n 1 (n - 1) m) :=
              sublist_T n 1 (R0 ++ π) (n - 1) m hRmem hhead hasc
                (fun e he => (hRmem e (List.mem_of_mem_getLast? he)).1)
            rw [T_succ, ← T_one]
            exact h1.trans (List.sublist_append_left _ _)

end Gupta
