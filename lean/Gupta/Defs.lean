import Mathlib

/-!
# Cyclic words that contain every permutation: the definitions

Letters are natural numbers `1, …, n`. Words and permutations are lists.
-/

namespace Gupta

/-- The ascending run `a, a+1, …, b` (empty if `b < a`). -/
def up (a b : ℕ) : List ℕ := List.range' a (b + 1 - a)

/-- The descending run `b, b-1, …, a` (empty if `b < a`). -/
def down (b a : ℕ) : List ℕ := (up a b).reverse

/-- `w` is a cyclic word over the letters `1, …, n` that covers every permutation of
`1, …, n`: every list `p` that is a rearrangement of `1, …, n` is a subsequence of some
rotation of `w`. -/
def IsCyclicCover (n : ℕ) (w : List ℕ) : Prop :=
  (∀ a ∈ w, 1 ≤ a ∧ a ≤ n) ∧
    ∀ p : List ℕ, p.Perm (List.range' 1 n) → ∃ r : ℕ, p.Sublist (w.rotate r)

/-- The word `(c+1..n) (1..n)^K (n-1..1) (n..1)^(K-1) (n..c)`. -/
def G (n K c : ℕ) : List ℕ :=
  up (c + 1) n ++ (List.replicate K (up 1 n)).flatten ++ down (n - 1) 1 ++
    (List.replicate (K - 1) (down n 1)).flatten ++ down n c

/-! ## Notions used only inside the proof -/

/-- The number of adjacent pairs `a, b` of a list with `a ≤ b` (the places where the list
does not descend). -/
def asc : List ℕ → ℕ
  | a :: b :: l => (if a ≤ b then 1 else 0) + asc (b :: l)
  | _ => 0

/-- `T n c h m` is the word `(h..1) (n..1)^(m-1) (n..c)` for `m ≥ 1`, and `(h..c)` for
`m = 0`. -/
def T (n c : ℕ) : ℕ → ℕ → List ℕ
  | h, 0 => down h c
  | h, m + 1 => down h 1 ++ T n c n m

/-- The last letter of `A` is greater than the first letter of `B`. -/
def J (A B : List ℕ) : Prop := ∃ a ∈ A.getLast?, ∃ b ∈ B.head?, b < a

/-- A list of non-empty, strictly ascending blocks with a descent between consecutive
blocks. -/
def Blocks (Bs : List (List ℕ)) : Prop :=
  (∀ B ∈ Bs, B ≠ [] ∧ B.Pairwise (· < ·)) ∧ Bs.IsChain J

/-- `Blocks`, and also a descent from the last block to the first. -/
def CycBlocks (Bs : List (List ℕ)) : Prop :=
  Blocks Bs ∧ ∀ A ∈ Bs.getLast?, ∀ B ∈ Bs.head?, J A B

end Gupta
