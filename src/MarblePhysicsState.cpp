#include "MarblePhysicsState.h"

godot::Vector2 Marbles::MarblePhysicsState::get_position() const
{
    return position;
}

void Marbles::MarblePhysicsState::set_position(godot::Vector2 const &new_position)
{
    position = new_position;
}

void Marbles::MarblePhysicsState::add_to_position(godot::Vector2 const &adjustment)
{
    position += adjustment;
}

void Marbles::MarblePhysicsState::sub_from_position(godot::Vector2 const &adjustment)
{
    position -= adjustment;
}

void Marbles::MarblePhysicsState::set_mass(double newMass)
{
    mass = newMass;
}

void Marbles::MarblePhysicsState::apply_force(godot::Vector2 const &force)
{
    forces += force;
    state = PhysicsState::MOVING;
}

// Returns true if the marble has just stopped, false otherwise
bool Marbles::MarblePhysicsState::tick()
{
    // If the physics are idle or disabled, it's not moving and we don't need to
    // perform any logic
    if (state == PhysicsState::IDLE || state == PhysicsState::DISABLED)
    {
        return false;
    }
    godot::Vector2 acceleration = forces / mass;
    velocity += acceleration;
    position += velocity;
    forces.x = forces.y = 0;
    if (velocity.length_squared() == 0)
    {
        stop();
        return true;
    }
    return false;
}

void Marbles::MarblePhysicsState::stop()
{
    velocity.x = velocity.y = 0;
    state = PhysicsState::IDLE;
}

void Marbles::MarblePhysicsState::disable()
{
    velocity.x = velocity.y = 0;
    forces.x = forces.y = 0;
    state = PhysicsState::DISABLED;
}

void Marbles::MarblePhysicsState::enable()
{
    state = PhysicsState::IDLE;
}

// We provide a way to create a copy of the current physics state
// This lets us store the physics state at a current point in time as a snapshot
// without accidentally changing the current instance
godot::Ref<Marbles::MarblePhysicsState> Marbles::MarblePhysicsState::copy()
{
    godot::Ref<Marbles::MarblePhysicsState> copy;
    copy.instantiate();
    copy->velocity = godot::Vector2{velocity.x, velocity.y};
    copy->position = godot::Vector2{position.x, position.y};
    copy->forces = godot::Vector2{forces.x, forces.y};
    copy->state = state;
    copy->rotation = rotation;
    copy->spin = spin;
    copy->mass = mass;

    return copy;
}

Marbles::MarblePhysicsState::MarblePhysicsState()
{
    position = godot::Vector2{0, 0};
    velocity = godot::Vector2{0, 0};
    forces = godot::Vector2{0, 0};
    state = PhysicsState::IDLE;
    rotation = 0;
    spin = 0;
    mass = 1;
}

godot::Ref<Marbles::MarblePhysicsState> Marbles::MarblePhysicsState::with_mass(double starting_mass)
{
    godot::Ref<Marbles::MarblePhysicsState> state_ref;
    state_ref.instantiate();
    state_ref->mass = starting_mass;
    return state_ref;
}

void Marbles::MarblePhysicsState::_bind_methods()
{
    godot::ClassDB::bind_method(godot::D_METHOD("get_position"), &Marbles::MarblePhysicsState::get_position);
    godot::ClassDB::bind_method(godot::D_METHOD("set_position", "new_position"), &Marbles::MarblePhysicsState::set_position);
    godot::ClassDB::bind_method(godot::D_METHOD("add_to_position", "adjustment"), &Marbles::MarblePhysicsState::add_to_position);
    godot::ClassDB::bind_method(godot::D_METHOD("sub_from_position", "adjustment"), &Marbles::MarblePhysicsState::sub_from_position);
    godot::ClassDB::bind_method(godot::D_METHOD("set_mass", "new_mass"), &Marbles::MarblePhysicsState::set_mass);
    godot::ClassDB::bind_method(godot::D_METHOD("apply_force", "force"), &Marbles::MarblePhysicsState::apply_force);
    godot::ClassDB::bind_method(godot::D_METHOD("tick"), &Marbles::MarblePhysicsState::tick);
    godot::ClassDB::bind_method(godot::D_METHOD("stop"), &Marbles::MarblePhysicsState::stop);
    godot::ClassDB::bind_method(godot::D_METHOD("disable"), &Marbles::MarblePhysicsState::disable);
    godot::ClassDB::bind_method(godot::D_METHOD("enable"), &Marbles::MarblePhysicsState::enable);
    BIND_ENUM_CONSTANT(IDLE);
    BIND_ENUM_CONSTANT(MOVING);
    BIND_ENUM_CONSTANT(DISABLED);
}
