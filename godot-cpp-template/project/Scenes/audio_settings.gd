extends ConfirmationDialog

signal scale_changed

const SPEEDS := [0.5, 1.0, 1.5, 2.0]
@onready var levels := $Layout/Tabs/Audio
@onready var display_mode: OptionButton = $Layout/Tabs/Display/Mode
@onready var zoom: HSlider = $Layout/Tabs/Display/Scale
@onready var speed: OptionButton = $Layout/Tabs/Gameplay/Speed
var applied_scale := 100.0
var applied_speed := 1.0
var animations: Array[Tween] = []

const PATH := "user://audio.cfg"
const DEFAULTS := {"Master": 100, "Music": 70, "SFX": 80}
var preferences := ConfigFile.new()


func _ready() -> void:
	if preferences.load(PATH) != OK:
		preferences.clear()
	for bus in DEFAULTS:
		var slider: HSlider = levels.get_node(bus)
		var label: Label = levels.get_node(bus + "Label")
		slider.value_changed.connect(_show_percent.bind(label, label.text))
		slider.value_changed.connect(_apply_bus_volume.bind(bus))
		_show_percent(slider.value, label, label.text)
	display_mode.add_item("Windowed")
	display_mode.add_item("Fullscreen")
	for rate in SPEEDS:
		speed.add_item("%.1fx" % rate)
	zoom.value_changed.connect(_show_percent.bind($Layout/Tabs/Display/ScaleLabel, "UI Scale"))
	_load_controls()
	_apply_settings(false)
	confirmed.connect(_apply_settings)
	canceled.connect(_load_controls)
	$Layout/Defaults.pressed.connect(_restore_defaults)
	_connect_ui_sounds(self)


func _connect_ui_sounds(node: Node) -> void:
	for child in node.get_children():
		if child is BaseButton:
			if not child.pressed.is_connected(_play_ui_tick):
				child.pressed.connect(_play_ui_tick)
		_connect_ui_sounds(child)


func _play_ui_tick() -> void:
	AudioManager.play_sfx("tick", 1.0, 0.0)


func _show_percent(value: float, label: Label, caption: String) -> void:
	label.text = "%s   %d%%" % [caption, value]
	
func _apply_bus_volume(value: float, bus: String) -> void:
	var index := AudioServer.get_bus_index(bus)
	if index == -1:
		push_warning("AudioSettings: missing bus '%s'" % bus)
		return
	var percent := int(value)
	AudioServer.set_bus_mute(index, percent == 0)
	AudioServer.set_bus_volume_linear(index, percent / 100.0)
	preferences.set_value("audio", bus, percent)
	preferences.save(PATH)


func _load_controls() -> void:
	for bus in DEFAULTS:
		var value = preferences.get_value("audio", bus, DEFAULTS[bus])
		if typeof(value) != TYPE_INT or value < 0 or value > 100:
			value = DEFAULTS[bus]
		levels.get_node(bus).value = value
	var initial_mode := int(ProjectSettings.get_setting("display/window/size/mode") == Window.MODE_FULLSCREEN)
	display_mode.select(_setting("mode", initial_mode, 0, 1))
	zoom.value = _setting("scale", 100, 80, 120)
	_show_percent(zoom.value, $Layout/Tabs/Display/ScaleLabel, "UI Scale")
	speed.select(_setting("speed", 1, 0, SPEEDS.size() - 1))


func _restore_defaults() -> void:
	for bus in DEFAULTS:
		levels.get_node(bus).value = DEFAULTS[bus]
	display_mode.select(0)
	zoom.value = 100
	speed.select(1)


func _setting(key: String, fallback: int, low: int, high: int) -> int:
	var value = preferences.get_value("settings", key, fallback)
	return value if typeof(value) == TYPE_INT and value >= low and value <= high else fallback


func _apply_settings(save := true) -> void:
	for bus in DEFAULTS:
		var percent: int = int(levels.get_node(bus).value)
		var index := AudioServer.get_bus_index(bus)
		AudioServer.set_bus_mute(index, percent == 0)
		AudioServer.set_bus_volume_linear(index, percent / 100.0)
		preferences.set_value("audio", bus, percent)
	applied_scale = zoom.value
	applied_speed = SPEEDS[speed.selected]
	var root_window := get_tree().root
	var desired := Window.MODE_FULLSCREEN if display_mode.selected else Window.MODE_WINDOWED
	if root_window.mode != desired:
		root_window.mode = desired
	scale_changed.emit()
	for animation in animations:
		if animation.is_valid():
			animation.set_speed_scale(applied_speed)
	if save:
		preferences.set_value("settings", "mode", display_mode.selected)
		preferences.set_value("settings", "scale", int(zoom.value))
		preferences.set_value("settings", "speed", speed.selected)
		if preferences.save(PATH) != OK:
			push_warning("Unable to save settings.")


func animate(node: Node) -> Tween:
	animations = animations.filter(func(t: Tween): return t.is_valid())
	var animation := node.create_tween().set_speed_scale(applied_speed)
	animations.append(animation)
	return animation


func fit_board(board: Control, area: Vector2) -> void:
	# Reserve enough room for 120% without cropping the fixed card layout.
	var ratio := minf(area.x / board.size.x, area.y / board.size.y) * applied_scale / zoom.max_value
	board.scale = Vector2.ONE * ratio
	board.position = (area - board.size * ratio) / 2 - board.pivot_offset * (1.0 - ratio)
