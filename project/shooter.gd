extends Node2D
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
	return (global_position - get_global_mouse_position()).normalized()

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
			var distance := global_position.distance_to(get_global_mouse_position())
			if distance <= 40:
				print("Shooting!")
				state = ShooterState.SHOOTING
		elif mouse_event.is_released() and state == ShooterState.SHOOTING:
			print("Shot!")
			var evt := PhysicsInputEvent.create_force_only(0, projection_vector() * 4.5)
			broadcast_physics_input.emit(evt)
			state = ShooterState.IDLE
			can_shoot = true
