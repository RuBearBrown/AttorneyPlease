extends Node

signal court_advanced
signal run_completed

const COURTS := ["City Court", "High Court", "Supreme Court"]
const ROUNDS := ["I", "II", "III"]

const CLEARANCES := [
	"Paper Trail", "Forensic Doctrine", "Eyewitness Standard", "Undeniable",
	"Circumstancial Web", "Stature of Limitations", "Last Minute Objection",
]
const EMPTY := 7

var dealer: Dealer
var shop: Shop
var starting_court: String = COURTS[0]
var selected_court: String = COURTS[0]
var round_index := 0
var run_finished := false
var last_round_score := 0


func _ready() -> void:
	start_run()


func start_run(court: String = COURTS[0]) -> void:
	if dealer:
		remove_child(dealer)
		remove_child(shop)
		dealer.queue_free()
		shop.queue_free()
	dealer = Dealer.new()
	shop = Shop.new()
	add_child(dealer)
	add_child(shop)
	starting_court = court
	last_round_score = 0
	selected_court = court
	round_index = 0
	run_finished = false


func court_title() -> String:
	return selected_court.to_upper() + " " + ROUNDS[round_index]


func complete_level() -> void:
	if run_finished:
		return

	if round_index + 1 < ROUNDS.size():
		round_index += 1
	else:
		var next_court := COURTS.find(selected_court) + 1
		if next_court == COURTS.size():
			run_finished = true
			run_completed.emit()
			return
		selected_court = COURTS[next_court]
		round_index = 0
	court_advanced.emit()
