extends Node

# Matched to your exact .mp3 filenames in res://Audio/
var sfx_streams := {
	"discard": preload("res://Audio/discard.mp3"),
	"folder": preload("res://Audio/opening folder.mp3"),
	"play": preload("res://Audio/played hand.mp3"),
	"buy": preload("res://Audio/buy joker.mp3"),
	"tick": preload("res://Audio/mult tick.mp3"),
	"win": preload("res://Audio/markguilty.mp3"),
	"lose": preload("res://Audio/losing.mp3"),
}

var bgm_stream: AudioStream = preload("res://Audio/game music.mp3")
var bgm_player: AudioStreamPlayer

func _ready() -> void:
	process_mode = Node.PROCESS_MODE_ALWAYS
	bgm_player = AudioStreamPlayer.new()
	bgm_player.bus = "Music"
	bgm_player.volume_db = -8.0
	add_child(bgm_player)

func play_bgm(stream: AudioStream = null) -> void:
	var target = stream if stream else bgm_stream
	if bgm_player.stream == target and bgm_player.playing:
		return
	bgm_player.stream = target
	bgm_player.play()

func stop_bgm() -> void:
	bgm_player.stop()

func play_sfx(sound_name: String, pitch: float = 1.0, volume_db: float = 0.0) -> void:
	if not sfx_streams.has(sound_name):
		push_warning("AudioManager: unknown SFX '%s'" % sound_name)
		return

	var player := AudioStreamPlayer.new()
	player.stream = sfx_streams[sound_name]
	player.bus = "SFX"
	player.pitch_scale = pitch
	player.volume_db = volume_db
	add_child(player)
	player.play()
	player.finished.connect(player.queue_free)

# Reused folder sound with slight variation for hover vs. select
func play_folder_hover() -> void:
	play_sfx("folder", randf_range(0.95, 1.05), -14.0)

func play_folder_select() -> void:
	play_sfx("folder", 1.0, 0.0)
