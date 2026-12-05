import Gupta.Defs

/-!
# Runs, rotations, and words made of descending runs
-/

namespace Gupta

theorem mem_up {x a b : ℕ} : x ∈ up a b ↔ a ≤ x ∧ x ≤ b := by
  unfold up
  simp only [List.mem_range'_1]
  omega

theorem mem_down {x b a : ℕ} : x ∈ down b a ↔ a ≤ x ∧ x ≤ b := by
  unfold down
  rw [List.mem_reverse, mem_up]

theorem length_up (a b : ℕ) : (up a b).length = b + 1 - a := by
  simp [up]

theorem length_down (b a : ℕ) : (down b a).length = b + 1 - a := by
  simp [down, length_up]

/-- The run `h..x` passes through `a`. -/
theorem down_split {x a h : ℕ} (ha1 : 1 ≤ a) (hx : x ≤ a) (hah : a ≤ h) :
    down h x = down h (a + 1) ++ a :: down (a - 1) x := by
  unfold down up
  have e : h + 1 - x = (a - 1 + 1 - x) + (1 + (h + 1 - (a + 1))) := by omega
  rw [e, ← List.range'_append, ← List.range'_append, List.reverse_append, List.reverse_append]
  have e1 : x + 1 * (a - 1 + 1 - x) = a := by omega
  rw [e1]
  simp

/-- A strictly ascending list with all letters in `a..b` is a subsequence of the run
`a..b`. -/
theorem sublist_up {l : List ℕ} {a b : ℕ} (hs : l.Pairwise (· < ·))
    (hr : ∀ x ∈ l, a ≤ x ∧ x ≤ b) : l.Sublist (up a b) := by
  have hnd : l.Nodup := hs.imp (fun h => Nat.ne_of_lt h)
  have hsub : l ⊆ up a b := fun x hx => mem_up.mpr (hr x hx)
  exact List.sublist_of_subperm_of_pairwise (hnd.subperm hsub) hs
    (by unfold up; exact List.pairwise_lt_range')

/-- If `l` is a subsequence of `w`, every rotation of `l` is a subsequence of a rotation
of `w`. -/
theorem rotate_sublist {l w : List ℕ} (h : l.Sublist w) (j : ℕ) :
    ∃ r : ℕ, (l.rotate j).Sublist (w.rotate r) := by
  rw [List.rotate_eq_drop_append_take_mod]
  have h' : (l.take (j % l.length) ++ l.drop (j % l.length)).Sublist w := by
    rwa [List.take_append_drop]
  obtain ⟨w₁, w₂, rfl, h1, h2⟩ := List.append_sublist_iff.mp h'
  refine ⟨w₁.length, ?_⟩
  rw [List.rotate_append_length_eq]
  exact h2.append h1

/-- A strictly ascending list splits into its letters `≤ c` followed by its letters
`> c`. -/
theorem filter_le_append_filter_lt {B : List ℕ} (c : ℕ) (hs : B.Pairwise (· < ·)) :
    B.filter (fun v => decide (v ≤ c)) ++ B.filter (fun v => decide (c < v)) = B := by
  induction B with
  | nil => simp
  | cons a B ih =>
    rw [List.pairwise_cons] at hs
    obtain ⟨h1, h2⟩ := hs
    by_cases hac : a ≤ c
    · have hca : ¬ c < a := by omega
      simp [hac, hca, ih h2]
    · have hca : c < a := by omega
      have e1 : B.filter (fun v => decide (v ≤ c)) = [] := by
        rw [List.filter_eq_nil_iff]
        intro x hx
        have := h1 x hx
        simp only [decide_eq_true_eq]
        omega
      have e2 : B.filter (fun v => decide (c < v)) = B := by
        rw [List.filter_eq_self]
        intro x hx
        have := h1 x hx
        simp only [decide_eq_true_eq]
        omega
      simp [hac, hca, e1, e2]

/-- Blocks that are each a subsequence of `X`, at most `K` of them, are together a
subsequence of `X^K`. -/
theorem flatten_sublist_replicate {Bs : List (List ℕ)} {X : List ℕ} {K : ℕ}
    (h : ∀ B ∈ Bs, B.Sublist X) (hK : Bs.length ≤ K) :
    Bs.flatten.Sublist (List.replicate K X).flatten := by
  induction Bs generalizing K with
  | nil => simp
  | cons B Bs ih =>
    obtain ⟨K, rfl⟩ : ∃ K', K = K' + 1 := ⟨K - 1, by simp at hK; omega⟩
    rw [List.replicate_succ, List.flatten_cons, List.flatten_cons]
    exact (h B (by simp)).append
      (ih (fun B' hB' => h B' (by simp [hB'])) (by simp at hK; omega))

theorem G_length {n K c : ℕ} (hK : 1 ≤ K) (hc1 : 1 ≤ c) (hc : c + 1 ≤ n) :
    (G n K c).length = (2 * K + 2) * n - 2 * c := by
  obtain ⟨K, rfl⟩ : ∃ K', K = K' + 1 := ⟨K - 1, by omega⟩
  unfold G
  simp only [List.length_append, List.length_flatten, List.map_replicate,
    List.sum_replicate_nat, length_up, length_down, Nat.add_sub_cancel]
  have e : (2 * (K + 1) + 2) * n = 2 * (K * n) + 4 * n := by ring
  have e2 : (K + 1) * n = K * n + n := by ring
  rw [e, e2]
  omega

theorem G_mem {n K c : ℕ} (hc1 : 1 ≤ c) : ∀ a ∈ G n K c, 1 ≤ a ∧ a ≤ n := by
  intro a ha
  unfold G at ha
  simp only [List.mem_append, List.mem_flatten, List.mem_replicate] at ha
  rcases ha with (((ha | ⟨l, ⟨-, rfl⟩, ha⟩) | ha) | ⟨l, ⟨-, rfl⟩, ha⟩) | ha
  · rw [mem_up] at ha; omega
  · rw [mem_up] at ha; omega
  · rw [mem_down] at ha; omega
  · rw [mem_down] at ha; omega
  · rw [mem_down] at ha; omega

theorem T_succ (n c h m : ℕ) :
    T n c h (m + 1) = down h 1 ++ (List.replicate m (down n 1)).flatten ++ down n c := by
  induction m generalizing h with
  | zero => simp [T]
  | succ m ih =>
    show down h 1 ++ T n c n (m + 1) = _
    rw [ih n, List.replicate_succ, List.flatten_cons]
    simp [List.append_assoc]

theorem T_one (n h m : ℕ) :
    T n 1 h m = down h 1 ++ (List.replicate m (down n 1)).flatten := by
  cases m with
  | zero => simp [T]
  | succ m =>
    rw [T_succ, List.replicate_succ', List.flatten_append]
    simp [List.append_assoc]

/-- A list `R` of letters in `1..n` whose first letter is at most `h`, with at most `m`
places where it does not descend, and whose last letter is at least `c`, is a subsequence
of `T n c h m`. -/
theorem sublist_T (n c : ℕ) (R : List ℕ) (h m : ℕ) (hR : ∀ x ∈ R, 1 ≤ x ∧ x ≤ n)
    (hh : ∀ a ∈ R.head?, a ≤ h) (ha : asc R ≤ m) (hl : ∀ e ∈ R.getLast?, c ≤ e) :
    R.Sublist (T n c h m) := by
  induction R generalizing h m with
  | nil => simp
  | cons a R ih =>
    have ha1 : 1 ≤ a := (hR a (by simp)).1
    have hah : a ≤ h := hh a (by simp)
    cases R with
    | nil =>
      have hca : c ≤ a := hl a (by simp)
      cases m with
      | zero =>
        show [a].Sublist (down h c)
        exact List.singleton_sublist.mpr (mem_down.mpr ⟨hca, hah⟩)
      | succ m =>
        show [a].Sublist (down h 1 ++ T n c n m)
        exact (List.singleton_sublist.mpr (mem_down.mpr ⟨ha1, hah⟩)).trans
          (List.sublist_append_left _ _)
    | cons b R =>
      have hR' : ∀ x ∈ b :: R, 1 ≤ x ∧ x ≤ n := fun x hx => hR x (by simp [hx])
      have hl' : ∀ e ∈ (b :: R).getLast?, c ≤ e := by
        intro e he
        apply hl e
        rw [List.getLast?_cons_cons]
        exact he
      have hasc : asc (a :: b :: R) = (if a ≤ b then 1 else 0) + asc (b :: R) := rfl
      rw [hasc] at ha
      by_cases hab : a ≤ b
      · simp only [hab, ↓reduceIte] at ha
        obtain ⟨m, rfl⟩ : ∃ m', m = m' + 1 := ⟨m - 1, by omega⟩
        have h1 := ih n m hR' (by intro x hx; simp at hx; subst hx; exact (hR' _ (by simp)).2)
          (by omega) hl'
        show (a :: b :: R).Sublist (down h 1 ++ T n c n m)
        have h2 : [a].Sublist (down h 1) :=
          List.singleton_sublist.mpr (mem_down.mpr ⟨ha1, hah⟩)
        exact h2.append h1
      · simp only [hab, ↓reduceIte] at ha
        have h1 := ih (a - 1) m hR' (by intro x hx; simp at hx; subst hx; omega)
          (by omega) hl'
        cases m with
        | zero =>
          have hb : b ∈ down (a - 1) c := h1.subset (by simp)
          rw [mem_down] at hb
          show (a :: b :: R).Sublist (down h c)
          rw [down_split ha1 (by omega : c ≤ a) hah]
          exact (h1.cons_cons a).trans (List.sublist_append_right _ _)
        | succ m =>
          show (a :: b :: R).Sublist (down h 1 ++ T n c n m)
          rw [down_split ha1 ha1 hah, List.append_assoc]
          exact (h1.cons_cons a).trans (List.sublist_append_right _ _)

end Gupta
