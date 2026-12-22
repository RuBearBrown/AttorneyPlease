extends Control

const Seat := preload("res://Scenes/jury_seat.gd")
const CardFace := preload("res://Scenes/clearance_card.tscn")

@export_range(0.1, 3.0, 0.05, "suffix:s") var victory_duration := 0.70
@onready var board: Control = $Board
@onready var folder: Panel = $Board/Folder
@onready var stamp: Label = $Board/Folder/Stamp
@onready var actions: HBoxContainer = $Board/Actions


func _ready() -> void:
	if not GameState.run_finished:
		SceneTransition.main_menu()
		return
	resized.connect(_fit)
	AudioSettings.scale_changed.connect(_fit)
	_fit()
	$Board/Actions/Again.pressed.connect(SceneTransition.open_case)
	$Board/Actions/Menu.pressed.connect(SceneTransition.main_menu)
	for button in actions.get_children():
		button.disabled = true
		button.mouse_entered.connect(_hover.bind(button, true))
		button.mouse_exited.connect(_hover.bind(button, false))
	_show_record()
	stamp.modulate = Color(SceneTransition.gold, 0)
	folder.modulate.a = 0
	actions.modulate.a = 0
	if SceneTransition.active:
		await SceneTransition.finished
	var intro := AudioSettings.animate(self)
	intro.tween_property(folder, "modulate:a", 1.0, victory_duration * 0.35)
	await intro.finished
	await SceneTransition.stamp_on(stamp, victory_duration * 0.4)
	await AudioSettings.animate(self).tween_property(actions, "modulate:a", 1.0, victory_duration * 0.25).finished
	for button in actions.get_children():
		button.disabled = false
	$Board/Actions/Again.grab_focus()


func _show_record() -> void:
	var courts := GameState.COURTS.size()
	var dealer := GameState.dealer
	$Board/Folder/Court.text = GameState.selected_court.to_upper() + " COMPLETED"
	$Board/Folder/Final.text = str(GameState.last_round_score)
	$Board/Folder/Total.text = str(GameState.total_run_score)
	$Board/Folder/Courts.text = "%d/%d" % [GameState.courts_completed, courts]
	$Board/Folder/Rounds.text = "%d/%d" % [GameState.rounds_completed, courts * GameState.ROUNDS.size()]
	$Board/Folder/Funds.text = "$%d" % dealer.getPoints()
	var row := $Board/Folder/Cards
	for slot in dealer.getClearanceCap():
		var id := dealer.getClearance(slot)
		if id == GameState.EMPTY:
			continue
		var face: Panel = CardFace.instantiate()
		face.custom_minimum_size = Vector2(76, 104)
		face.tooltip_text = GameState.clearance_tooltip(id)
		row.add_child(face)
		Seat.show_clearance(face, id, GameState.CLEARANCES[id])
	$Board/Folder/Empty.visible = row.get_child_count() == 0


func _fit() -> void:
	AudioSettings.fit_board(board, size)


func _hover(button: Button, entered: bool) -> void:
	button.pivot_offset = button.size / 2
	var tween := AudioSettings.animate(button).set_ease(Tween.EASE_OUT).set_trans(Tween.TRANS_QUAD)
	tween.tween_property(button, "scale", Vector2.ONE * 1.06 if entered else Vector2.ONE, 0.10)
