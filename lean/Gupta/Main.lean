import Gupta.Cover

/-!
# Gupta's conjecture for odd `n`

`Gupta.G_isCyclicCover` is the theorem on the word `G n K c`; `Gupta.gupta_odd` is the
result for odd `n`.
-/

namespace Gupta

/-- Let `n ≥ 2`, `K ≥ 1`, `1 ≤ c ≤ n - 1` and `⌊n^2/4⌋ ≤ (K+1) n - c`. Then the word
`G n K c = (c+1..n) (1..n)^K (n-1..1) (n..1)^(K-1) (n..c)` covers every permutation of
`1, …, n`, and its length is `(2K+2) n - 2c`. -/
theorem G_isCyclicCover {n K c : ℕ} (hn : 2 ≤ n) (hK : 1 ≤ K) (hc1 : 1 ≤ c) (hc : c ≤ n - 1)
    (h : n ^ 2 / 4 ≤ (K + 1) * n - c) :
    IsCyclicCover n (G n K c) ∧ (G n K c).length = (2 * K + 2) * n - 2 * c :=
  ⟨⟨G_mem hc1, fun _ hp => cover_perm hn hK hc1 (by omega) h hp⟩,
    G_length hK hc1 (by omega)⟩

/-- The cyclic word `1 3 2 3` covers every permutation of `1, 2, 3`. -/
theorem cover_three : IsCyclicCover 3 [1, 3, 2, 3] := by
  refine ⟨by decide, fun p hp => ?_⟩
  suffices h : ∃ r, r < 4 ∧ p.Sublist (([1, 3, 2, 3] : List ℕ).rotate r) from
    let ⟨r, _, hr⟩ := h; ⟨r, hr⟩
  have hr3 : List.range' 1 3 = [1, 2, 3] := by decide
  rw [hr3] at hp
  obtain ⟨a, b, c, rfl⟩ : ∃ a b c, p = [a, b, c] :=
    List.length_eq_three.mp (by simpa using hp.length_eq)
  have hnd : [a, b, c].Nodup := hp.nodup_iff.mpr (by decide)
  have ha : a ∈ [1, 2, 3] := hp.mem_iff.mp (by simp)
  have hb : b ∈ [1, 2, 3] := hp.mem_iff.mp (by simp)
  have hc : c ∈ [1, 2, 3] := hp.mem_iff.mp (by simp)
  simp only [List.mem_cons, List.not_mem_nil, or_false] at ha hb hc
  rcases ha with rfl | rfl | rfl <;> rcases hb with rfl | rfl | rfl <;>
    rcases hc with rfl | rfl | rfl <;>
    first
      | exact absurd hnd (by decide)
      | decide

/-- `n = 4k + 1`, `k ≥ 1`: the word `G n k (3k+1)` is a cover of length `(n^2 - 1)/2`. -/
theorem gupta_one_mod_four (k : ℕ) (hk : 1 ≤ k) :
    IsCyclicCover (4 * k + 1) (G (4 * k + 1) k (3 * k + 1)) ∧
      (G (4 * k + 1) k (3 * k + 1)).length = ((4 * k + 1) ^ 2 - 1) / 2 := by
  have e1 : (4 * k + 1) ^ 2 = 4 * (4 * k ^ 2 + 2 * k) + 1 := by ring
  have e2 : (k + 1) * (4 * k + 1) = 4 * k ^ 2 + 2 * k + (3 * k + 1) := by ring
  have e3 : (2 * k + 2) * (4 * k + 1) = 2 * (4 * k ^ 2 + 2 * k) + 2 * (3 * k + 1) := by ring
  obtain ⟨hcov, hlen⟩ := G_isCyclicCover (n := 4 * k + 1) (K := k) (c := 3 * k + 1)
    (by omega) hk (by omega) (by omega) (by rw [e1, e2]; omega)
  refine ⟨hcov, ?_⟩
  rw [hlen, e1, e3]
  omega

/-- `n = 4k + 3`, `k ≥ 1`: the word `G n k (k+1)` is a cover of length `(n^2 - 1)/2`. -/
theorem gupta_three_mod_four (k : ℕ) (hk : 1 ≤ k) :
    IsCyclicCover (4 * k + 3) (G (4 * k + 3) k (k + 1)) ∧
      (G (4 * k + 3) k (k + 1)).length = ((4 * k + 3) ^ 2 - 1) / 2 := by
  have e1 : (4 * k + 3) ^ 2 = 4 * (4 * k ^ 2 + 6 * k + 2) + 1 := by ring
  have e2 : (k + 1) * (4 * k + 3) = 4 * k ^ 2 + 6 * k + 2 + (k + 1) := by ring
  have e3 : (2 * k + 2) * (4 * k + 3) = 2 * (4 * k ^ 2 + 6 * k + 2) + 2 * (k + 1) := by ring
  obtain ⟨hcov, hlen⟩ := G_isCyclicCover (n := 4 * k + 3) (K := k) (c := k + 1)
    (by omega) hk (by omega) (by omega) (by rw [e1, e2]; omega)
  refine ⟨hcov, ?_⟩
  rw [hlen, e1, e3]
  omega

/-- **Gupta's conjecture for odd `n`.** For every odd `n ≥ 3` there is a cyclic word of
length `(n^2 - 1)/2` over the letters `1, …, n` that covers every permutation of
`1, …, n`. -/
theorem gupta_odd (n : ℕ) (h3 : 3 ≤ n) (hodd : Odd n) :
    ∃ w : List ℕ, w.length = (n ^ 2 - 1) / 2 ∧ IsCyclicCover n w := by
  have h2 : n % 2 = 1 := Nat.odd_iff.mp hodd
  obtain ⟨k, hk⟩ : ∃ k, n = 4 * k + 1 ∨ n = 4 * k + 3 := ⟨n / 4, by omega⟩
  rcases hk with rfl | rfl
  · obtain ⟨hcov, hlen⟩ := gupta_one_mod_four k (by omega)
    exact ⟨_, hlen, hcov⟩
  · rcases Nat.eq_zero_or_pos k with rfl | hk
    · exact ⟨[1, 3, 2, 3], by decide, cover_three⟩
    · obtain ⟨hcov, hlen⟩ := gupta_three_mod_four k hk
      exact ⟨_, hlen, hcov⟩

end Gupta
