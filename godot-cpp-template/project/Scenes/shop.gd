extends Control

# Indexed by the native Clearances enum.
const EFFECTS := [
	"Count each card's rank points twice.",
	"+30 points per Forensic card.",
	"+20 points per Testimonial card.",
	"Multiply the current Mult by 1.5.",
	"+4 Mult per Circumstancial card.",
	"Double the first play's score after rounding.",
	"+25 Mult on the last play of each round.",
]

@onready var shop: Shop = GameState.shop
@onready var dealer: Dealer = GameState.dealer
var seats: Array[Control] = []

@export_range(0.05, 1.0, 0.01) var slide_seconds := 0.24
@export var drop_highlight := Color("ffdc88")

@onready var board: Control = $Board
@onready var sidebar: Control = $Board/Statistics
@onready var table: Control = $Board/Counsel
@onready var target: Control = $Board/Counsel/Drop
@onready var inventory = $Board/IDClearance
@onready var owned: Label = $Board/Counsel/Drop/Owned
var sale_slot := -1
var sale_id := GameState.EMPTY
var dragging: Control
var selected: Control
var grab_offset: Vector2
var home: Vector2
var moving := false


func _ready() -> void:
	resized.connect(_fit)
	_fit()
	if GameState.run_finished:
		sidebar.get_node("Next").text = "FINISH RUN"
	sidebar.get_node("Court").text = GameState.court_title()
	sidebar.get_node("LastScore").text = str(GameState.last_round_score)
	for seat in $Board/Jury.get_children():
		if seat.has_node("Card"):
			seats.append(seat)
			seat.get_node("Card").gui_input.connect(_start_drag.bind(seat))
	for i in inventory.slots.size():
		inventory.slots[i].set_drag_forwarding(_drag_owned.bind(i), Callable(), Callable())
	target.set_drag_forwarding(Callable(), _can_sell_here, _drop_owned)
	shop.generateContent()
	_show_market()


func _fit() -> void:
	var ratio := minf(size.x / board.size.x, size.y / board.size.y)
	board.scale = Vector2.ONE * ratio
	board.position = (size - board.size * ratio) / 2


func _show_market() -> void:
	sidebar.get_node("Funds/Amount").text = "$%d" % dealer.getPoints()
	$Board/IDClearance.refresh()
	for i in seats.size():
		var seat := seats[i]
		seat.visible = i < shop.getContentSize()
		if seat.visible:
			var id := shop.getContent(i)
			seat.offer_id = StringName(str(id))
			seat.title = GameState.CLEARANCES[id].replace(" ", "\n")
			seat.price = shop.getCost(id)
			seat.get_node("Card/Title").add_theme_font_size_override("font_size", 11)
	_refresh()


func _drag_owned(_position: Vector2, slot: int) -> Variant:
	if selected or sale_slot >= 0 or moving or dragging or get_tree().paused:
		return null
	var id := dealer.getClearance(slot)
	if id == GameState.EMPTY:
		return null
	inventory.refresh()
	var preview: Label = owned.duplicate()
	preview.text = GameState.CLEARANCES[id]
	preview.position = -preview.size / 2
	preview.show()
	inventory.slots[slot].set_drag_preview(preview)
	target.modulate = drop_highlight
	return slot


func _can_sell_here(_position: Vector2, data: Variant) -> bool:
	return data is int and data >= 0 and data < dealer.getClearanceCap() and dealer.getClearance(data) != GameState.EMPTY


func _drop_owned(_position: Vector2, data: Variant) -> void:
	_preview_sale(data)


func _preview_sale(slot: int) -> void:
	if selected or sale_slot >= 0 or moving or dragging or get_tree().paused:
		return
	var id := dealer.getClearance(slot)
	if shop.getRefund(id) < 0:
		return
	inventory.refresh()
	sale_slot = slot
	sale_id = id
	_refresh()


func _start_drag(event: InputEvent, seat: Control) -> void:
	if moving or selected or sale_slot >= 0 or dragging or get_tree().paused:
		return
	if event is InputEventMouseButton and event.button_index == MOUSE_BUTTON_LEFT and event.pressed:
		inventory.refresh()
		dragging = seat
		var card: Control = seat.get_node("Card")
		home = card.position
		grab_offset = event.position
		card.z_index = 5
		_refresh()


func _input(event: InputEvent) -> void:
	if inventory.chosen >= 0 and event is InputEventMouseButton and event.pressed and event.button_index == MOUSE_BUTTON_LEFT:
		var local := table.make_canvas_position_local(event.position)
		if Rect2(Vector2.ZERO, table.size).has_point(local) and local.y < table.get_node("Buy").position.y:
			get_viewport().set_input_as_handled()
			_preview_sale(inventory.chosen)
			return
	if not dragging:
		return
	if event is InputEventMouseMotion:
		dragging.get_node("Card").position = dragging.make_canvas_position_local(event.position) - grab_offset
		target.modulate = drop_highlight if _over_drop(event.position) else Color.WHITE
	elif event is InputEventMouseButton and event.button_index == MOUSE_BUTTON_LEFT and not event.pressed:
		get_viewport().set_input_as_handled()
		_finish_drag(_over_drop(event.position))


func _over_drop(pointer: Vector2) -> bool:
	return Rect2(Vector2.ZERO, target.size).has_point(target.make_canvas_position_local(pointer))


func _notification(what: int) -> void:
	if what == NOTIFICATION_DRAG_END and is_instance_valid(target):
		target.modulate = Color.WHITE
	if what == NOTIFICATION_WM_WINDOW_FOCUS_OUT and dragging:
		_finish_drag(false)


func _finish_drag(valid: bool) -> void:
	var seat := dragging
	dragging = null
	target.modulate = Color.WHITE
	var destination := home
	if valid:
		selected = seat
		destination = seat.get_global_transform().affine_inverse() * target.get_global_transform() * (target.size / 2) - seat.get_node("Card").size / 2
	_slide(seat, destination)


func _slide(seat: Control, destination: Vector2) -> void:
	moving = true
	_refresh()
	var card: Control = seat.get_node("Card")
	var tween := create_tween().set_trans(Tween.TRANS_CUBIC).set_ease(Tween.EASE_OUT)
	await tween.tween_property(card, "position", destination, slide_seconds).finished
	if not selected:
		card.z_index = 0
	moving = false
	_refresh()


func _refresh() -> void:
	var selling := sale_slot >= 0
	var occupied := selected != null or selling
	for i in inventory.slots.size():
		inventory.slots[i].disabled = occupied or moving or dragging != null
		inventory.slots[i].modulate = drop_highlight if i == sale_slot else Color.WHITE
	owned.visible = selling
	owned.text = GameState.CLEARANCES[sale_id] if selling else ""
	table.get_node("Buy").text = "SELL CARD" if selling else "BUY CARD"
	target.get_node("Hint").visible = not occupied
	var effect: Label = table.get_node("Effect")
	effect.visible = occupied
	effect.text = EFFECTS[sale_id if selling else int(str(selected.offer_id))] if occupied else ""
	if selling:
		table.get_node("Total").text = "REFUND  $%d" % shop.getRefund(sale_id)
	else:
		table.get_node("Total").text = "TOTAL  $%d" % (selected.price if occupied else 0)
	table.get_node("Buy").disabled = moving or not occupied
	table.get_node("Return").disabled = moving or not occupied
	sidebar.get_node("Next").disabled = occupied or moving or dragging != null
	for seat in $Board/Jury.get_children():
		if seat.has_node("Card"):
			seat.get_node("Card").mouse_default_cursor_shape = CURSOR_ARROW if occupied or moving else CURSOR_DRAG


func _return_card() -> void:
	if sale_slot >= 0:
		sale_slot = -1
		sale_id = GameState.EMPTY
		_refresh()
		return
	if selected and not moving:
		var seat := selected
		selected = null
		_slide(seat, home)


func _buy() -> void:
	if sale_slot >= 0:
		if dealer.getClearance(sale_slot) != sale_id or not shop.sellJoker(sale_slot, dealer):
			table.get_node("Total").text = "DENIED"
			return
		sale_slot = -1
		sale_id = GameState.EMPTY
		_show_market()
		return
	if not selected or moving:
		return
	var index := seats.find(selected)
	var id := shop.getContent(index)
	if id == GameState.EMPTY or str(id) != str(selected.offer_id):
		_return_card()
		return
	if dealer.getPoints() < shop.getCost(id):
		table.get_node("Total").text = "DENIED"
		return
	if not shop.pickJoker(index, dealer):
		table.get_node("Total").text = "DENIED"
		return
	selected = null
	_start_next_round()


func _on_done_pressed() -> void:
	if sidebar.get_node("Next").disabled:
		return
	shop.clearContent()
	_start_next_round()


func _start_next_round() -> void:
	$Board/Statistics/Next.disabled = true
	if GameState.run_finished:
		get_tree().change_scene_to_file("res://Scenes/main_menu.tscn")
	else:
		get_tree().change_scene_to_file("res://Scenes/game.tscn")


func _on_options_pressed() -> void:
	if dragging:
		_finish_drag(false)
	get_tree().paused = true
	$PauseMenu.show()
	$PauseMenu/Panel/Actions/Resume.grab_focus()


func _on_resume_pressed() -> void:
	$PauseMenu.hide()
	get_tree().paused = false
	$Board/Statistics/Options.grab_focus()


func _on_back_pressed() -> void:
	get_tree().paused = false
	get_tree().change_scene_to_file("res://Scenes/main_menu.tscn")


func _on_exit_pressed() -> void:
	get_tree().quit()
