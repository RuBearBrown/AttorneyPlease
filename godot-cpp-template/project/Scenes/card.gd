extends TextureButton

enum EvidenceType { TESTIMONIAL, DOCUMENTARY, PHYSICAL, FORENSIC, CIRCUMSTANCIAL }

const SHEETS := {
	EvidenceType.TESTIMONIAL: preload("res://image_assets/testimonial.png"),
	EvidenceType.DOCUMENTARY: preload("res://image_assets/Documentary.png"),
	EvidenceType.PHYSICAL: preload("res://image_assets/Physical.png"),
	EvidenceType.FORENSIC: preload("res://image_assets/Forensic.png"),
	EvidenceType.CIRCUMSTANCIAL: preload("res://image_assets/Circumstancial.png"),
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
	mouse_entered.connect(func():
		if not disabled:
			AudioManager.play_folder_hover()
	)
	_update_mask()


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
	AudioManager.play_folder_select()
	if motion:
		motion.kill()
	motion = AudioSettings.animate(self)
	var target := rest_y - lift if selected else rest_y
	motion.tween_property(self, "position:y", target, 0.12).set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_OUT)
