extends Control


# Called when the node enters the scene tree for the first time.
func _ready() -> void:
	pass # Replace with function body.


# Called every frame. 'delta' is the elapsed time since the previous frame.
func _process(delta: float) -> void:
	pass


func _on_back_pressed() -> void:
	get_tree().change_scene_to_file("res://Scenes/main_menu.tscn")


func _on_Ccourt_pressed() -> void:
	GameState.selected_court = "City Court"
	get_tree().change_scene_to_file("res://Scenes/game.tscn")


func _on_Hcourt_pressed() -> void:
	GameState.selected_court = "High Court"
	get_tree().change_scene_to_file("res://Scenes/game.tscn")


func _on_Scourt_pressed() -> void:
	GameState.selected_court = "Supreme Court"
	get_tree().change_scene_to_file("res://Scenes/game.tscn")
