extends Control

signal purchase_requested(offer_id: StringName)
signal reroll_requested

@export var preview_funds := 12
@export var preview_reroll_cost := 3
@export_range(0.05, 1.0, 0.01) var slide_seconds := 0.24
@export var drop_highlight := Color("ffdc88")

@onready var board: Control = $Board
@onready var sidebar: Control = $Board/Statistics
@onready var table: Control = $Board/Counsel
@onready var target: Control = $Board/Counsel/Drop
var dragging: Control
var selected: Control
var grab_offset: Vector2
var home: Vector2
var moving := false


func _ready() -> void:
	resized.connect(_fit)
	_fit()
	sidebar.get_node("Court").text = GameState.court_title()
	sidebar.get_node("LastScore").text = str(GameState.last_round_score)
	show_market(preview_funds, preview_reroll_cost)
	for seat in $Board/Jury.get_children():
		if seat.has_node("Card"):
			seat.get_node("Card").gui_input.connect(_start_drag.bind(seat))
	_refresh()


func _fit() -> void:
	var ratio := minf(size.x / board.size.x, size.y / board.size.y)
	board.scale = Vector2.ONE * ratio
	board.position = (size - board.size * ratio) / 2


func show_market(funds: int, cost: int) -> void:
	sidebar.get_node("Funds/Amount").text = "$%d" % funds
	sidebar.get_node("Reroll").text = "REROLL · $%d" % cost


func _start_drag(event: InputEvent, seat: Control) -> void:
	if moving or selected or dragging or get_tree().paused:
		return
	if event is InputEventMouseButton and event.button_index == MOUSE_BUTTON_LEFT and event.pressed:
		dragging = seat
		var card: Control = seat.get_node("Card")
		home = card.position
		grab_offset = event.position
		card.z_index = 5
		_refresh()


func _input(event: InputEvent) -> void:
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
	var occupied := selected != null
	target.get_node("Hint").visible = not occupied
	table.get_node("Total").text = "TOTAL  $%d" % (selected.price if occupied else 0)
	table.get_node("Buy").disabled = moving or not occupied
	table.get_node("Return").disabled = moving or not occupied
	sidebar.get_node("Reroll").disabled = occupied or moving or dragging != null
	for seat in $Board/Jury.get_children():
		if seat.has_node("Card"):
			seat.get_node("Card").mouse_default_cursor_shape = CURSOR_ARROW if occupied or moving else CURSOR_DRAG


func _return_card() -> void:
	if selected and not moving:
		var seat := selected
		selected = null
		_slide(seat, home)


func _buy() -> void:
	if selected and not moving:
		if purchase_requested.get_connections().is_empty():
			$PreviewNotice.popup_centered()
		else:
			purchase_requested.emit(selected.offer_id)


func _reroll() -> void:
	if reroll_requested.get_connections().is_empty():
		$PreviewNotice.popup_centered()
	else:
		reroll_requested.emit()


func _on_done_pressed() -> void:
	$Board/Statistics/Next.disabled = true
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
