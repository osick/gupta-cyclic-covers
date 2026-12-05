import Gupta.Defs

/-!
# The counting step: one rotation of the blocks has a large weight
-/

namespace Gupta

private lemma sum_range_shift_one (F : ℕ → ℕ) (y : ℕ) (hF : ∀ j, F (j + y) = F j) :
    ∑ j ∈ Finset.range y, F (j + 1) = ∑ j ∈ Finset.range y, F j := by
  have h1 := Finset.sum_range_succ F y
  have h2 := Finset.sum_range_succ' F y
  have h3 := hF 0
  simp only [Nat.zero_add] at h3
  omega

private lemma sum_range_shift (F : ℕ → ℕ) (y : ℕ) (hF : ∀ j, F (j + y) = F j) (m : ℕ) :
    ∑ j ∈ Finset.range y, F (j + m) = ∑ j ∈ Finset.range y, F j := by
  induction m with
  | zero => simp
  | succ m ih =>
    rw [← ih]
    have := sum_range_shift_one (fun j => F (j + m)) y (fun j => by
      show F (j + y + m) = F (j + m)
      rw [show j + y + m = j + m + y by omega]; exact hF _)
    rw [← this]
    refine Finset.sum_congr rfl fun j _ => ?_
    show F (j + (m + 1)) = F (j + 1 + m)
    congr 1; omega

private lemma sum_map_eq_sum_range {α : Type*} (l : List α) (f : α → ℕ) (d : α) :
    (l.map f).sum = ∑ j ∈ Finset.range l.length, f (l.getD j d) := by
  induction l with
  | nil => simp
  | cons a l ih =>
    rw [List.length_cons, Finset.sum_range_succ', List.map_cons, List.sum_cons, ih]
    simp [Nat.add_comm]

private lemma sum_map_range (f : ℕ → ℕ) (K : ℕ) :
    ((List.range K).map f).sum = ∑ m ∈ Finset.range K, f m := by
  induction K with
  | zero => simp
  | succ K ih => simp [List.range_succ, Finset.sum_range_succ, ih]

private lemma countP_gt_range' (c n : ℕ) :
    (List.range' 1 n).countP (fun v => decide (c < v)) = n - c := by
  induction n with
  | zero => simp
  | succ n ih =>
    rw [List.range'_1_concat, List.countP_append, ih]
    by_cases hcn : c < 1 + n
    · simp [hcn]; omega
    · simp [hcn]; omega

/-- Let `Bs` be a list of `y ≥ K + 1` non-empty lists whose concatenation is a
rearrangement of `1, …, n`. For a rotation `B :: rest` of `Bs` put

`g = (number of letters > c in B) + (total length of the first K lists of rest)
     + (1 if c is a letter of B, else 0)`.

The sum of `g` over the `y` rotations is `(n - c) + K n + 1`. If `n^2/4 ≤ (K+1) n - c`
this is more than `(n - y) y`, so some rotation has `g ≥ n - y + 1`. -/
theorem exists_good_rotation {n K c : ℕ} {Bs : List (List ℕ)}
    (hperm : Bs.flatten.Perm (List.range' 1 n)) (hne : ∀ B ∈ Bs, B ≠ [])
    (hy : K + 1 ≤ Bs.length) (hc1 : 1 ≤ c) (hc : c ≤ n)
    (h : n ^ 2 / 4 ≤ (K + 1) * n - c) :
    ∃ (B : List ℕ) (rest : List (List ℕ)), (∃ i : ℕ, Bs.rotate i = B :: rest) ∧
      n + 1 ≤ Bs.length + ((B.filter (fun v => decide (c < v))).length
        + (rest.take K).flatten.length + (if c ∈ B then 1 else 0)) := by
  classical
  set y := Bs.length with hydef
  have hypos : 0 < y := by omega
  let b : ℕ → List ℕ := fun j => Bs.getD (j % y) []
  have hbper : ∀ j, b (j + y) = b j := fun j => by simp [b]
  have hb : ∀ j, j < y → b j = Bs.getD j [] := fun j hj => by simp [b, Nat.mod_eq_of_lt hj]
  have hbmem : ∀ j, b j ∈ Bs := fun j => by
    have hj : j % y < Bs.length := Nat.mod_lt _ hypos
    show Bs.getD (j % y) [] ∈ Bs
    rw [List.getD_eq_getElem _ _ hj]
    exact List.getElem_mem hj
  let len : ℕ → ℕ := fun j => (b j).length
  let t : ℕ → ℕ := fun j => (b j).countP (fun v => decide (c < v))
  let ind : ℕ → ℕ := fun j => if c ∈ b j then 1 else 0
  -- total length
  have hlen : ∑ j ∈ Finset.range y, len j = n := by
    have h1 := hperm.length_eq
    rw [List.length_flatten, List.length_range', sum_map_eq_sum_range _ _ []] at h1
    rw [← h1]
    exact Finset.sum_congr rfl fun j hj => by
      show (b j).length = _
      rw [hb j (Finset.mem_range.mp hj)]
  -- letters > c
  have ht : ∑ j ∈ Finset.range y, t j = n - c := by
    have h1 := hperm.countP_eq (fun v => decide (c < v))
    rw [List.countP_flatten, countP_gt_range', sum_map_eq_sum_range _ _ []] at h1
    rw [← h1]
    exact Finset.sum_congr rfl fun j hj => by
      show (b j).countP _ = _
      rw [hb j (Finset.mem_range.mp hj)]
  -- c occurs
  have hind : 1 ≤ ∑ j ∈ Finset.range y, ind j := by
    have hcmem : c ∈ Bs.flatten := hperm.mem_iff.mpr (by rw [List.mem_range'_1]; omega)
    obtain ⟨B, hB, hcB⟩ := List.mem_flatten.mp hcmem
    obtain ⟨j, hj, rfl⟩ := List.mem_iff_getElem.mp hB
    have hj' : j ∈ Finset.range y := Finset.mem_range.mpr hj
    have : ind j = 1 := by
      show (if c ∈ b j then 1 else 0) = 1
      rw [hb j hj, List.getD_eq_getElem _ _ hj]
      simp [hcB]
    calc 1 = ind j := this.symm
      _ ≤ _ := Finset.single_le_sum (f := ind) (fun _ _ => Nat.zero_le _) hj'
  -- the double sum
  have hdouble : ∑ i ∈ Finset.range y, ∑ m ∈ Finset.range K, len (i + 1 + m) = K * n := by
    rw [Finset.sum_comm]
    have : ∀ m ∈ Finset.range K, ∑ i ∈ Finset.range y, len (i + 1 + m) = n := fun m _ => by
      rw [← hlen, ← sum_range_shift len y (fun j => by show (b (j + y)).length = _; rw [hbper]) (1 + m)]
      exact Finset.sum_congr rfl fun i _ => by rw [Nat.add_assoc]
    rw [Finset.sum_congr rfl this]
    simp
  let g : ℕ → ℕ := fun i => t i + ∑ m ∈ Finset.range K, len (i + 1 + m) + ind i
  have hg : (K + 1) * n - c + 1 ≤ ∑ i ∈ Finset.range y, g i := by
    have : ∑ i ∈ Finset.range y, g i = (n - c) + K * n + ∑ j ∈ Finset.range y, ind j := by
      rw [← ht, ← hdouble, ← Finset.sum_add_distrib, ← Finset.sum_add_distrib]
    rw [this]
    have : (K + 1) * n = K * n + n := by ring
    omega
  -- y ≤ n
  have hyn : y ≤ n := by
    rw [← hlen]
    calc y = ∑ j ∈ Finset.range y, 1 := by simp
      _ ≤ _ := Finset.sum_le_sum fun j _ => by
        show 1 ≤ (b j).length
        exact List.length_pos_iff.mpr (hne _ (hbmem j))
  have hxy : (n - y) * y ≤ n ^ 2 / 4 := by
    rw [Nat.le_div_iff_mul_le (by norm_num)]
    obtain ⟨x, rfl⟩ := Nat.exists_eq_add_of_le hyn
    rw [Nat.add_sub_cancel_left]
    have : (x : ℤ) * y * 4 ≤ ((y : ℤ) + x) ^ 2 := by nlinarith [sq_nonneg ((x : ℤ) - y)]
    exact_mod_cast this
  have hlt : ∑ i ∈ Finset.range y, (n - y) < ∑ i ∈ Finset.range y, g i := by
    rw [Finset.sum_const, Finset.card_range, smul_eq_mul, Nat.mul_comm]
    omega
  obtain ⟨i, hi, hgi⟩ := Finset.exists_lt_of_sum_lt hlt
  have hi' : i < y := Finset.mem_range.mp hi
  -- the rotation
  have hrot : Bs.rotate i = (List.range y).map (fun m => b (i + m)) := by
    apply List.ext_getElem
    · simp [hydef]
    · intro k h1 h2
      rw [List.getElem_rotate, List.getElem_map, List.getElem_range]
      show _ = Bs.getD ((i + k) % y) []
      rw [List.getD_eq_getElem _ _ (Nat.mod_lt _ hypos)]
      congr 1
      rw [Nat.add_comm]
  obtain ⟨y', hy'⟩ : ∃ y', y = y' + 1 := ⟨y - 1, by omega⟩
  rw [hy', List.range_succ_eq_map, List.map_cons, List.map_map] at hrot
  refine ⟨b (i + 0), _, ⟨i, hrot⟩, ?_⟩
  have htake : ((List.map ((fun m => b (i + m)) ∘ Nat.succ) (List.range y')).take K).flatten.length
      = ∑ m ∈ Finset.range K, len (i + 1 + m) := by
    rw [← List.map_take, List.take_range, Nat.min_eq_left (by omega), List.length_flatten,
      List.map_map, sum_map_range]
    exact Finset.sum_congr rfl fun m _ => by
      show (b (i + (m + 1))).length = (b (i + 1 + m)).length
      rw [Nat.add_assoc, Nat.add_comm 1 m]
  rw [htake, ← List.countP_eq_length_filter]
  show n + 1 ≤ y + g i
  omega

end Gupta
