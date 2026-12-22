@tool
extends Control

@export var offer_id: StringName
@export var title := "Expert Witness":
	set(value):
		title = value
		_update_display()
@export_enum("ID CLEARANCE", "TICKET") var category := 0:
	set(value):
		category = value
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
	$Card/Category.text = "ID CLEARANCE" if category == 0 else "TICKET"
	$Card/Title.modulate = ink
	$Card/Category.modulate = ink
	$Card/Art.texture = artwork
	$Card/Title.visible = artwork == null
	$Card/Category.visible = artwork == null
