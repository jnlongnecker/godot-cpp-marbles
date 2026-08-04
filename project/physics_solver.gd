extends Node2D
class_name PhysicsSolver

@export var board_poly: Polygon2D
@export var marbles: Array[MarbleOrchestrator]
@export var shooters: Array[Shooter]

var tick: int
var projection: PhysicsProjection

# Called when the node enters the scene tree for the first time.
func _ready():
	tick = 0
	var min_bounds = board_poly.position + board_poly.polygon[0]
	var max_bounds = board_poly.position + board_poly.polygon[2]
	projection = PhysicsProjection.create(marbles, min_bounds, max_bounds)
	projection.start_physics_thread(0.01666666, 0)
	_set_signal_handlers()

func _set_signal_handlers():
	for s in shooters:
		s.broadcast_physics_input.connect(_on_physics_input)

# Called every frame. 'delta' is the elapsed time since the previous frame.
func _physics_process(_delta):
	tick += 1
	var state := projection.read_tick(tick)
	_apply_tick_state(state)

func _on_physics_input(evt: PhysicsInputEvent):
	print("Shot event received!")
	projection.want_physics_input(evt, tick)

func _apply_tick_state(state: TickState):
	if state == null:
		print("Somehow, tick ", tick, " read null. Skipping...")
		return
	var physics_data := state.read_data();
	for i in range(0, physics_data.size()):
		var bundle: MarbleStateBundle = physics_data[i]
		var marble: Marble = marbles[i].get_marble()
		marble.position = bundle.get_state().get_position()
