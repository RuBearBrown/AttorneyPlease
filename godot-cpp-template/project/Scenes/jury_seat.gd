@tool
extends Control

# Keep a Clearance's paper and ink consistent when it moves between slots.
const PALETTE := [
	[Color("d6c49e"), Color("604c33")],
	[Color("c9bfd5"), Color("5f4a72")],
	[Color("e3c4a9"), Color("883e34")],
	[Color("dfc58c"), Color("715325")],
	[Color("b8c9b6"), Color("30594c")],
	[Color("b9cbd6"), Color("314e66")],
	[Color("dbb5b4"), Color("763440")],
]

const CLEARANCE_TEXTURES := [
	preload("res://image_assets/clearance-sprites/papertrail.png"),
	preload("res://image_assets/clearance-sprites/clearanceforensic.png"),
	preload("res://image_assets/clearance-sprites/eyewitness.png"),
	preload("res://image_assets/clearance-sprites/undeniable.png"),
	preload("res://image_assets/clearance-sprites/circumstantial.png"),
	preload("res://image_assets/clearance-sprites/statueoflimit.png"),
	preload("res://image_assets/clearance-sprites/lastminute.png"),
]

@export var offer_id: StringName
@export var title := "Expert Witness":
	set(value):
		title = value
		_update_display()
@export var price := 5:
	set(value):
		price = value
		_update_display()
@export var paper := Color("d6c49e"):
	set(value):
		paper = value
		_update_display()
@export var ink := Color("604c33"):
	set(value):
		ink = value
		_update_display()
@export var artwork: Texture2D:
	set(value):
		artwork = value
		_update_display()


func _ready() -> void:
	_update_display()


func _update_display() -> void:
	if not is_node_ready():
		return
	$Price/Amount.text = "$%d" % price
	$Card.self_modulate = paper
	$Card/Title.text = title
	$Card/Category.text = "ID CLEARANCE"
	$Card/Title.modulate = ink
	$Card/Category.modulate = ink
	$Card/Art.texture = artwork
	$Card/Title.visible = artwork == null
	$Card/Category.visible = artwork == null
	if str(offer_id).is_valid_int() and int(str(offer_id)) in range(PALETTE.size()):
		show_clearance($Card, int(str(offer_id)), title)


static func show_clearance(face: Panel, id: int, title_text: String) -> void:
	face.self_modulate = PALETTE[id][0]
	var label: Label = face.get_node("Title")
	label.modulate = PALETTE[id][1]
	face.get_node("Category").modulate = label.modulate
	label.text = title_text.replace(" ", "\n")
	var font := label.get_theme_font("font")
	var size_px := 11
	while size_px > 8 and font.get_multiline_string_size(label.text, HORIZONTAL_ALIGNMENT_CENTER, -1, size_px).x > label.size.x:
		size_px -= 1
	label.add_theme_font_size_override("font_size", size_px)
	face.get_node("Art").texture = CLEARANCE_TEXTURES[id]
	face.get_node("Art").show()
	face.get_node("Title").hide()
	face.get_node("Category").hide()
	face.self_modulate = Color.WHITE
