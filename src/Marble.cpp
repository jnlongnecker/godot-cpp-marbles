#include "Marble.h"
#include <algorithm>

void Marbles::Marble::_apply_friction(double delta)
{
    if (physics_state->state != Marbles::MarblePhysicsState::MOVING)
    {
        return;
    }

    double friction_unit = stats->get(Marbles::MarbleStats::STAT_FRICTION) * delta;
    godot::Vector2 vel_normalized = physics_state->velocity.normalized();
    double vel_magnitude = physics_state->velocity.length();
    godot::Vector2 vec_friction = vel_normalized * (vel_magnitude > friction_unit ? friction_unit : vel_magnitude);
    physics_state->apply_force(-vec_friction);
}

Marbles::Marble::Marble()
{
}

// At this point, values from the editor will have been populated if they will ever
void Marbles::Marble::_enter_tree()
{
    if (stats == nullptr)
    {
        stats.instantiate();
        stats->set(Marbles::MarbleStats::STAT_MASS, 1);
    }
    double mass = stats->get(Marbles::MarbleStats::STAT_MASS);
    physics_state = Marbles::MarblePhysicsState::with_mass(mass);
    checked_marbles = std::set<godot::StringName>();
    physics_state->position = get_position();

    stats->print_debug();
    godot::print_line("Starting at position ", get_position());
}

godot::Ref<Marbles::MarblePhysicsState> Marbles::Marble::get_physics() const
{
    return physics_state;
}

void Marbles::Marble::load_physics_state(godot::Ref<Marbles::MarblePhysicsState> new_state)
{
    physics_state = new_state->copy();
}

void Marbles::Marble::stop()
{
    physics_state->stop();
}

bool Marbles::Marble::tick(double delta)
{
    if (physics_state->state == Marbles::MarblePhysicsState::DISABLED)
    {
        return true;
    }

    checked_marbles.clear();
    _apply_friction(delta);
    return physics_state->tick();
}

void Marbles::Marble::mark_checked(Marble *marble)
{
    checked_marbles.insert(marble->get_name());
}

bool Marbles::Marble::collide_boundaries(godot::Vector2 min, godot::Vector2 max)
{
    double radius = stats->get(Marbles::MarbleStats::STAT_SIZE);
    godot::Vector2 pos = physics_state->position;
    godot::Vector2 new_pos = physics_state->position;
    bool collision = false;
    if (pos.x - radius < min.x || pos.x + radius > max.x)
    {
        godot::Vector2 collision_force = godot::Vector2{-2 * physics_state->velocity.x, 0};
        new_pos.x = std::clamp<double>(pos.x, min.x + radius, max.x - radius);
        physics_state->apply_force(collision_force);
        collision = true;
    }
    if (pos.y - radius < min.y || pos.y + radius > max.y)
    {
        godot::Vector2 collision_force = godot::Vector2{0, -2 * physics_state->velocity.x};
        new_pos.y = std::clamp<double>(pos.y, min.y + radius, max.y - radius);
        physics_state->apply_force(collision_force);
        collision = true;
    }
    physics_state->set_position(new_pos);
    return collision;
}

bool Marbles::Marble::collide_marble(Marbles::Marble *other_marble)
{
    if (checked_marbles.find(other_marble->get_name()) == checked_marbles.end())
    {
        return false;
    }
    else
    {
        other_marble->mark_checked(this);
        mark_checked(other_marble);
    }

    // Get basic info
    double my_mass = stats->get(Marbles::MarbleStats::STAT_MASS);
    double their_mass = other_marble->stats->get(Marbles::MarbleStats::STAT_MASS);
    double my_radius = stats->get(Marbles::MarbleStats::STAT_SIZE);
    double their_radius = other_marble->stats->get(Marbles::MarbleStats::STAT_SIZE);

    // Check distance from each other
    godot::Vector2 vec_dist = other_marble->physics_state->position - physics_state->position;
    double dist = vec_dist.length();
    // In this case, they're too far away to have collided
    if (dist > their_radius + my_radius)
    {
        return false;
    }

    // Calculate relative velocities
    double len_my_velocity = physics_state->velocity.length();
    double len_their_velocity = other_marble->physics_state->velocity.length();
    double velocity_sum = len_my_velocity + len_their_velocity;
    double my_vel_ratio = velocity_sum == 0 ? 1 : len_my_velocity / velocity_sum;
    double their_vel_ratio = 1 - my_vel_ratio;
    godot::Vector2 vec_relative = physics_state->velocity - other_marble->physics_state->velocity;

    // Get normal and snap positions
    godot::Vector2 vec_collision_normal = vec_dist.normalized();
    double overlap = their_radius + my_radius - dist;

    physics_state->sub_from_position(vec_collision_normal * (overlap * my_vel_ratio));
    other_marble->physics_state->sub_from_position(vec_collision_normal * (overlap * their_vel_ratio));

    // Calculate impulse & apply forces
    double speed = vec_relative.dot(vec_collision_normal);
    if (speed < 0) // Already moving apart
        return false;

    double impulse = 2 * speed / (my_mass + their_mass);
    physics_state->apply_force(impulse * their_mass * -vec_collision_normal);
    other_marble->physics_state->apply_force(impulse * my_mass * -vec_collision_normal);

    // Emit signal
    emit_signal(SIGNAL_MARBLE_COLLIDE_MARBLE, this, other_marble);
    return true;
}

void Marbles::Marble::_bind_methods()
{
    godot::ClassDB::bind_method(godot::D_METHOD("set_id", "marble_id"), &Marbles::Marble::set_id);
    godot::ClassDB::bind_method(godot::D_METHOD("get_physics"), &Marbles::Marble::get_physics);
    godot::ClassDB::bind_method(godot::D_METHOD("get_stats"), &Marbles::Marble::get_stats);
    godot::ClassDB::bind_method(godot::D_METHOD("set_stats", "new_stats"), &Marbles::Marble::set_stats);
    godot::ClassDB::bind_method(godot::D_METHOD("stop"), &Marbles::Marble::stop);
    godot::ClassDB::bind_method(godot::D_METHOD("tick", "delta"), &Marbles::Marble::tick);
    godot::ClassDB::bind_method(godot::D_METHOD("collide_boundaries", "bounds_min", "bounds_max"), &Marbles::Marble::collide_boundaries);
    godot::ClassDB::bind_method(godot::D_METHOD("collide_marble", "other_marble"), &Marbles::Marble::collide_marble);
    // godot::ClassDB::bind_method(godot::D_METHOD("collide_shape", "other_shape"), &Marbles::Marble::collide_shape);

    ADD_PROPERTY(godot::PropertyInfo(godot::Variant::OBJECT, "stats", godot::PROPERTY_HINT_RESOURCE_TYPE, "MarbleStats"), "set_stats", "get_stats");

    ADD_SIGNAL(godot::MethodInfo(Marble::SIGNAL_MARBLE_COLLIDE_WALL, godot::PropertyInfo(godot::Variant::OBJECT, "marble")));
    ADD_SIGNAL(godot::MethodInfo(Marble::SIGNAL_MARBLE_COLLIDE_MARBLE, godot::PropertyInfo(godot::Variant::OBJECT, "marble"), godot::PropertyInfo(godot::Variant::OBJECT, "other_marble")));
    // ADD_SIGNAL(godot::MethodInfo(Marble::SIGNAL_MARBLE_COLLIDE_SHAPE, godot::PropertyInfo(godot::Variant::OBJECT, "marble"), godot::PropertyInfo(godot::Variant::OBJECT, "shape")));
    ADD_SIGNAL(godot::MethodInfo(Marble::SIGNAL_MARBLE_STOPPED, godot::PropertyInfo(godot::Variant::OBJECT, "marble")));
}
