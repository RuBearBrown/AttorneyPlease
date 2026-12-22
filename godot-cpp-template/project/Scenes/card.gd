extends TextureButton

enum EvidenceType { TESTIMONIAL, DOCUMENTARY, PHYSICAL, FORENSIC, CIRCUMSTANCIAL }

const SHEETS := {
	EvidenceType.TESTIMONIAL: preload("res://image_assets/Testimony.png"),
	EvidenceType.DOCUMENTARY: preload("res://image_assets/DTest.png"),
}
const PLACEHOLDER_SHEET := preload("res://image_assets/placeholderforsuits.png")
const PLACEHOLDER_REGIONS := {
	EvidenceType.PHYSICAL: Rect2(92, 740, 485, 598),
	EvidenceType.FORENSIC: Rect2(684, 740, 485, 598),
	EvidenceType.CIRCUMSTANCIAL: Rect2(389, 1367, 485, 599),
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
	$Placeholder.visible = rank == 6 or not SHEETS.has(evidence_type)
	$Placeholder.self_modulate.a = 1.0 if rank == 6 else 0.0
	$Placeholder/Category.visible = rank == 6
	$Placeholder/Rank.text = "ABCDEF".substr(rank - 1, 1)
	if rank == 6:
		$Placeholder/Category.text = EvidenceType.keys()[evidence_type].left(5).capitalize()
		var paper := GradientTexture2D.new()
		paper.gradient = Gradient.new()
		paper.gradient.colors = PackedColorArray([Color.ANTIQUE_WHITE, Color.WHEAT])
		texture_normal = paper
		texture_hover = paper
		texture_pressed = paper
		return
	if rank < 1 or rank > REGIONS.size():
		return
	if not SHEETS.has(evidence_type):
		texture_normal = _sprite(PLACEHOLDER_SHEET, PLACEHOLDER_REGIONS[evidence_type])
		texture_hover = texture_normal
		texture_pressed = texture_normal
		return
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
