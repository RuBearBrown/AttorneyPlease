extends Control

@export var sfx_hover: AudioStream
@export var sfx_click: AudioStream

@onready var title_label: Label = $"Game Name"
@onready var buttons: Array[Button] = [] # Auto-collected below
@onready var bg_cards: Node = get_node_or_null("BgCards")

var _time := 0.0
var _title_base_y := 0.0
var _card_base_pos: Array[Vector2] = []
var _audio_player: AudioStreamPlayer


func _ready() -> void:
	resized.connect(_fit_background)
	_fit_background()
	_audio_player = AudioStreamPlayer.new()
	_audio_player.bus = &"SFX"
	add_child(_audio_player)
	AudioManager.play_bgm()

	if title_label:
		_title_base_y = title_label.offset_top
		title_label.pivot_offset = title_label.size * 0.5

	# Find every Button inside the menu automatically and add hover juice
	for node in find_children("*", "Button", true, false):
		var btn := node as Button
		buttons.append(btn)
		btn.pivot_offset = btn.size * 0.5
		btn.mouse_entered.connect(_on_button_hover.bind(btn, true))
		btn.mouse_exited.connect(_on_button_hover.bind(btn, false))
		btn.pressed.connect(func(): AudioManager.play_sfx("play", 1.0, -4.0))

	# Save starting positions for floating background cards
	if bg_cards:
		for child in bg_cards.get_children():
			if child is CanvasItem:
				_card_base_pos.append(child.position)


func _fit_background() -> void:
	$ColorRect.material.set_shader_parameter("aspect", size.x / maxf(size.y, 1.0))


func _process(delta: float) -> void:
	_time += delta

	# Gentle title float & tilt
	if title_label:
		title_label.position.y = size.y * 0.5 + _title_base_y + sin(_time * 1.6) * 5.0
		title_label.rotation = deg_to_rad(sin(_time * 0.9) * 1.5)

	# Slow floating drift on background evidence cards
	if bg_cards:
		var children := bg_cards.get_children()
		for i in children.size():
			if i < _card_base_pos.size() and children[i] is CanvasItem:
				var offset_y := sin(_time * (0.8 + i * 0.15) + i * 1.7) * 10.0
				children[i].position.y = _card_base_pos[i].y + offset_y


func _on_button_hover(btn: Button, entered: bool) -> void:
	var target_scale := Vector2(1.06, 1.06) if entered else Vector2.ONE
	var tween := create_tween().set_ease(Tween.EASE_OUT).set_trans(Tween.TRANS_QUAD)
	tween.tween_property(btn, "scale", target_scale, 0.10)
	if entered:
		AudioManager.play_sfx("play", 1.25, -14.0)


func _play_sfx(stream: AudioStream) -> void:
	if stream != null and _audio_player != null:
		_audio_player.stream = stream
		_audio_player.play()


func _on_start_pressed() -> void:
	SceneTransition.open_case()


func _on_guide_pressed() -> void:
	Guide.open()


func _on_settings_pressed() -> void:
	AudioSettings.popup_centered()


func _on_exit_pressed() -> void:
	get_tree().quit()
