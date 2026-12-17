extends Control

var paper: Texture2D
var progress := 0.0


func _ready() -> void:
	mouse_filter = MOUSE_FILTER_IGNORE
	z_index = 2


func feed(value: float) -> void:
	progress = value
	queue_redraw()


func _draw() -> void:
	var blade := size.y * (1.0 - minf(progress / 0.62, 1.0))
	var source := paper.get_size() / size
	if blade > 0:
		var intact := Vector2(size.x, blade)
		draw_texture_rect_region(paper, Rect2(Vector2.ZERO, intact), Rect2(Vector2.ZERO, intact * source))
	var strip_width := size.x / 10.0
	for i in 10:
		var fall := pow(progress, 2) * (48 + (i * 17) % 49)
		var origin := Vector2(i * strip_width, blade)
		var strip := Vector2(strip_width - 1.0, size.y - blade)
		var drift := Vector2((i - 4.5) * progress * 2, fall)
		var tint := Color(1, 1, 1, 1.0 - smoothstep(0.50, 1.0, progress))
		draw_texture_rect_region(paper, Rect2(origin + drift, strip), Rect2(origin * source, strip * source), tint)
	if progress < 0.65:
		draw_rect(Rect2(-1, blade - 3, size.x + 2, 6), Color("#18212a"))
		draw_rect(Rect2(0, blade - 2, size.x, 2), Color("#d0dcd6"))
