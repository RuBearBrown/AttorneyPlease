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
	if not paper or size.x <= 0.0 or size.y <= 0.0:
		return

	# Unwrap AtlasTexture so shredding only uses that single card's region
	var tex: Texture2D = paper
	var src_origin := Vector2.ZERO
	var src_size := paper.get_size()
	if paper is AtlasTexture:
		var atlas := paper as AtlasTexture
		tex = atlas.atlas
		src_origin = atlas.region.position
		src_size = atlas.region.size

	var blade := size.y * (1.0 - minf(progress / 0.62, 1.0))
	var scale_ratio := src_size / size

	if blade > 0:
		var intact := Vector2(size.x, blade)
		draw_texture_rect_region(
			tex,
			Rect2(Vector2.ZERO, intact),
			Rect2(src_origin, intact * scale_ratio)
		)

	var strip_width := size.x / 10.0
	for i in 10:
		var fall := pow(progress, 2) * (48 + (i * 17) % 49)
		var origin := Vector2(i * strip_width, blade)
		var strip := Vector2(strip_width - 1.0, size.y - blade)
		var drift := Vector2((i - 4.5) * progress * 2, fall)
		var tint := Color(1, 1, 1, 1.0 - smoothstep(0.50, 1.0, progress))
		draw_texture_rect_region(
			tex,
			Rect2(origin + drift, strip),
			Rect2(src_origin + origin * scale_ratio, strip * scale_ratio),
			tint
		)

	if progress < 0.65:
		draw_rect(Rect2(-1, blade - 3, size.x + 2, 6), Color("#18212a"))
		draw_rect(Rect2(0, blade - 2, size.x, 2), Color("#d0dcd6"))
