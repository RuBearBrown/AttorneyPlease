# AttorneyPlease gameplay validation and balance review

Reviewed on vranch at 8d65e44 with the current artwork and UI changes. All paths below are relative to the repository root. This is a record of the current rules. No C++, DLL, gameplay settings or economy values were changed.

**Main finding.** A standard opening round won with 144 points. The campaign navigation passed all nine stages under a controlled goal. A normal nine-stage victory is unverified. Stage III of City Court already requires a Clearance, and some full inventories make the late campaign mathematically unwinnable.

## UI and scope

| File under godot-cpp-template/project/Scenes/ | Change in this review |
|---|---|
| game.tscn | Removed the Ticket heading, both slots and outlines. Centered the existing five ID Clearance slots over the play area. |
| shop.tscn | Removed the corresponding Ticket subtree, old seat category overrides and Reroll button. Centered the inventory above the market. |
| hand.gd | Replaced the ten display names in ID order. Existing stamp, reveal, gavel, and travel animations still consume C++ results. |
| jury_seat.gd | Removed the obsolete Ticket category selector. All offers show ID CLEARANCE. |
| shop.gd | Removed references to Reroll and the obsolete category field. Five seats, prices, Counsel Table and existing transactions remain. |
| main_menu.gd | Marked the unused frame parameter with an underscore after a warning on campaign completion. |

This report is the only new permanent file for this review. The previous texture work in card.gd, card.tscn, hand.gd, the image assets, their import metadata, and the existing temporary Windows DLL file predated this change. No source art was edited. No prototype, selling or reroll mechanic was used. The temporary integration_check.tscn was removed.

## Evidence and deck

Godot MCP ran the existing native extension. The controlled fixture drew all 60 cards, counted each suit/rank pair twice, and submitted each of the 30 combinations alone. Each cell shows the observed base and final award, equal at 1.0×. Rank IDs are zero-based in C++.

| Type ID and evidence | A (0) | B (1) | C (2) | D (3) | E (4) | F (5) | Copies |
|---|---:|---:|---:|---:|---:|---:|---:|
| 0 Testimonial | 1 | 2 | 3 | 4 | 5 | 6 | 12 |
| 1 Documentary | 1 | 2 | 3 | 4 | 5 | 6 | 12 |
| 2 Physical | 1 | 2 | 3 | 4 | 5 | 6 | 12 |
| 3 Forensic | 1 | 2 | 3 | 4 | 5 | 6 | 12 |
| 4 Circumstancial | 1 | 2 | 3 | 4 | 5 | 6 | 12 |

Each hand starts with eight cards. Select one to five. The artwork test verified 60 distinct in-bounds atlas regions, the expected sheet and cell for both faces, pressed/hover equality and hidden placeholders. Testimonial uses Testimony.png. The remaining files use the type names above. The default scene has normal and hover atlas art. Invalid rank 0 retained the default normal texture. No valid rank needs placeholder art. There is no dedicated missing-file recovery for a failed preload. No missing-file experiment or pixel-by-pixel visual inspection was performed.

## Hand validation and multipliers

The controlled fixture used the live Dealer to locate, pick and score specific cards. It returned cards to the deck between cases, bypassing ordinary draw luck. Expected results were fixed examples. No test implementation of the classifier or scoring algorithm was used. Every ID, base, multiplier and award below matched. All ten displayed stamp strings, base labels, multiplier labels and award labels were also checked against native results.

Card codes use the first letter for type (T Testimonial, D Documentary, P Physical, F Forensic, C Circumstancial) and the second for rank. Repeated codes use separate copies. For example, FA is Forensic A, TF is Testimonial F.

| Expected ID and class | Display | Min | Condition | Submitted cards | Actual C++ ID | Base | × | Expected | Actual | Result |
|---|---|---:|---|---|---:|---:|---:|---:|---:|---|
| 0 High Card | Single Exhibit | 1 | No higher condition | TF | 0 | 6 | 1.0 | 6 | 6 | Pass |
| 1 Pair | Corroboration | 2 | One double | TB DB | 1 | 4 | 1.1 | 5 | 5 | Pass |
| 2 Two Pair | Double Corroboration | 4 | Two doubles | TA DA PC FC | 2 | 8 | 1.2 | 10 | 10 | Pass |
| 3 Three of a Kind | Pattern of Behavior | 3 | Triple without a pair or larger group | TC DC PC | 3 | 9 | 1.3 | 12 | 12 | Pass |
| 4 Straight | Chain of Custody | 5 | Distinct A–E or B–F, mixed types | TA DB PC FD CE | 4 | 15 | 1.4 | 21 | 21 | Pass |
| 5 Flush | Consistent Narrative | 5 | Same type, no higher condition | TA TA TB TC TD | 5 | 11 | 1.5 | 17 | 17 | Pass |
| 6 Full House | Full House | 5 | Triple and separate pair | TA DA PA FB CB | 6 | 7 | 1.6 | 12 | 12 | Pass |
| 7 Four of a Kind | Smoking Gun | 4 | Four of one rank | TD DD PD FD | 7 | 16 | 1.8 | 29 | 29 | Pass |
| 8 Five of a Kind | Confession | 5 | Five of one rank | TE DE PE FE CE | 8 | 25 | 2.0 | 50 | 50 | Pass |
| 9 Straight Flush | Perfect Timeline | 5 | Straight and same type | FB FC FD FE FF | 9 | 20 | 2.5 | 50 | 50 | Pass |

Classification precedence is 9, 8, 7, 6, 5, 4, 3, 2, 1, 0. All submitted cards contribute, including unmatched kickers. Without Clearances the award is the ceiling of base times the listed multiplier.

| Additional overlap or boundary case | Expected and observed ID | Base × multiplier | Expected / actual |
|---|---:|---|---|
| TA DA PC FD CE | 1 | 14 × 1.1 | 16 / 16 |
| TA DA PA FD CE | 3 | 12 × 1.3 | 16 / 16 |
| TA DB PC FD CF, interior gap | 0 | 16 × 1 | 16 / 16 |
| TA TB TC TD, only four | 0 | 10 × 1 | 10 / 10 |
| TB DC PD FE CF | 4 | 20 × 1.4 | 28 / 28 |
| PA PA PB PB PC, flush beats two pair | 5 | 9 × 1.5 | 14 / 14 |
| TA TB TC TD TE | 9 | 15 × 2.5 | 38 / 38 |
| TF DF PF FF CF | 8 | 30 × 2 | 60 / 60 |
| TA DA TB DB PC | 2 | 9 × 1.2 | 11 / 11 |
| TA DA PA FA CB | 7 | 6 × 1.8 | 11 / 11 |
| TE DE | 1 | 10 × 1.1 | 11 / 11 |

## Clearances

Every Clearance was purchased through Shop.pickJoker using currency earned via Dealer.calculatePoints. Each costs **100**. Duplicate ownership is blocked. The reference column gives the award without the Clearance. The next columns show the equipped hand. All expected and observed values matched.

| ID and name | Trigger, bonus and stacking | Active hand | Reference | Equipped base × multiplier | Expected / actual | Negative or boundary control |
|---|---|---|---:|---|---|---|
| 0 PaperTrail | Any valid play. Add the original rank sum once. Does not double other flat bonuses. | TB DC | 5 | 10 × 1 | 10 / 10 | No inactive legal hand. PA changed 1 to 2. Empty play left points and turns unchanged. |
| 1 ForensicDoctrine | Add 30 base per Forensic card, additive. | FA FC | 4 | 64 × 1 | 64 / 64 | PA without Forensic stayed 1. |
| 2 EyewitnessStandard | Add 20 base per Testimonial, additive. | TA TC | 4 | 44 × 1 | 44 / 44 | PA without Testimonial stayed 1. |
| 3 Undeniable | Every valid hand. Multiply the current multiplier by 1.5 in slot order. | TB DC | 5 | 5 × 1.5 | 8 / 8 | No inactive legal hand. PA changed 1 to 2. Empty play left points and turns unchanged. |
| 4 CircumstancialWeb | Add 4 to the multiplier per Circumstancial card in slot order. | CA CC | 4 | 4 × 9 | 36 / 36 | PA without Circumstancial stayed 1. |
| 5 StatureOfLimitations | First play only. Double the rounded award outside the normal multiplier. | TB DC | 5 | 5 × 1, then double | 10 / 10 | PA on play two stayed 1. |
| 6 LastMinuteObjection | Last play only. Add 25 to the multiplier after slot effects. | TB DC | 5 | 5 × 26 | 130 / 130 | TB DC stayed 5 on plays 1–3. PA on the following first play stayed 1. |

**Slot order is consequential.** TA FB CC has six raw points. With IDs 0,1,2 the base became 62 from 6 + 6 + 30 + 20. With slots 0,1,2,3,4, the multiplier was 5.5 and the award 341. Swapping slots 3 and 4 with switchClearance gave 7.5 and 465. Both matched the expected awards. The change was 124 points on identical evidence.

**Timing and rounding.** With 5,6,3,4 in that order, CA scored 12, 6, 6, 31 over four plays, as expected. The first play doubled the rounded 6. The last multiplier was 30.5, so the final +25 was outside Undeniable. PaperTrail and Undeniable have no valid inactive submission. Treating a nonmatching suit as an inactive hand would be incorrect.

The controlled scoring run passed 91 checks (30 evidence, 21 classification and boundary checks, 34 individual effect/control comparisons, six combined-effect checks). Empty-play state assertions were additional.

## Round and campaign results

**Normal rules.** An automated selection run used the real shuffled deck, the starting goal of 100 and normal discard limits. It chose high ranks, used available discards, and submitted five cards per play. The results were 21 × 1.8 → 38, 25 × 1.2 → 30, 27 × 1.6 → 44 and 26 × 1.2 → 32. The running totals were 38, 68, 112 and 144. Crossing 100 on play three left one play. The fourth emitted victory, preserved 144 while the backend round counter returned to zero, and credited 144. A confirmed purchase at 100 left 44. Money, slot ownership, the moved Clearance, next goal, both native instances and all 60 original card identities survived the shop transition. A separate four-single-card loss scored 7, showed Game Over, drew no replacement hand and allowed restart. New runs reset funds, inventory, deck, offers and starting goal.

**Controlled navigation.** To isolate transitions, the fixture set each live Dealer goal to 1 after loading the stage, without changing any file setting or the scoring code. The table records the final run. All 36 plays used the real backend, with one through five cards selected in rotation. Each of the first eight wins entered the shop. Supreme Court III set run_finished and returned to the main menu. This validates progression, not normal campaign attainability.

**Goal arithmetic.** Start at 100. For each completed round, let B = trunc(1.8 × current goal). The next goal is B + floor(B × a / 100), where a is 0 if rand() modulo 10 is zero and 1 otherwise. For positive goals both conversions truncate down. The second adjustment is approximately 90% likely to be 1 and 10% likely to be 0 under near-uniform residues. The range uses all zeros versus all ones. The observed column comes from an independent native sequence of nine rounds with no goal overrides. It continued after losses through the backend only. It is not the goal used for the navigation scores.

| Stage | Goal range | Observed native goal | Controlled navigation score | Destination |
|---|---:|---:|---:|---|
| City Court I | 100 | 100 | 30 | Shop |
| City Court II | 180–181 | 180 | 44 | Shop |
| City Court III | 324–328 | 327 | 41 | Shop |
| High Court I | 583–595 | 593 | 50 | Shop |
| High Court II | 1,049–1,081 | 1,077 | 51 | Shop |
| High Court III | 1,888–1,964 | 1,957 | 28 | Shop |
| Supreme Court I | 3,398–3,570 | 3,557 | 45 | Shop |
| Supreme Court II | 6,116–6,490 | 6,466 | 53 | Shop |
| Supreme Court III | 11,008–11,798 | 11,754 | 37 | Main menu |

The third stage of each court shows Judge Reyes, Justice Navarro or Chief Justice Cruz. No special boss scoring or selection restriction was found. Victory requires the fourth play to leave the round score at or above the current target. A lower score loses. Win or loss, C++ credits the round, resets counters, advances the goal and emits the saved result. Restart constructs a fresh run at the starting court.

### Additional Godot MCP checks

- Started with 8 in hand, 52 in deck, 0 discarded, 4 plays and 3 discard actions. A sixth selection was rejected. Discards of 5, 1 and 1 left the deck at 47, 46 and 45 and discard at 5, 6 and 7. A fourth discard was blocked. Nonadjacent indices 1, 4 and 7 also refilled correctly in a separate run.
- Each play moved all eight cards out of the hand. After the above discards, the first three refills left 37, 29 and 21 in deck and 15, 23 and 31 discarded. The fourth ended with no hand. The normal round separately compared replacement card identities after five-card submissions.
- Animated the real scenes at accelerated time. The campaign checked visible stamps against native IDs, gavel visibility, displayed awards, running scores and transitions. A separate controlled display pass verified the ten name strings and numbers. These were runtime assertions, not a frame-by-frame art or mouse usability review.
- Shop checks passed for five offers, a reduced two-offer market, price preview without a charge, confirmation, returning a card, Next Round and Options/resume. Programmatic drag handlers were used. A 100-point native fixture paid exactly 100 and retained zero. Insufficient funds, stale offers, duplicate ownership via another market, and a full five-slot inventory all returned failure without changing funds, inventory or offers. A purchase after moving a Clearance into the append position preserved both items.
- The first campaign run exposed an unused main-menu callback parameter. After the UI-only rename, the campaign ran again without warnings. A temporary test-only numeric type warning was corrected before rerunning the 91 checks. The final scoring, standard loop, campaign and stamp runs reported no errors or warnings. No C++ rebuild was needed.

## Shop and economy

A run starts with 0 currency. At completion, the entire round score is added to funds, even on a loss. No currency is credited mid-round. Every Clearance currently costs 100. The shop collects all never-bought IDs and draws up to five distinct offers by partial Fisher–Yates using Godot's random range. A skipped item may reappear. A purchased item cannot recur within the run. Seven IDs exist and only five can be owned. Empty slots use ID 7. There is no selling or rerolling.

A successful purchase inserts into the existing inventory, charges the quoted amount, marks the item bought, processes the price multiplier, and clears **every** current offer. The UI generates offers only on entering the shop, so this allows one purchase per visit. A full inventory can still see the two unowned offers and cannot buy them. The declared integer cost multiplier makes all seven prices remain flat.

## Source map for tuning

Every path is relative to the repository root. Declaration lines and assignment lines are both given where they differ. Literal rows identify hardcoded values with no separate setting. Arrays list values in ID order. Only the active scoring path is included.

| Exact file and lines | Function or scope | Variable and declared type | Effective value |
|---|---|---|---|
| godot-cpp-template/src/cards/cardsData.h 9–27, 31 | Global | EvidenceType and EvidenceLetter, enums with int storage. DECK_SIZE, const int | IDs 0–4 and 0–5, TypeCount 5, NameCount 6, 2 copies, 60 cards |
| godot-cpp-template/src/cards/dealer.cpp 146–173 | Dealer::generateDeck | i, j (int), blankCard1 and blankCard2 (Card*) | Two actual instances per pair. Changing only the capacity would not change generation. |
| godot-cpp-template/src/cards/dealerClass.h 30–34 and godot-cpp-template/src/cards/dealer.cpp 105–110 | Dealer::_ready | deck, discard, hand, play (CardArr*), clearances (Clearance*) | Capacities 60, 60, 8, 5, 5 respectively |
| godot-cpp-template/src/cards/dealerClass.h 9–21 and godot-cpp-template/src/cards/dealer.cpp 759–783 | HandType, classifyHand | HandType enum (int), n (int), flush and straight (bool), L/T/letters (int*) | IDs 0–9, exact five for flush/straight, rank group thresholds 2–5 per hand table |
| godot-cpp-template/src/cards/dealer.cpp 501–510, 532–540, 597, 611–618 | Dealer::calculatePoints | totalPoints and calculatedPoints (int), totalMult (double), handMult (double[HandCount]) | Base sum of letter index + 1. Start at 1.0. Factors 1, 1.1, 1.2, 1.3, 1.4, 1.5, 1.6, 1.8, 2, 2.5. Round product up. |
| godot-cpp-template/src/cards/cardsData.h 51–60, 64–70 | Clearances, Clearance::Clearance | Clearances enum (int), amt and cap (int) | 0–6, ClearanceCount 7, amt defaults to 5 |
| godot-cpp-template/src/cards/cardsData.h 162–168 | Clearance::applyMultiplier | n (int), totalPoints (int*) | PaperTrail n = 1 extra copy of raw points |
| godot-cpp-template/src/cards/cardsData.h 171–177 | Clearance::applyMultiplier | totalPoints (int*), type_bucket (int*), int literals | ForensicDoctrine +30 each, EyewitnessStandard +20 each |
| godot-cpp-template/src/cards/cardsData.h 179–185 | Clearance::applyMultiplier | totalMult (double*), type_bucket (int*) | Undeniable ×1.5 (double literal), CircumstancialWeb +4 per matching card (int literal) |
| godot-cpp-template/src/cards/dealer.cpp 594–604 | Dealer::calculatePoints | totalMult (double), playNumber, maxPlay, stature, calculatedPoints (int) | Last play at 1 adds 25. First at maxPlay doubles the rounded award per Stature. |
| godot-cpp-template/src/cards/dealerClass.h 36–37, 51–55 and godot-cpp-template/src/cards/dealer.cpp 63–74, 618–637 | Dealer fields, Dealer::Dealer and Dealer::calculatePoints | maxPlay, maxDiscard, playNumber, discardNumber, points, roundPoints (int), won (bool), finishedRoundPoints (int) | 4 plays, 3 discards, both score balances initially 0. On play 4 credit full score, compare with >=, reset and signal. |
| godot-cpp-template/src/cards/dealerClass.h 45, 51 and godot-cpp-template/src/cards/dealer.cpp 65–66, 455–456, 632–634 | Dealer::Dealer, setGoal, calculatePoints | goal and newGoal (int), goalMult (double), addition (bool) | 100, ×1.8, random residue modulo 10 coerced to 0 or 1, integer division by 100 |
| godot-cpp-template/src/cards/dealer.cpp 103, 192–211 | Dealer::_ready, shuffleCard | time seed converted to unsigned int, n and randNum (int) | Second-resolution seed, rand modulo live size, linear collision probing |
| godot-cpp-template/src/cards/shopClass.h 8, 16–17, 19–20 and godot-cpp-template/src/cards/shop.cpp 14–35 | Global and Shop::Shop | SHOP_SLOTS (const int), cost (int*), costMult (int), contentSize (int) | 5 offers, cost[0..6] each 100, 1.3 stored as 1, initially 0 offers |
| godot-cpp-template/src/cards/shop.cpp 46–70, 73–114, 135–140 | Shop::generateContent, pickJoker, getCost | poolSize, amt, r (int), price (const int), costMult (int) | At most 5 without replacement, charge price = cost[id] × 1, update costs × 1, clear market |
| godot-cpp-template/project/Scenes/hand.gd 5–10, 20, 25–37, 67–75, 87–107, 172–173 | Script constants, _ready, _on_card_toggled, _valid_count, _submit, _play_cards | MAX_SELECTED (inferred int), HAND_NAMES (Array), discards_left (int) | 1–5, ten names above, 3 from getMaxDiscard then −1 per submission |
| godot-cpp-template/project/game_state.gd 6–19, 28–42, 49–63 | GameState constants, start_run, complete_level | COURTS, ROUNDS, CLEARANCES (Array), EMPTY and round_index (inferred int), selected_court (String), run_finished (bool) | Three courts × I–III, seven names, empty 7, start at City Court index 0 by default, completion after Supreme III |
| godot-cpp-template/project/Scenes/game.tscn 10–14, 26–31 | GameFlow._ready | boss_names (Dictionary), boss.visible (bool) | Named judge on last round of each court only |
| godot-cpp-template/project/Scenes/card.gd 5–39, 57–65 | Script constants, set_evidence | SHEETS and LAST_RANKS (Dictionary), REGIONS (Array), rank (int) | 5 sheets, shared ranks 1–4, individual 5–6, display only |
| godot-cpp-template/project/Scenes/shop.gd 21–30, 40–50, 129–153 | _ready, _show_market, _buy, _on_done_pressed | seat.price (int from getCost), id and index (inferred int) | One generation on entry. C++ owns price, purchase result and stock. |

## Findings and recommendations for approval

### Confirmed implementation issues

1. **Shop multiplier loses its fraction.** godot-cpp-template/src/cards/shopClass.h:17 declares costMult as int. Shop::Shop at godot-cpp-template/src/cards/shop.cpp:16 stores 1.3 as 1. Shop::pickJoker at 107–109 and Shop::getCost at 135–140 both apply it. Prices stayed at 100. If flat pricing is intended, make 1 explicit. If escalation is intended, first choose the rounding policy and whether the first offer should cost 100. Changing the type alone also multiplies the first quote and risks applying the increase twice.
2. **The random goal adjustment has two outcomes.** Dealer::calculatePoints in godot-cpp-template/src/cards/dealer.cpp:622–634 stores a 0–9 residue in bool addition. The comment suggests both signs and a 1.3 factor, another comment suggests up to +10%, and the executed rule is ×1.8 with +0% or +1%. Agree on the intended range first. Then use an integer adjustment with explicit bounds, one rounding policy and matching comments. The trend is driven mainly by 1.8, not by the extra percentage.
3. **Order and timing are not fully explained in the score display.** Dealer::calculatePoints in godot-cpp-template/src/cards/dealer.cpp:594–617 records lastMult before accounting for the separate first-play award doubling. The result is correct under the current rules, but the visible factors in godot-cpp-template/project/Scenes/hand.gd:171–173 and game.tscn:51–95 cannot explain 5 × 1 awarding 10. Show the post-rounding doubling explicitly using backend information. Do not fold it into the multiplier, which would give a different answer for fractional products. The diagnostic multiplier printed at dealer.cpp:543–546 also precedes LastMinuteObjection. Move that log after the final bonus if accurate debug output is required.
4. **Shuffle quality risk.** Dealer::_ready and Dealer::shuffleCard in godot-cpp-template/src/cards/dealer.cpp:103, 192–211 seed from whole seconds and advance collisions to the next free slot. Two same-second seeds can repeat draws. Linear probing biases permutations because slots after occupied runs collect more starts. This is a source-level finding, not a measured frequency study. Consider one seed per process and a uniform shuffle after approval.

No classification mismatch, unintended suit trigger or failed-transaction mutation was found in the cases tested. No gameplay fix was applied.

### Confirmed bounds

- Without Clearances, even allowing 30 raw points and the best multiplier on all four plays gives at most 4 × 30 × 2.5 = 300. Those maxima need not coexist. The minimum third goal is 324. A player who skips both early shops cannot clear City Court III.
- A complete inventory without CircumstancialWeb or LastMinuteObjection consists of IDs 0, 1, 2, 3, 5. Even granting every card the higher suit bonus gives a generous upper bound of 60 + 150 = 210 base and 2.5 × 1.5 = 3.75 multiplier. Rounding up gives at most 788 per play. Counting the doubled first play gives at most 3,940 per round. Stage eight starts at 6,116. This full inventory cannot win that stage, and there is no way to exchange items. This does not establish whether any other build can finish the standard campaign.
- Even a full straight flush A–E gives 38, while five F cards give 60. A 1.5× flush with repeated ranks can pay less than a high-value pair. Multiplier order alone does not determine the best play. LastMinuteObjection can dominate hand identity because its flat +25 greatly exceeds the entire 1.0–2.5 hand range.

### Balance hypotheses and next experiments

1. **Prioritize campaign feasibility.** Trial a gentler target curve or explicit per-stage targets privately before adopting changes. Compare normal win rates, median income and final scores by build, including runs where bonus offers arrive late. Neither the controlled campaign nor a single opening win estimates those rates.
2. **Compare bonus sizes before changing hand IDs or rules.** ForensicDoctrine and EyewitnessStandard share an additive role. Equal suit counts give Forensic 50% more per hit. PaperTrail doubles only raw points. Stature depends on the opening draw. LastMinute and Web can outweigh the rest. Trial smaller flat multiplier bonuses and less disparity between the two flat suit bonuses. Preserve slot order unless intentionally revising that rule.
3. **Test hand incentives.** Consistent Narrative can beat Double Corroboration with the same five cards, while a low Full House can pay just 12. High ranks, kickers and incidental groups may dominate difficult patterns. Compare attainable scores and occurrence frequencies before increasing Straight, Full House or Straight Flush rewards. No hand rarity distribution was measured.
4. **Review pricing after scoring.** Every opening victory funds any one offer. Flat costs, one purchase per visit, five permanent slots and no other spending make late money less useful. Compare tiered costs against flat 100 only after score headroom and the goal curve are known. Do not enable exponential pricing by changing costMult alone.
5. **Make the powerful combinations clear to the player.** Web before Undeniable increases the bonus. Forensic-heavy final plays with LastMinute can overwhelm early targets, while builds missing both large multiplier sources hit a hard ceiling. These are candidate balance concerns, not evidence that all runs are trivial or that the whole campaign is impossible.

All proposed tuning is pending approval.
