extends MarbleMod
class_name Shooter

enum ShooterState { IDLE, SHOOTING }
var state: ShooterState
var can_shoot: bool

signal broadcast_physics_input(input: PhysicsInputEvent)

func _ready():
	can_shoot = true

func projection_vector() -> Vector2:
	if state != ShooterState.SHOOTING: 
		return Vector2.ZERO
	var marble: Marble = read_marble()
	return (marble.global_position - get_global_mouse_position()).normalized()

func _input(event):
	if !can_shoot: return
	if event is InputEventMouseButton:
		var mouse_event := event as InputEventMouseButton
		if mouse_event.button_index == MouseButton.MOUSE_BUTTON_RIGHT:
			state = ShooterState.IDLE
			print("Idling, cancel clicked!")
			return
		if mouse_event.button_index != MouseButton.MOUSE_BUTTON_LEFT: return
		if mouse_event.pressed:
			var marble: Marble = read_marble()
			var distance := marble.global_position.distance_to(get_global_mouse_position())
			var base_stats : MarbleStats = read_marble().stats
			var size = base_stats.get(MarbleStats.STAT_SIZE)
			if distance <= size:
				print("Shooting!")
				state = ShooterState.SHOOTING
		elif mouse_event.is_released() and state == ShooterState.SHOOTING:
			print("Shot!")
			var base_stats : MarbleStats = read_marble().stats
			var shot_power = base_stats.get(MarbleStats.STAT_SHOT_POWER)
			var evt := PhysicsInputEvent.create_force_only(0, projection_vector() * shot_power)
			broadcast_physics_input.emit(evt)
			state = ShooterState.IDLE
			can_shoot = true
