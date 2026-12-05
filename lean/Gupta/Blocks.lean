import Gupta.Defs

/-!
# The ascending blocks of a cyclic arrangement
-/

namespace Gupta

/-! ## First and last letters -/

theorem head?_flatten_of_ne_nil {Bs : List (List ℕ)} (h : ∀ B ∈ Bs, B ≠ []) :
    Bs.flatten.head? = Bs.head?.bind List.head? := by
  cases Bs with
  | nil => rfl
  | cons B Bs =>
    have hB := h B (by simp)
    cases B with
    | nil => exact absurd rfl hB
    | cons b B => simp

theorem getLast?_flatten_of_ne_nil {Bs : List (List ℕ)} (h : ∀ B ∈ Bs, B ≠ []) :
    Bs.flatten.getLast? = Bs.getLast?.bind List.getLast? := by
  induction Bs using List.reverseRecOn with
  | nil => rfl
  | append_singleton Bs B _ =>
    have hB := h B (by simp)
    have hb : B.getLast? = some (B.getLast hB) := List.getLast?_eq_some_getLast hB
    simp [List.flatten_append, hb]

/-! ## The number of places that do not descend -/

theorem asc_of_pairwise_lt : ∀ {B : List ℕ}, B.Pairwise (· < ·) → B ≠ [] →
    asc B + 1 = B.length
  | [], _, h => absurd rfl h
  | [a], _, _ => by simp [asc]
  | a :: b :: B, hs, _ => by
    have hab : a < b := (List.pairwise_cons.1 hs).1 b (by simp)
    have ih := asc_of_pairwise_lt (List.pairwise_cons.1 hs).2 (by simp)
    simp only [asc, List.length_cons, hab.le, ite_true] at ih ⊢
    omega

theorem asc_append_of_J : ∀ {X Y : List ℕ}, J X Y → asc (X ++ Y) = asc X + asc Y
  | [], Y, h => by
    obtain ⟨a, ha, -⟩ := h
    simp at ha
  | [a], Y, h => by
    obtain ⟨a', ha', b, hb, hlt⟩ := h
    cases Y with
    | nil => simp at hb
    | cons y Y =>
      simp at ha' hb
      subst ha' hb
      simp [asc, Nat.not_le.2 hlt]
  | a :: b :: X, Y, h => by
    have h' : J (b :: X) Y := by
      obtain ⟨a', ha', r⟩ := h
      exact ⟨a', by simpa using ha', r⟩
    have ih := asc_append_of_J h'
    simp only [List.cons_append, asc] at ih ⊢
    omega

/-! ## Moving the cut of a cyclic list of blocks -/

theorem CycBlocks.append_comm {l₁ l₂ : List (List ℕ)} (h : CycBlocks (l₁ ++ l₂)) :
    CycBlocks (l₂ ++ l₁) := by
  rcases l₁ with _ | ⟨A, l₁⟩
  · simpa using h
  rcases l₂ with _ | ⟨B, l₂⟩
  · simpa using h
  obtain ⟨⟨hm, hc⟩, hcyc⟩ := h
  obtain ⟨hc₁, hc₂, hj⟩ := List.isChain_append.1 hc
  have hcyc' : ∀ x ∈ (B :: l₂).getLast?, ∀ y ∈ (A :: l₁).head?, J x y := by
    intro x hx y hy
    refine hcyc x ?_ y (by simpa using hy)
    rw [List.getLast?_append_of_ne_nil _ (by simp)]
    exact hx
  refine ⟨⟨fun C hC => hm C ?_, List.isChain_append.2 ⟨hc₂, hc₁, hcyc'⟩⟩, ?_⟩
  · rw [List.mem_append] at hC ⊢
    exact hC.symm
  · intro x hx y hy
    refine hj x ?_ y (by simpa using hy)
    rw [List.getLast?_append_of_ne_nil _ (by simp)] at hx
    exact hx

/-! ## Cutting a list of distinct letters into blocks -/

theorem exists_blocks : ∀ {l : List ℕ}, l.Nodup → l ≠ [] →
    ∃ Bs : List (List ℕ), Bs.flatten = l ∧ Blocks Bs
  | [], _, h => absurd rfl h
  | [a], _, _ => ⟨[[a]], by simp, by simp [Blocks]⟩
  | a :: b :: l, hn, _ => by
    obtain ⟨Bs, hf, hB⟩ := exists_blocks (List.nodup_cons.1 hn).2 (by simp)
    have hab : a ≠ b := fun h => (List.nodup_cons.1 hn).1 (by simp [h])
    rcases Bs with _ | ⟨B, Bs⟩
    · simp at hf
    obtain ⟨hBne, hBs⟩ := hB.1 B (by simp)
    rcases B with _ | ⟨b', B⟩
    · exact absurd rfl hBne
    have hb' : b' = b := by simpa using congrArg List.head? hf
    subst hb'
    rcases Nat.lt_or_gt_of_ne hab with hlt | hgt
    · refine ⟨(a :: b' :: B) :: Bs, by simp [← hf], ?_, ?_⟩
      · intro C hC
        rcases List.mem_cons.1 hC with rfl | hC
        · refine ⟨by simp, List.pairwise_cons.2 ⟨?_, hBs⟩⟩
          intro x hx
          rcases List.mem_cons.1 hx with rfl | hx
          · exact hlt
          · exact hlt.trans ((List.pairwise_cons.1 hBs).1 x hx)
        · exact hB.1 C (by simp [hC])
      · have hc := hB.2
        rcases Bs with _ | ⟨C, Bs⟩
        · exact List.isChain_singleton _
        · rw [List.isChain_cons_cons] at hc ⊢
          refine ⟨?_, hc.2⟩
          obtain ⟨x, hx, r⟩ := hc.1
          exact ⟨x, by simpa using hx, r⟩
    · refine ⟨[a] :: (b' :: B) :: Bs, by simp [← hf], ?_, ?_⟩
      · intro C hC
        rcases List.mem_cons.1 hC with rfl | hC
        · simp
        · exact hB.1 C hC
      · exact List.isChain_cons_cons.2 ⟨⟨a, by simp, b', by simp, hgt⟩, hB.2⟩

theorem exists_max_mem : ∀ {l : List ℕ}, l ≠ [] → ∃ M ∈ l, ∀ x ∈ l, x ≤ M
  | [], h => absurd rfl h
  | [a], _ => ⟨a, by simp, by simp⟩
  | a :: b :: l, _ => by
    obtain ⟨M, hM, hmax⟩ := exists_max_mem (l := b :: l) (by simp)
    by_cases h : a ≤ M
    · refine ⟨M, List.mem_cons_of_mem _ hM, fun x hx => ?_⟩
      rcases List.mem_cons.1 hx with rfl | hx
      · exact h
      · exact hmax x hx
    · refine ⟨a, by simp, fun x hx => ?_⟩
      rcases List.mem_cons.1 hx with rfl | hx
      · exact le_rfl
      · exact (hmax x hx).trans (Nat.le_of_not_le h)

/-- A list of at least two distinct letters has a rotation that is cut into strictly
ascending blocks, with a descent between consecutive blocks and from the last block to
the first. -/
theorem exists_cycBlocks {p : List ℕ} (hp : p.Nodup) (h2 : 2 ≤ p.length) :
    ∃ Bs : List (List ℕ), CycBlocks Bs ∧ Bs.flatten ~r p := by
  obtain ⟨M, hM, hmax⟩ := exists_max_mem (l := p) (by rintro rfl; simp at h2)
  obtain ⟨s, t, rfl⟩ := List.append_of_mem hM
  have hrot : (t ++ s ++ [M]) ~r (s ++ M :: t) := by
    have hr₁ : (t ++ s ++ [M]) ~r ([M] ++ (t ++ s)) := List.isRotated_append
    have hr₂ : (M :: t ++ s) ~r (s ++ M :: t) := List.isRotated_append
    exact hr₁.trans (by simpa using hr₂)
  have hq : (t ++ s ++ [M]).Nodup := hrot.nodup_iff.2 hp
  obtain ⟨Bs, hf, hB⟩ := exists_blocks hq (by simp)
  refine ⟨Bs, ⟨hB, ?_⟩, hf ▸ hrot⟩
  intro A hA B hB'
  have hl := getLast?_flatten_of_ne_nil (fun B hB' => (hB.1 B hB').1)
  have hh := head?_flatten_of_ne_nil (fun B hB' => (hB.1 B hB').1)
  rw [hf, Option.mem_def.1 hA] at hl
  rw [hf, Option.mem_def.1 hB'] at hh
  obtain ⟨x, r, hx⟩ : ∃ x r, t ++ s = x :: r := by
    cases h : t ++ s with
    | nil =>
      have := congrArg List.length h
      simp only [List.length_append, List.length_cons, List.length_nil] at this h2
      omega
    | cons x r => exact ⟨x, r, rfl⟩
  rw [hx] at hh hq
  have hxM : x ≠ M := by
    rintro rfl
    simp at hq
  have hxmem : x ∈ s ++ M :: t := by
    have : x ∈ t ++ s := by simp [hx]
    rw [List.mem_append] at this ⊢
    rcases this with h | h
    · exact Or.inr (List.mem_cons_of_mem _ h)
    · exact Or.inl h
  refine ⟨M, ?_, x, ?_, lt_of_le_of_ne (hmax x hxmem) hxM⟩
  · simpa using hl.symm
  · simpa using hh.symm

theorem CycBlocks.rotate {Bs : List (List ℕ)} (h : CycBlocks Bs) (i : ℕ) :
    CycBlocks (Bs.rotate i) := by
  rw [List.rotate_eq_drop_append_take_mod]
  apply CycBlocks.append_comm
  rwa [List.take_append_drop]

theorem flatten_rotate_isRotated (Bs : List (List ℕ)) (i : ℕ) :
    (Bs.rotate i).flatten ~r Bs.flatten := by
  rw [List.rotate_eq_drop_append_take_mod, List.flatten_append]
  have h : (Bs.take (i % Bs.length)).flatten ++ (Bs.drop (i % Bs.length)).flatten
      = Bs.flatten := by
    rw [← List.flatten_append, List.take_append_drop]
  exact List.isRotated_append.trans (h ▸ List.IsRotated.refl _)

theorem Blocks.append_left {As Bs : List (List ℕ)} (h : Blocks (As ++ Bs)) : Blocks As :=
  ⟨fun B hB => h.1 B (List.mem_append_left _ hB), (List.isChain_append.1 h.2).1⟩

theorem Blocks.append_right {As Bs : List (List ℕ)} (h : Blocks (As ++ Bs)) : Blocks Bs :=
  ⟨fun B hB => h.1 B (List.mem_append_right _ hB), (List.isChain_append.1 h.2).2.1⟩

/-- A further block `P` can be put at the end if there is a descent from the last block
to it (or there is no block before it). -/
theorem Blocks.concat {Bs : List (List ℕ)} {P : List ℕ} (h : Blocks Bs) (hP : P ≠ [])
    (hs : P.Pairwise (· < ·)) (hJ : ∀ A ∈ Bs.getLast?, J A P) : Blocks (Bs ++ [P]) := by
  refine ⟨fun B hB => ?_, List.isChain_append.2 ⟨h.2, List.isChain_singleton _, ?_⟩⟩
  · rcases List.mem_append.1 hB with hB | hB
    · exact h.1 B hB
    · rw [List.mem_singleton] at hB
      subst hB
      exact ⟨hP, hs⟩
  · intro x hx y hy
    have : P = y := by simpa using hy
    subst this
    exact hJ x hx

/-- In a list cut into `Blocks`, the places that do not descend lie inside the blocks:
their number plus the number of blocks is at most the length. -/
theorem Blocks.asc_le {Bs : List (List ℕ)} (h : Blocks Bs) :
    asc Bs.flatten + Bs.length ≤ Bs.flatten.length := by
  induction Bs with
  | nil => simp [asc]
  | cons B Bs ih =>
    obtain ⟨hBne, hBs⟩ := h.1 B (by simp)
    have hB := asc_of_pairwise_lt hBs hBne
    have htail : Blocks Bs := Blocks.append_right (As := [B]) h
    have ih := ih htail
    rcases Bs with _ | ⟨C, Bs⟩
    · simp
      omega
    · have hJ : J B (C :: Bs).flatten := by
        obtain ⟨a, ha, b, hb, hlt⟩ := (List.isChain_cons_cons.1 h.2).1
        refine ⟨a, ha, b, ?_, hlt⟩
        rw [head?_flatten_of_ne_nil (fun D hD => (htail.1 D hD).1)]
        simpa using hb
      have := asc_append_of_J hJ
      rw [List.flatten_cons, this, List.length_append, List.length_cons]
      omega

/-- The first letter of the flattened list is the first letter of the first block. -/
theorem Blocks.head?_flatten {Bs : List (List ℕ)} (h : Blocks Bs) :
    Bs.flatten.head? = Bs.head?.bind List.head? :=
  head?_flatten_of_ne_nil fun B hB => (h.1 B hB).1

/-- The last letter of the flattened list is the last letter of the last block. -/
theorem Blocks.getLast?_flatten {Bs : List (List ℕ)} (h : Blocks Bs) :
    Bs.flatten.getLast? = Bs.getLast?.bind List.getLast? :=
  getLast?_flatten_of_ne_nil fun B hB => (h.1 B hB).1

end Gupta
