extends Control

signal submitted(card_ids: Array[int], is_discard: bool)

const MAX_SELECTED := 5
const PrototypeHand := preload("res://Scenes/prototype_hand.gd")

@onready var play: Button = $"../Actions/PlayHand"
@onready var discard: Button = $"../Actions/Discard"
@onready var table: Control = $"../PlayedEvidence"
@onready var game = $"../.."

var cards: Array[TextureButton] = []
var busy := false
var discarded_count := 0
var draw_count := 0
var dealer: Node
var prototype: PrototypeHand
var hands_left := 4
var discards_left := 3


func _ready() -> void:
	for child in get_children():
		if child is TextureButton:
			cards.append(child)
			child.toggled.connect(_on_card_toggled.bind(child))
	play.pressed.connect(_submit.bind(false))
	discard.pressed.connect(_submit.bind(true))
	# Choose once before dealing. Never switch data sources during a round.
	if _dealer_available():
		dealer = ClassDB.instantiate("Dealer")
		add_child(dealer)
		dealer.shuffleDeck()
		dealer.drawToHand()
		draw_count = dealer.getDeckSize()
	else:
		prototype = PrototypeHand.new()
		$Heading.text = "YOUR HAND   /   PROTOTYPE · SIMULATED CARDS AND SCORES"
		draw_count = PrototypeHand.DECK_SIZE
	var initial: Array[TextureButton] = []
	for i in cards.size():
		var slot := cards[i]
		slot.hide()
		if prototype or i < dealer.getHandSize():
			initial.append(slot)
	if dealer:
		draw_count += initial.size()
	$DrawPile/Count.text = str(draw_count)
	_set_busy(true)
	await _deal(initial)
	_set_busy(false)


func _dealer_available() -> bool:
	if not ClassDB.class_exists("Dealer") or not ClassDB.class_exists("Card"):
		return false
	for method in [
		"shuffleDeck", "drawToHand", "pickCard", "discardCard", "calculatePoints",
		"getScoreReport", "clearPlayToDiscard", "getHandSize", "getHandCard", "getDeckSize",
	]:
		if not ClassDB.class_has_method("Dealer", method):
			return false
	for method in ["getCardId", "getEvidenceType", "getCardValue"]:
		if not ClassDB.class_has_method("Card", method):
			return false
	return true


func _set_busy(value: bool) -> void:
	busy = value
	for card in cards:
		card.disabled = busy
	_update_actions()


func _selected() -> Array[TextureButton]:
	var selected: Array[TextureButton] = []
	for card in cards:
		if card.visible and card.button_pressed:
			selected.append(card)
	selected.sort_custom(func(a, b): return a.position.x < b.position.x)
	return selected


func _on_card_toggled(selected: bool, card: TextureButton) -> void:
	if selected and (busy or _selected().size() > MAX_SELECTED):
		card.button_pressed = false
		return
	_update_actions()


func _valid_count(count: int) -> bool:
	return count >= 1 and count <= MAX_SELECTED


func _update_actions() -> void:
	var blocked := busy or not _valid_count(_selected().size())
	play.disabled = blocked or hands_left <= 0
	discard.disabled = blocked or discards_left <= 0
	$"../Actions/HandsLeft/Value".text = str(hands_left)
	$"../Actions/DiscardsLeft/Value".text = str(discards_left)


func _submit(is_discard: bool) -> void:
	if busy or get_tree().paused:
		return
	var selected := _selected()
	if not _valid_count(selected.size()):
		return
	if (is_discard and discards_left <= 0) or (not is_discard and hands_left <= 0):
		return
	_set_busy(true)
	var score: Dictionary = {}
	if prototype:
		score = prototype.submit(is_discard)
	else:
		# takeAt compacts the hand. Keep the slot list in the same order as the Dealer.
		for card in selected:
			var index := cards.find(card)
			if is_discard:
				dealer.discardCard(index)
			else:
				dealer.pickCard(index)
			cards.remove_at(index)
		if not is_discard:
			dealer.calculatePoints()
			score = dealer.getScoreReport()
			dealer.clearPlayToDiscard()
		cards.append_array(selected)
	if score.has("error"):
		push_error(score.error)
		_set_busy(false)
		return
	if score.has("warning"):
		push_warning(score.warning)
	if is_discard:
		discards_left -= 1
	else:
		hands_left -= 1
	_update_actions()
	var ids: Array[int] = []
	for card in selected:
		ids.append(card.card_id)
		card.button_pressed = false
	submitted.emit(ids, is_discard)
	await get_tree().create_timer(0.13, false).timeout
	if is_discard:
		await _shred(selected)
	else:
		await _play_cards(selected, score)
		if game.goal_reached():
			GameState.last_round_score = game.round_score
			GameState.complete_level()
			return
		if hands_left == 0:
			game.show_game_over()
			return
	if dealer:
		dealer.drawToHand(selected.size())
	await _deal(selected)
	_set_busy(false)


func _play_cards(selected: Array[TextureButton], score: Dictionary) -> void:
	var faces: Array[TextureRect] = []
	var width := 78.0
	var spacing := minf(88.0, (table.size.x - width - 16.0) / maxi(1, selected.size() - 1))
	var start := (table.size - Vector2(width + spacing * (selected.size() - 1), 110)) / 2
	var deal := create_tween().set_parallel()
	for i in selected.size():
		var card := selected[i]
		var face := TextureRect.new()
		face.mouse_filter = Control.MOUSE_FILTER_IGNORE
		face.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
		face.texture = card.texture_normal
		table.add_child(face)
		table.move_child(face, table.get_node("Heading").get_index())
		face.global_position = card.global_position
		face.size = card.size
		if card.get_node("Placeholder").visible:
			face.add_child(card.get_node("Placeholder").duplicate())
		faces.append(face)
		var delay := i * 0.09
		face.hide()
		deal.tween_callback(card.hide).set_delay(delay)
		deal.tween_callback(face.show).set_delay(delay)
		deal.tween_property(face, "position", start + Vector2(i * spacing, 0), 0.26).set_delay(delay).set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_OUT)
		deal.tween_property(face, "size", Vector2(width, 110), 0.26).set_delay(delay)
	await deal.finished

	for i in range(faces.size() - 1, -1, -1):
		if selected[i].texture_hover:
			faces[i].texture = selected[i].texture_hover
		if score.has("reveal_totals"):
			game._set_factors(score.reveal_totals[i], score.multiplier)
		await get_tree().create_timer(0.31, false).timeout
	await game.show_hand_result(score.classification, score.base, score.multiplier, score.award)
	var fade := create_tween().set_parallel()
	for face in faces:
		fade.tween_property(face, "modulate:a", 0.0, 0.15)
	await fade.finished
	for face in faces:
		face.queue_free()


func _shred(selected: Array[TextureButton]) -> void:
	var pile: Panel = $DiscardPile
	var stack := create_tween().set_parallel()
	var origins: Array[Vector2] = []
	for i in selected.size():
		var card := selected[i]
		origins.append(card.position)
		card.z_index = 1
		var target := pile.position + (pile.size - card.size) / 2
		stack.tween_property(card, "position", target, 0.30).set_delay(i * 0.06).set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_OUT)
	await stack.finished

	var cutter := preload("res://Scenes/shredder.gd").new()
	cutter.paper = selected.back().texture_normal
	cutter.size = pile.size
	pile.add_child(cutter)
	for i in selected.size():
		selected[i].hide()
		selected[i].position = origins[i]
		selected[i].z_index = 0

	var shred := create_tween()
	shred.tween_interval(0.12)
	shred.tween_method(cutter.feed, 0.0, 1.0, 0.75)
	await shred.finished
	cutter.queue_free()
	discarded_count += selected.size()
	$DiscardPile/Count.text = str(discarded_count)


func _draw_card(card: TextureButton) -> void:
	if prototype:
		prototype.draw(card, draw_count)
	else:
		var source: Object = dealer.getHandCard(cards.find(card))
		card.card_id = source.getCardId()
		card.set_evidence(source.getEvidenceType(), source.getCardValue())
	draw_count -= 1
	$DrawPile/Count.text = str(draw_count)
	card.show()


func _deal(slots: Array[TextureButton]) -> void:
	var amount := mini(draw_count, slots.size())
	if amount == 0:
		return
	var refill := create_tween().set_parallel()
	for i in amount:
		var card := slots[i]
		var target := card.position
		card.position = $DrawPile.position
		refill.tween_callback(_draw_card.bind(card)).set_delay(i * 0.045)
		refill.tween_property(card, "position", target, 0.20).set_delay(i * 0.045).set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_OUT)
	await refill.finished
