extends TextureButton

enum EvidenceType { TESTIMONIAL, DOCUMENTARY, PHYSICAL, FORENSIC, CIRCUMSTANCIAL }

const SHEETS := {
	EvidenceType.TESTIMONIAL: preload("res://image_assets/Testimony.png"),
	EvidenceType.DOCUMENTARY: preload("res://image_assets/Documentary.png"),
	EvidenceType.PHYSICAL: preload("res://image_assets/Physical.png"),
	EvidenceType.FORENSIC: preload("res://image_assets/Forensic.png"),
	EvidenceType.CIRCUMSTANCIAL: preload("res://image_assets/Circumstancial.png"),
}

# Ranks 1-4 share the first two columns. Each pair is closed, then revealed.
const REGIONS := [
	[Rect2(65, 113, 341, 420), Rect2(439, 113, 342, 420)],
	[Rect2(65, 568, 341, 421), Rect2(439, 568, 342, 421)],
	[Rect2(65, 1009, 341, 420), Rect2(439, 1009, 342, 420)],
	[Rect2(65, 1456, 341, 421), Rect2(439, 1456, 342, 421)],
]

# Ranks 5 and 6 are stacked in the last column, with offsets specific to each sheet.
const LAST_RANKS := {
	EvidenceType.TESTIMONIAL: [
		[Rect2(900, 114, 341, 421), Rect2(900, 563, 341, 420)],
		[Rect2(893, 1009, 341, 420), Rect2(892, 1455, 342, 420)],
	],
	EvidenceType.DOCUMENTARY: [
		[Rect2(894, 113, 342, 420), Rect2(896, 562, 341, 421)],
		[Rect2(889, 1011, 341, 420), Rect2(884, 1456, 341, 420)],
	],
	EvidenceType.PHYSICAL: [
		[Rect2(882, 113, 341, 420), Rect2(876, 568, 342, 421)],
		[Rect2(876, 1009, 342, 420), Rect2(874, 1458, 341, 421)],
	],
	EvidenceType.FORENSIC: [
		[Rect2(894, 113, 342, 420), Rect2(894, 567, 342, 420)],
		[Rect2(893, 1005, 341, 421), Rect2(894, 1438, 342, 420)],
	],
	EvidenceType.CIRCUMSTANCIAL: [
		[Rect2(894, 113, 342, 420), Rect2(894, 567, 342, 420)],
		[Rect2(889, 1011, 341, 420), Rect2(889, 1456, 341, 421)],
	],
}

# Unassigned preview slots use negative IDs until the Dealer supplies real IDs.
@export var card_id := -1
@export var lift := 14.0
var rest_y: float
var motion: Tween


func _ready() -> void:
	rest_y = position.y
	toggled.connect(_lift)
	_update_mask()


func set_evidence(evidence_type: EvidenceType, rank: int) -> void:
	if not SHEETS.has(evidence_type) or rank < 1 or rank > 6:
		return
	var sheet: Texture2D = SHEETS[evidence_type]
	var pair: Array = REGIONS[rank - 1] if rank <= 4 else LAST_RANKS[evidence_type][rank - 5]
	texture_normal = _sprite(sheet, pair[0])
	texture_hover = _sprite(sheet, pair[1])
	texture_pressed = texture_hover
	_update_mask()


func _update_mask() -> void:
	var mask := material as ShaderMaterial
	if not mask:
		mask = ShaderMaterial.new()
		mask.shader = preload("res://Scenes/evidence_mask.gdshader")
		material = mask
	mask.set_shader_parameter("closed_region", texture_normal.region)
	mask.set_shader_parameter("open_region", texture_hover.region)


func _sprite(sheet: Texture2D, bounds: Rect2) -> AtlasTexture:
	var sprite := AtlasTexture.new()
	sprite.atlas = sheet
	sprite.region = bounds
	sprite.filter_clip = true
	return sprite


func _lift(selected: bool) -> void:
	if motion:
		motion.kill()
	motion = AudioSettings.animate(self)
	var target := rest_y - lift if selected else rest_y
	motion.tween_property(self, "position:y", target, 0.12).set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_OUT)
