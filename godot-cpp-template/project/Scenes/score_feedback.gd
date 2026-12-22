extends Node

@export_group("Current Score")
@export_range(1, 5000, 1, "or_greater") var normal_speed := 180.0
@export_range(1, 100, 1, "or_greater") var minimum_speed := 6.0
@export_range(1, 500, 1, "or_greater") var slowdown_distance := 40
@export_range(1, 5000, 1, "or_greater") var post_target_speed := 260.0
@export_range(0.1, 5.0, 0.05, "suffix:s") var max_count_duration := 1.45
@export_range(0.0, 0.3, 0.01, "suffix:s") var min_segment_duration := 0.10
@export_range(0.05, 1.0, 0.01, "suffix:s") var highlight_duration := 0.36

@export_group("ID Clearance")
@export_range(0.1, 1.0, 0.01, "suffix:s") var activation_duration := 0.48
@export_range(1.0, 1.3, 0.01) var bounce_scale := 1.10
@export_range(1, 6) var outline_width := 3
@export_range(12, 28) var label_size := 19
@export_range(0, 48) var label_lift := 16

const GOLD := Color("ffda76")
const BLUE := Color("78c7ff")
const RED := Color("ff8078")

@onready var board: Control = $"../Board"
@onready var current: Label = board.get_node("Statistics/CurrentScore/Contents/Value")
@onready var calculation: Control = board.get_node("Statistics/Calculation")
# The Dealer advances its goal before the last play finishes animating.
@onready var target: int = GameState.dealer.getGoal()


func _display(value: float) -> void:
	current.text = str(floori(value))


func _approach(elapsed: float, start: int, speed: float, slope: float) -> void:
	# Integrate speed = minimum + slope * remaining distance.
	_display(start + speed * (1.0 - exp(-slope * elapsed)) / slope)


func _reach_target() -> void:
	current.text = str(target)
	current.modulate = GOLD


func count_to(total: int) -> void:
	var start := current.text.to_int()
	if total <= start:
		current.text = str(total)
		return

	var near_start := clampi(target - slowdown_distance, start, total)
	var near_end := clampi(target, start, total)
	var normal_time := (near_start - start) / normal_speed
	var post_time := (total - near_end) / post_target_speed
	var slope := maxf(0.0, (normal_speed - minimum_speed) / slowdown_distance)
	var entry_speed := normal_speed - slope * (near_start - (target - slowdown_distance))
	var near_time := (near_end - near_start) / normal_speed
	if near_end > near_start and slope > 0.0:
		var exit_speed := entry_speed - slope * (near_end - near_start)
		near_time = log(entry_speed / exit_speed) / slope

	# Compress long stretches first so even large awards retain suspense.
	var slow_budget := minf(maxf(near_time, min_segment_duration), max_count_duration * 0.75) if near_time > 0 else 0.0
	var fast_budget := max_count_duration - slow_budget
	# Keep small awards visible even at high playback speeds.
	if normal_time > 0:
		normal_time = maxf(normal_time, min_segment_duration)
	if post_time > 0:
		post_time = maxf(post_time, min_segment_duration)
	if normal_time + post_time > fast_budget:
		normal_time = clampf(fast_budget * normal_time / (normal_time + post_time),
			minf(normal_time, fast_budget / 2), fast_budget - minf(post_time, fast_budget / 2))
		post_time = fast_budget - normal_time
	var count := AudioSettings.animate(self)
	if normal_time > 0:
		count.tween_method(_display, float(start), float(near_start), normal_time)
	if near_time > 0:
		if slope > 0:
			count.tween_method(_approach.bind(near_start, entry_speed, slope), 0.0, near_time, slow_budget)
		else:
			count.tween_method(_display, float(near_start), float(near_end), slow_budget)
	var crossing := start < target and total >= target
	if crossing:
		count.tween_callback(_reach_target)
		count.tween_property(current, "modulate", Color.WHITE, highlight_duration).set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_IN)
	if post_time > 0:
		if crossing:
			count.parallel()
		count.tween_method(_display, float(near_end), float(total), post_time)
	await count.finished
	current.text = str(total)


func show_activations(events: Array) -> void:
	for event in events:
		var slot: TextureButton = board.get_node("IDClearance").slots[event.slot]
		var amount := String.num(event.amount, 4).trim_suffix(".0")
		match event.kind:
			"score":
				await _pulse(slot, "+" + amount + " Score", BLUE, "Score/Contents/Value")
			"mult":
				await _pulse(slot, "+" + amount + " Mult", RED, "Multiplier/Contents/Value")
			"multiply":
				await _pulse(slot, "x" + amount + " Mult", GOLD, "Multiplier/Contents/Value")


func show_final_bonuses(events: Array, result: Label) -> void:
	for event in events:
		var slot: TextureButton = board.get_node("IDClearance").slots[event.slot]
		var amount := String.num(event.amount, 4).trim_suffix(".0")
		await _pulse(slot, "x" + amount + " Final Score", GOLD, "../HandTotal")
		result.text = str(event.after)
		result.scale = Vector2.ONE * bounce_scale
		var pop := AudioSettings.animate(self)
		pop.tween_property(result, "scale", Vector2.ONE, activation_duration * 0.45).set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_OUT)
		pop.tween_interval(activation_duration * 0.35)
		await pop.finished


func _pulse(slot: TextureButton, caption: String, color: Color, destination: String) -> void:
	var card: Control = slot.get_node("Card")
	var old_pivot := card.pivot_offset
	var old_scale := card.scale
	card.pivot_offset = card.size / 2
	var border := StyleBoxFlat.new()
	border.draw_center = false
	border.border_color = GOLD
	border.set_border_width_all(outline_width)
	border.set_corner_radius_all(6)
	var outline := Panel.new()
	outline.mouse_filter = Control.MOUSE_FILTER_IGNORE
	outline.add_theme_stylebox_override("panel", border)
	card.add_child(outline)
	outline.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)

	var label := Label.new()
	label.name = "ClearanceBonus"
	label.mouse_filter = Control.MOUSE_FILTER_IGNORE
	label.z_index = 10
	label.text = caption
	label.add_theme_font_override("font", calculation.get_node("FirstPlayBonus").get_theme_font("font"))
	label.add_theme_font_size_override("font_size", label_size)
	label.add_theme_color_override("font_color", color)
	label.add_theme_color_override("font_outline_color", Color("14232a"))
	label.add_theme_constant_override("outline_size", 5)
	board.add_child(label)
	label.reset_size()
	var inverse := board.get_global_transform().affine_inverse()
	var source := inverse * slot.get_global_transform() * Vector2(slot.size.x / 2, slot.size.y)
	var receiver: Control = calculation.get_node(destination)
	var goal := inverse * receiver.get_global_transform() * (receiver.size / 2)
	label.position = source - Vector2(label.size.x / 2, 0)
	label.pivot_offset = label.size / 2

	var duration := activation_duration
	var pulse := AudioSettings.animate(self).set_parallel()
	pulse.tween_property(card, "scale", old_scale * bounce_scale, duration * 0.25).set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_OUT)
	pulse.tween_property(card, "scale", old_scale, duration * 0.35).from(old_scale * bounce_scale).set_delay(duration * 0.25)
	pulse.tween_property(outline, "modulate:a", 0.0, duration * 0.5).set_delay(duration * 0.5)
	var lifted := label.position - Vector2(0, label_lift)
	pulse.tween_property(label, "position", lifted, duration * 0.35).set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_OUT)
	pulse.tween_property(label, "position", goal - label.size / 2, duration * 0.55).from(lifted).set_delay(duration * 0.45).set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_IN)
	pulse.tween_property(label, "modulate:a", 0.0, duration * 0.2).set_delay(duration * 0.8)
	await pulse.finished
	card.scale = old_scale
	card.pivot_offset = old_pivot
	# Remove the effect before the next slot starts in the same frame.
	outline.free()
	label.free()
