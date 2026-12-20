extends RefCounted

# Preview defaults from 7acd5b7. No Dealer or live Card objects.
const DECK_SIZE := 60
const PREVIEW_HAND := "PAIR"
const PREVIEW_SCORE := 15
const PREVIEW_MULTIPLIER := 2


func draw(card: TextureButton, remaining: int) -> void:
	# Keep the scene's negative slot IDs and cycle the two illustrated suits.
	var index := (DECK_SIZE - remaining) % 10
	card.set_evidence(index % 2, floori(index / 2.0) + 1)


func submit(is_discard: bool) -> Dictionary:
	if is_discard:
		return {}
	return {
		"classification": PREVIEW_HAND,
		"base": PREVIEW_SCORE,
		"multiplier": PREVIEW_MULTIPLIER,
		"award": PREVIEW_SCORE * PREVIEW_MULTIPLIER,
	}
