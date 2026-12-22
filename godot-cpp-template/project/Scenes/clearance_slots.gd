extends Control

var slots: Array[TextureButton] = []
var chosen := -1


func _ready() -> void:
	for child in get_children():
		if child is TextureButton:
			child.pressed.connect(_choose.bind(slots.size()))
			slots.append(child)
			var label := Label.new()
			label.name = "Name"
			label.mouse_filter = Control.MOUSE_FILTER_IGNORE
			label.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
			label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
			label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
			label.add_theme_font_size_override("font_size", 11)
			child.add_child(label)
			label.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	refresh()


func refresh() -> void:
	chosen = -1
	for i in slots.size():
		var slot := slots[i]
		slot.visible = i < GameState.dealer.getClearanceCap()
		if slot.visible:
			var id := GameState.dealer.getClearance(i)
			var title: String = "" if id == GameState.EMPTY else GameState.CLEARANCES[id]
			slot.get_node("Name").text = title
			slot.tooltip_text = title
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
