extends TextureButton

enum EvidenceType { TESTIMONIAL, DOCUMENTARY, PHYSICAL, FORENSIC, CIRCUMSTANCIAL }

# Make sure these exact lowercase filenames match your files in image_assets/
const SHEETS := {
	EvidenceType.TESTIMONIAL: preload("res://image_assets/testimonial.png"),
	EvidenceType.DOCUMENTARY: preload("res://image_assets/documentary.png"),
	EvidenceType.PHYSICAL: preload("res://image_assets/physical.png"),
	EvidenceType.FORENSIC: preload("res://image_assets/forensic.png"),
	EvidenceType.CIRCUMSTANCIAL: preload("res://image_assets/circumstancial.png"),
}

const COLS := 6
const ROWS := 2

# Unassigned preview slots use negative IDs until the Dealer supplies real IDs.
@export var card_id := -1
@export var lift := 14.0
var rest_y: float
var motion: Tween


func _ready() -> void:
	rest_y = position.y
	toggled.connect(_lift)
	# Clear his white-background removal shader since your sheets are already transparent
	material = null


func set_evidence(evidence_type: EvidenceType, rank: int) -> void:
	if not SHEETS.has(evidence_type) or rank < 1 or rank > 6:
		return
	var sheet: Texture2D = SHEETS[evidence_type]
	var cell_w := sheet.get_width() / float(COLS)
	var cell_h := sheet.get_height() / float(ROWS)
	var col := rank - 1

	# Row 0 (y = 0) = closed folder; Row 1 (y = cell_h) = open folder
	var closed_rect := Rect2(col * cell_w, 0.0, cell_w, cell_h)
	var open_rect := Rect2(col * cell_w, cell_h, cell_w, cell_h)

	texture_normal = _sprite(sheet, closed_rect)
	texture_hover = _sprite(sheet, open_rect)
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
