extends Node
var game
var h
var d
var errors = []
var log_file = FileAccess.open("res://Scenes/probe.txt",FileAccess.WRITE)
func report(msg):
	log_file.store_line(str(msg))
	log_file.flush()

func check(ok,msg):
	if not ok and not errors.has(msg):
		errors.append(msg)
		report("FAIL "+msg)

func buy(id):
	var m = GameState.shop
	for k in 20:
		m.generateContent()
		for i in m.getContentSize():
			if m.getContent(i)==id:
				check(m.pickJoker(i,d),"buy "+str(id))
				return
	check(false,"no offer")

func fixture(spec):
	d.returnAllToDeck()
	var need = spec.duplicate()
	while d.getDeckSize():
		d.drawToHand(1)
		var i = d.getHandSize()-1
		var c = d.getHandCard(i)
		var key = (c.getCardLetter()+1)*10+c.getCardType()
		if need.has(key): need.erase(key)
		else: d.discardCard(i)
	check(need.is_empty(),"fixture "+str(need))
	d.returnAllToDeck()
	d.drawToHand()
	for i in 8: h._draw_card(h.cards[i],52)

func sync_hand():
	while h.busy: await get_tree().process_frame
	for i in 8:
		check(h.cards[i].visible and h.cards[i].card_id==d.getHandCard(i).get_instance_id(),"sync")

func _ready():
	process_mode=Node.PROCESS_MODE_ALWAYS
	var tree=get_tree()
	await tree.process_frame
	tree.current_scene=null
	AudioSettings.applied_speed=2.0
	d=GameState.dealer
	tree.root.mode=Window.MODE_WINDOWED
	tree.root.size=Vector2i(920,650)
	var total=0
	for n in 8:
		total+=d.getGoal()
		d.skipRound()
		GameState.complete_level()
	for id in [0,1,2,3,4]: buy(id)
	var funds=d.getPoints()
	d.setGoal(100)
	tree.change_scene_to_file("res://Scenes/game.tscn")
	await tree.scene_changed
	game=tree.current_scene
	h=game.get_node("Board/Hand")
	await sync_hand()
	for n in 4:
		fixture([30,31,22,53,64])
		for i in 5: h.cards[i].button_pressed=true
		h.play.pressed.emit()
		while h.busy and not SceneTransition.active: await tree.process_frame
		report([n+1,game.current.text,SceneTransition.active])
		check(SceneTransition.active==(n==3),"final timing")
	var last=game.current.text.to_int()
	await tree.scene_changed
	await SceneTransition.finished
	var v=tree.current_scene
	check(v.name=="Victory","final scene")
	while v.get_node("Board/Actions/Menu").disabled: await tree.process_frame
	check(GameState.total_run_score==total+last and funds+last==d.getPoints(),"stats")
	check(v.get_node("Board/Folder/Cards").get_child_count()==5,"cards")
	await RenderingServer.frame_post_draw
	tree.root.get_texture().get_image().save_png("res://Scenes/probe_final.png")
	v.get_node("Board/Actions/Menu").pressed.emit()
	v.get_node("Board/Actions/Again").pressed.emit()
	await tree.scene_changed
	await SceneTransition.finished
	check(tree.current_scene.name=="MainMenu" and not tree.paused,"menu")
	report(["DONE",errors])

