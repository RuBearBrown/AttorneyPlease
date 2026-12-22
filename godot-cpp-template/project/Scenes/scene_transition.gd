extends CanvasLayer

signal finished

const GAME := "res://Scenes/game.tscn"
const SHOP := "res://Scenes/shop.tscn"
const MENU := "res://Scenes/main_menu.tscn"
const VICTORY := "res://Scenes/victory.tscn"

@export_group("Timing")
@export_range(0.01, 1.0, 0.01, "suffix:s") var fade_in := 0.16
@export_range(0.01, 1.0, 0.01, "suffix:s") var fade_out := 0.16
@export_range(0.4, 4.0, 0.05, "suffix:s") var opened_duration := 1.30
@export_range(0.4, 4.0, 0.05, "suffix:s") var recess_duration := 1.20
@export_range(0.4, 4.0, 0.05, "suffix:s") var resumed_duration := 0.90
@export_range(0.4, 4.0, 0.05, "suffix:s") var advanced_duration := 1.80
@export_range(0.4, 4.0, 0.05, "suffix:s") var lost_duration := 0.80
@export_group("Presentation")
@export_range(1.0, 2.0, 0.05) var stamp_scale := 1.55
@export_range(-15, 15, 1, "suffix:°") var stamp_rotation := -6.0
@export_range(0.0, 0.3, 0.01) var stamp_bounce := 0.09
@export_range(0, 450, 5, "suffix:px") var panel_distance := 135.0
@export_range(0.0, 1.0, 0.01) var dim_opacity := 0.78
@export var curtain_color := Color("102a27")
@export var gold := Color("f9d384")
@export var ink := Color("a93329")

var active := false
@onready var veil: ColorRect = $Veil
@onready var board: Control = $Veil/Board
@onready var folder: Control = $Veil/Board/Folder
@onready var stamp: Label = $Veil/Board/Folder/Stamp
@onready var tiers: Control = $Veil/Board/Folder/Tiers


func _ready() -> void:
	hide()
	veil.resized.connect(_fit)
	AudioSettings.scale_changed.connect(_fit)
	_fit()


func _fit() -> void:
	AudioSettings.fit_board(board, veil.size)


func _input(_event: InputEvent) -> void:
	if active:
		get_viewport().set_input_as_handled()


func open_case(court: String = GameState.COURTS[0]) -> void:
	_present(GAME, opened_duration, "CASE FILE", court.to_upper() + " " + GameState.ROUNDS[0], "CASE OPENED", court)


func recess() -> void:
	if active or GameState.run_finished:
		return
	GameState.shop.beginVisit()
	_present(SHOP, recess_duration, "CASE WON", "COURT RECESS", "Earned: $%d" % GameState.last_round_score)


func resume_court() -> void:
	var headline := "COURT ADVANCED" if GameState.advanced_tier else "COURT RESUMED"
	var duration := advanced_duration if GameState.advanced_tier else resumed_duration
	_present(GAME, duration, headline, GameState.court_title(), "TARGET SCORE: %d" % GameState.dealer.getGoal())


func case_lost() -> void:
	await _present("", lost_duration, "CASE FILE", GameState.court_title(), "CASE LOST")


func victory() -> void:
	if GameState.run_finished:
		_present(VICTORY)


func main_menu() -> void:
	_present(MENU)


func stamp_on(mark: Label, duration: float) -> void:
	mark.pivot_offset = mark.size / 2
	mark.rotation_degrees = stamp_rotation
	mark.scale = Vector2.ONE * stamp_scale
	mark.modulate.a = 0.0
	var tween := AudioSettings.animate(self)
	tween.tween_property(mark, "scale", Vector2.ONE * (1.0 - stamp_bounce), duration * 0.65).set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_IN)
	tween.parallel().tween_property(mark, "modulate:a", 1.0, duration * 0.5)
	tween.tween_property(mark, "scale", Vector2.ONE, duration * 0.35)
	await tween.finished


func _present(path: String, duration := 0.0, heading := "", title := "", detail := "", new_court := "") -> void:
	if active:
		return
	active = true
	get_tree().paused = true
	var dim := path == SHOP or path.is_empty()
	veil.color = curtain_color
	veil.color.a = 0.0
	folder.hide()
	show()
	_fit()
	await AudioSettings.animate(self).tween_property(veil, "color:a", dim_opacity if dim else 1.0, fade_out).finished

	if duration > 0:
		var advanced := path == GAME and new_court.is_empty() and GameState.advanced_tier
		var stamped := not new_court.is_empty() or path.is_empty()
		folder.get_node("Heading").text = heading
		folder.get_node("Title").text = title
		folder.get_node("Detail").text = detail
		folder.get_node("Detail").visible = not stamped
		stamp.visible = stamped
		stamp.text = detail if stamped else ""
		stamp.modulate = Color(ink, 0.0)
		tiers.visible = advanced
		if advanced:
			for i in GameState.COURTS.size():
				var tier := tiers.get_child(i)
				tier.get_node("Name").text = GameState.COURTS[i].to_upper()
				tier.modulate = gold if GameState.COURTS[i] == GameState.selected_court else Color("91a69b")
		folder.get_node("Title").position.y = 71 if advanced else 98
		folder.get_node("Detail").position.y = 248 if advanced else 198
		var center := (board.size - folder.size) / 2
		folder.position = center + Vector2(0, panel_distance)
		folder.modulate.a = 0.0
		folder.show()
		var span := maxf(0.25, duration - fade_out - fade_in)
		var enter := AudioSettings.animate(self).set_parallel()
		enter.tween_property(folder, "position", center, span * 0.30).set_trans(Tween.TRANS_CUBIC).set_ease(Tween.EASE_OUT)
		enter.tween_property(folder, "modulate:a", 1.0, span * 0.25)
		await enter.finished
		if stamped:
			await stamp_on(stamp, span * 0.30)
		var leave := AudioSettings.animate(self)
		leave.tween_interval(span * (0.24 if stamped else 0.54))
		leave.tween_property(folder, "modulate:a", 0.0, span * 0.16)
		if path == SHOP:
			leave.parallel().tween_property(veil, "color:a", 1.0, span * 0.16)
		await leave.finished
		folder.hide()

	if not path.is_empty():
		if not new_court.is_empty():
			GameState.start_run(new_court)
		var status := get_tree().change_scene_to_file(path)
		if status == OK:
			await get_tree().scene_changed
		else:
			push_error("Scene change failed: " + path)
	await AudioSettings.animate(self).tween_property(veil, "color:a", 0.0, fade_in).finished
	hide()
	get_tree().paused = false
	active = false
	finished.emit()
