@tool
extends Control

const INK := [Color("ad2636"), Color("2259ac"), Color("b44b04"), Color("7838a6"), Color("177446")]
const LETTERS := "TDPFC"

@export_range(1, 6) var rank := 1:
	set(value):
		rank = value
		_refresh()
@export_enum("Testimonial", "Documentary", "Physical", "Forensic", "Circumstantial") var suit := 0:
	set(value):
		suit = value
		_refresh()


func _ready() -> void:
	_refresh()


func _refresh() -> void:
	if not is_node_ready():
		return
	$Rank.text = str(rank)
	$Suit.text = LETTERS[suit]
	$Rank.modulate = INK[suit]
	$Suit.modulate = INK[suit]
	queue_redraw()


func _draw() -> void:
	var paper := Color("fff4d8")
	for inset in [0, 3]:
		var color: Color = INK[suit] if inset == 0 else paper
		draw_rect(Rect2(inset, inset + 4, size.x - 2 * inset, size.y - 2 * inset - 8), color)
		draw_rect(Rect2(inset + 4, inset, size.x - 2 * inset - 8, size.y - 2 * inset), color)
