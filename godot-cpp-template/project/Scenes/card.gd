extends TextureButton

# Unassigned preview slots use negative IDs until the Dealer supplies real IDs.
@export var card_id := -1
@export var lift := 14.0
var rest_y: float
var motion: Tween


func _ready() -> void:
	rest_y = position.y
	toggled.connect(_lift)


func _lift(selected: bool) -> void:
	if motion:
		motion.kill()
	motion = create_tween()
	var target := rest_y - lift if selected else rest_y
	motion.tween_property(self, "position:y", target, 0.12).set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_OUT)
