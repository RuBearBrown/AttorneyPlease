extends Control

const CardFace := preload("res://Scenes/clearance_card.tscn")
const JurySeat := preload("res://Scenes/jury_seat.gd")

var slots: Array[TextureButton] = []
var chosen := -1


func _ready() -> void:
	for child in get_children():
		if child is TextureButton:
			child.pressed.connect(_choose.bind(slots.size()))
			slots.append(child)
			var face: Panel = CardFace.instantiate()
			face.mouse_filter = Control.MOUSE_FILTER_IGNORE
			child.add_child(face)
			face.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	refresh()


func refresh() -> void:
	chosen = -1
	for i in slots.size():
		var slot := slots[i]
		slot.visible = i < GameState.dealer.getClearanceCap()
		slot.tooltip_text = ""
		if slot.visible:
			var id := GameState.dealer.getClearance(i)
			var face: Panel = slot.get_node("Card")
			face.visible = id != GameState.EMPTY
			slot.get_node("Outline").visible = not face.visible
			if face.visible:
				slot.tooltip_text = GameState.clearance_tooltip(id)
				JurySeat.show_clearance(face, id, GameState.CLEARANCES[id])
			slot.modulate = Color.WHITE


func _choose(index: int) -> void:
	if chosen == -1:
		if GameState.dealer.getClearance(index) != GameState.EMPTY:
			chosen = index
			slots[index].modulate = Color("ffdc88")
		return
	if chosen != index:
		GameState.dealer.switchClearance(chosen, index)
	refresh()
