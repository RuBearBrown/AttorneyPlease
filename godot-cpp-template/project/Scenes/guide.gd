extends AcceptDialog

const Hand := preload("res://Scenes/hand.gd")
const Seat := preload("res://Scenes/jury_seat.gd")


func open() -> void:
	popup_centered_clamped(Vector2i(780, 540), 0.9)


func _ready() -> void:
	var hands := $"Tabs/HAND TYPES/Entries"
	for i in Hand.HAND_NAMES.size():
		var heading: Label = hands.get_node("Hand%d" % i)
		heading.text = "%s  (%s)    %.1fx" % [Hand.HAND_NAMES[i], heading.text, GameState.dealer.getHandMultiplier(i)]
	var clearances := $"Tabs/ID CLEARANCES/Entries"
	for i in GameState.CLEARANCES.size():
		var row := clearances.get_node("Clearance%d" % i)
		row.get_node("Art").texture = Seat.CLEARANCE_TEXTURES[i]
		row.get_node("Text/Name").text = "%s    /    %s" % [GameState.CLEARANCES[i], GameState.clearance_trigger(i)]
		row.get_node("Text/Effect").text = GameState.EFFECTS[i]
		_connect_ui_sounds(self)


func _connect_ui_sounds(node: Node) -> void:
	for child in node.get_children():
		if child is BaseButton:
			child.pressed.connect(func(): AudioManager.play_sfx("tick", 1.0, -6.0))
		_connect_ui_sounds(child)
