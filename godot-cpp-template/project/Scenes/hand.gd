extends Control

signal submitted(card_ids: Array[int], is_discard: bool)

const MAX_SELECTED := 5
const HAND_NAMES := [
	"Single Exhibit", "Corroboration", "Double Corroboration", "Pattern of Behavior",
	"Chain of Custody", "Consistent Narrative", "Full House", "Smoking Gun",
	"Confession", "Perfect Timeline",
]

@onready var play: Button = $"../Actions/PlayHand"
@onready var discard: Button = $"../Actions/Discard"
@onready var table: Control = $"../PlayedEvidence"
@onready var game = $"../.."

@export_range(0.05, 1.0, 0.01, "suffix:s") var sort_seconds := 0.24
var slot_x: Array[float] = []
# Keep this array in Dealer order even when the visual order changes.
var cards: Array[TextureButton] = []
var busy := false
@onready var dealer: Dealer = GameState.dealer
var discards_left: int
var finished := false
var won := false


func _ready() -> void:
	for child in get_children():
		if child is TextureButton:
			cards.append(child)
			slot_x.append(child.position.x)
			child.toggled.connect(_on_card_toggled.bind(child))
	slot_x.sort()
	$RankSort.pressed.connect(_sort_hand.bind(GameState.HandSort.RANK))
	$SuitSort.pressed.connect(_sort_hand.bind(GameState.HandSort.SUIT))
	play.pressed.connect(_submit.bind(false))
	discard.pressed.connect(_submit.bind(true))
	dealer.round_finished.connect(_round_finished, CONNECT_ONE_SHOT)
	dealer.setGoal(dealer.getGoal())
	dealer.returnAllToDeck()
	dealer.shuffleDeck()
	dealer.drawToHand()
	discards_left = dealer.getMaxDiscard()
	for card in cards:
		card.hide()
	_set_busy(true)
	if SceneTransition.active:
		await SceneTransition.finished
	await _deal(cards)
	_set_busy(false)


func _unhandled_key_input(event: InputEvent) -> void:
	if busy or finished or get_tree().paused or not event is InputEventKey:
		return
	if not event.pressed or event.echo or event.ctrl_pressed or event.alt_pressed or event.meta_pressed:
		return
	if event.keycode not in [KEY_SLASH, KEY_QUESTION] and event.unicode not in [47, 63]:
		return
	get_viewport().set_input_as_handled()
	dealer.skipRound()
	GameState.complete_level()


func _round_finished(victory: bool, _round_points: int) -> void:
	finished = true
	won = victory


func _set_busy(value: bool) -> void:
	busy = value
	for slot in $"../IDClearance".slots:
		slot.disabled = busy
	for card in cards:
		card.disabled = busy
	_update_actions()


func _sort_hand(mode: GameState.HandSort) -> void:
	if busy or finished or get_tree().paused:
		return
	GameState.hand_sort = mode
	_set_busy(true)
	await _apply_sort()
	_set_busy(false)


func _apply_sort() -> void:
	if GameState.hand_sort == GameState.HandSort.NONE:
		return
	var order: Array[int] = []
	var keys: Array[Vector2i] = []
	for i in dealer.getHandSize():
		var source := dealer.getHandCard(i)
		var key := Vector2i(source.getCardLetter(), source.getCardType())
		keys.append(key if GameState.hand_sort == GameState.HandSort.RANK else Vector2i(key.y, key.x))
		order.append(i)
	order.sort_custom(func(a, b): return keys[a] < keys[b] if keys[a] != keys[b] else a < b)
	var slide: Tween = null
	for i in order.size():
		var card := cards[order[i]]
		if card.position.x == slot_x[i]:
			continue
		if not slide:
			slide = AudioSettings.animate(self).set_parallel().set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_IN_OUT)
		slide.tween_property(card, "position:x", slot_x[i], sort_seconds)
	if slide:
		await slide.finished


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
	var indices := PackedInt32Array()
	if not busy:
		for picked in _selected():
			indices.append(cards.find(picked))
	var preview: Label = $"../Statistics/SelectedHand"
	preview.text = "None" if indices.is_empty() else HAND_NAMES[dealer.previewHand(indices).type]


func _valid_count(count: int) -> bool:
	return count >= 1 and count <= MAX_SELECTED


func _update_actions() -> void:
	$RankSort.disabled = busy or finished
	$SuitSort.disabled = busy or finished
	$RankSort.set_pressed_no_signal(GameState.hand_sort == GameState.HandSort.RANK)
	$SuitSort.set_pressed_no_signal(GameState.hand_sort == GameState.HandSort.SUIT)
	var hands_left := 0 if finished else dealer.getPlayNumber()
	var blocked := busy or finished or not _valid_count(_selected().size())
	play.disabled = blocked or hands_left <= 0
	discard.disabled = blocked or discards_left <= 0
	$"../Actions/HandsLeft/Value".text = str(hands_left)
	$"../Actions/DiscardsLeft/Value".text = str(discards_left)


func _submit(is_discard: bool) -> void:
	if busy or finished or get_tree().paused:
		return
	var selected := _selected()
	if not _valid_count(selected.size()):
		return
	if (is_discard and discards_left <= 0) or (not is_discard and dealer.getPlayNumber() <= 0):
		return
	_set_busy(true)
	# Snapshot right-to-left reveals before takeAt compacts the native hand.
	var reveals: Array[Dictionary] = []
	var indices := PackedInt32Array()
	var scoring := PackedInt32Array()
	for card in selected:
		indices.append(cards.find(card))
	if not is_discard:
		var preview := dealer.previewHand(indices)
		scoring = preview.scoring_positions
		reveals.assign(preview.reveals)
	indices.sort()
	indices.reverse()
	for index in indices:
		if is_discard:
			dealer.discardCard(index)
		else:
			dealer.pickCard(index)
	if is_discard:
		discards_left -= 1
		# The backend compacts surviving cards, then appends replacements.
		for card in selected:
			cards.erase(card)
		cards.append_array(selected)
	else:
		dealer.calculatePoints()
	_update_actions()
	var ids: Array[int] = []
	for card in selected:
		ids.append(card.card_id)
		card.button_pressed = false
	submitted.emit(ids, is_discard)
	await AudioSettings.animate(self).tween_interval(0.13).finished
	if is_discard:
		await _shred(selected)
	else:
		var unused: Array[TextureButton] = []
		for card in cards:
			if not selected.has(card):
				unused.append(card)
		await _shred(unused)
		await _play_cards(selected, scoring, reveals)
		if finished:
			if won:
				GameState.complete_level()
			else:
				game.show_game_over()
			return
		cards.sort_custom(func(a, b): return a.position.x < b.position.x)
	dealer.drawToHand()
	await _deal(selected if is_discard else cards)
	_set_busy(false)


func _play_cards(selected: Array[TextureButton], scoring: PackedInt32Array, reveals: Array[Dictionary]) -> void:
	var faces: Array[TextureRect] = []
	var width := 78.0
	var spacing := minf(88.0, (table.size.x - width - 16.0) / maxi(1, selected.size() - 1))
	var start := (table.size - Vector2(width + spacing * (selected.size() - 1), 110)) / 2
	var deal := AudioSettings.animate(self).set_parallel()
	for i in selected.size():
		var card := selected[i]
		var face := TextureRect.new()
		face.mouse_filter = Control.MOUSE_FILTER_IGNORE
		face.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
		face.texture = card.texture_normal
		face.material = card.material
		table.add_child(face)
		table.move_child(face, table.get_node("Heading").get_index())
		face.global_position = card.global_position
		face.size = card.size
		faces.append(face)
		var delay := i * 0.09
		face.hide()
		deal.tween_callback(card.hide).set_delay(delay)
		deal.tween_callback(face.show).set_delay(delay)
		deal.tween_property(face, "position", start + Vector2(i * spacing, 0), 0.26).set_delay(delay).set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_OUT)
		deal.tween_property(face, "size", Vector2(width, 110), 0.26).set_delay(delay)
	await deal.finished

	for j in reveals.size():
		var i := scoring[scoring.size() - 1 - j]
		if selected[i].texture_hover:
			faces[i].texture = selected[i].texture_hover
		var step := reveals[j]
		game._set_factors(step.base, step.multiplier)
		AudioManager.play_sfx("tick", 1.0 + (j * 0.06))
		await AudioSettings.animate(self).tween_interval(0.31).finished
	var events := dealer.getLastActivations()
	var final_bonuses := events.filter(func(event): return event.kind == "final")
	await game.get_node("ScoreFeedback").show_activations(events.filter(func(event): return event.kind != "final"))
	var total := GameState.last_round_score if finished else dealer.getRoundPoints()
	AudioManager.play_sfx("play")
	await game.show_hand_result(HAND_NAMES[dealer.getLastHandType()], dealer.getLastBasePoints(),
		dealer.getLastMult(), dealer.getLastPlayPoints(), total, final_bonuses)
	if finished:
		if won:
			AudioManager.play_sfx("win")
		else:
			AudioManager.stop_bgm()
			AudioManager.play_sfx("lose")

	var fade := AudioSettings.animate(self).set_parallel()
	for face in faces:
		fade.tween_property(face, "modulate:a", 0.0, 0.15)
	await fade.finished
	for face in faces:
		face.queue_free()


func _shred(selected: Array[TextureButton]) -> void:
	var pile: Panel = $DiscardPile
	var stack := AudioSettings.animate(self).set_parallel()
	var origins: Array[Vector2] = []
	for i in selected.size():
		var card := selected[i]
		origins.append(Vector2(card.position.x, card.rest_y))
		card.z_index = 1
		var target := pile.position + (pile.size - card.size) / 2
		stack.tween_property(card, "position", target, 0.30).set_delay(i * 0.06).set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_OUT)
	await stack.finished

	var cutter := preload("res://Scenes/shredder.gd").new()
	cutter.paper = selected.back().texture_normal
	cutter.material = selected.back().material
	cutter.size = pile.size
	pile.add_child(cutter)
	for i in selected.size():
		selected[i].hide()
		selected[i].position = origins[i]
		selected[i].z_index = 0

	var shred := AudioSettings.animate(self)
	shred.tween_interval(0.12)
	shred.tween_callback(func(): AudioManager.play_sfx("discard"))
	shred.tween_method(cutter.feed, 0.0, 1.0, 0.75)
	await shred.finished
	cutter.queue_free()
	$DiscardPile/Count.text = str(dealer.getDiscardSize())


func _draw_card(card: TextureButton, remaining: int) -> void:
	var source := dealer.getHandCard(cards.find(card))
	card.card_id = source.get_instance_id()
	card.set_evidence(source.getCardType(), source.getCardLetter() + 1)
	card.tooltip_text = source.typeToString() + " " + source.letterToString()
	$DrawPile/Count.text = str(remaining)
	card.show()


func _deal(slots: Array[TextureButton]) -> void:
	var amount := mini(slots.size(), dealer.getHandSize() - (cards.size() - slots.size()))
	var remaining := dealer.getDeckSize()
	$DiscardPile/Count.text = str(dealer.getDiscardSize())
	$DrawPile/Count.text = str(remaining + amount)
	if amount == 0:
		return
	var refill := AudioSettings.animate(self).set_parallel()
	for i in amount:
		var card := slots[i]
		var target := card.position
		card.position = $DrawPile.position
		refill.tween_callback(_draw_card.bind(card, remaining + amount - i - 1)).set_delay(i * 0.045)
		refill.tween_property(card, "position", target, 0.20).set_delay(i * 0.045).set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_OUT)
	await refill.finished
	await _apply_sort()
