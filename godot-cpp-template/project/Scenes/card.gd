extends TextureButton

enum EvidenceType { TESTIMONIAL, DOCUMENTARY, PHYSICAL, FORENSIC, CIRCUMSTANCIAL }

const SHEETS := {
	EvidenceType.TESTIMONIAL: preload("res://image_assets/Testimony.png"),
	EvidenceType.DOCUMENTARY: preload("res://image_assets/DTest.png"),
}
# Both sheets share these closed/open bounds, ordered A through E.
const REGIONS := [
	[Rect2(64, 112, 342, 421), Rect2(439, 112, 342, 421)],
	[Rect2(64, 568, 342, 421), Rect2(439, 568, 342, 421)],
	[Rect2(64, 1009, 342, 420), Rect2(439, 1009, 342, 420)],
	[Rect2(64, 1456, 342, 421), Rect2(439, 1456, 342, 421)],
	[Rect2(912, 554, 342, 421), Rect2(912, 1009, 342, 420)],
]

# Unassigned preview slots use negative IDs until the Dealer supplies real IDs.
@export var card_id := -1
@export var lift := 14.0
var rest_y: float
var motion: Tween


func _ready() -> void:
	rest_y = position.y
	toggled.connect(_lift)


func set_evidence(evidence_type: EvidenceType, rank: int) -> void:
	if rank < 1 or rank > REGIONS.size():
		return
	# Use Eyewitness artwork until this suit has its own sheet.
	if not SHEETS.has(evidence_type):
		evidence_type = EvidenceType.TESTIMONIAL
		rank = 5
	var sheet: Texture2D = SHEETS[evidence_type]
	var pair: Array = REGIONS[rank - 1]
	texture_normal = _sprite(sheet, pair[0])
	texture_hover = _sprite(sheet, pair[1])
	texture_pressed = texture_hover


func _sprite(sheet: Texture2D, bounds: Rect2) -> AtlasTexture:
	var sprite := AtlasTexture.new()
	sprite.atlas = sheet
	sprite.region = bounds
	sprite.filter_clip = true
	return sprite


func _lift(selected: bool) -> void:
	if motion:
		motion.kill()
	motion = create_tween()
	var target := rest_y - lift if selected else rest_y
	motion.tween_property(self, "position:y", target, 0.12).set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_OUT)
