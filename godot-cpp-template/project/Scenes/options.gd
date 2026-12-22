extends ColorRect

@onready var actions := $Panel/Actions


func _ready() -> void:
	actions.get_node("Resume").pressed.connect(_resume)
	actions.get_node("Guide").pressed.connect(Guide.open)
	actions.get_node("Settings").pressed.connect(AudioSettings.popup_centered)
	actions.get_node("Back").pressed.connect(_back)
	actions.get_node("Restart").pressed.connect(_restart)
	AudioSettings.confirmed.connect(_on_settings_confirmed)
	$Confirm.confirmed.connect(_leave)


func _on_settings_confirmed() -> void:
	if visible:
		_resume()


func open(game_over := false) -> void:
	if SceneTransition.active:
		return
	get_tree().paused = true
	show()
	actions.get_node("Title").text = "GAME OVER" if game_over else "OPTIONS"
	for key in ["Resume", "Guide", "Settings"]:
		actions.get_node(key).visible = not game_over
	actions.get_node("Restart").visible = game_over
	actions.get_node("Restart" if game_over else "Resume").grab_focus()


func _resume() -> void:
	hide()
	get_tree().paused = false
	$"../Board/Statistics/Options".grab_focus()


func _back() -> void:
	if actions.get_node("Restart").visible:
		_leave()
	else:
		$Confirm.popup_centered()


func _leave() -> void:
	SceneTransition.main_menu()


func _restart() -> void:
	SceneTransition.open_case(GameState.starting_court)
