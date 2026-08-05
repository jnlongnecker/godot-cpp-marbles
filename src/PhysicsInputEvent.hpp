#pragma once

#include <godot_cpp/classes/ref.hpp>
#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/variant/vector2.hpp>
#include <optional>

// In case you're unfamiliar with c++, this allows us to set an alias for a type.
// It's handy when the type is really long, like it is here. All it does is
// replace instances of the left-hand side with the right-hand side
using vec2_o = std::optional<godot::Vector2>;

/*
    PhysicsInputEvents allow us to log when the user has made some input into the simulation.
    We can collect this from GDScript and re-run our simluation with the new input. You can
    also do some nice stuff like saving the input & when it happens to completely re-create
    game sessions and build debugging tools to step through frame-by-frame in the simulation
    playback to track down nasty bugs
*/
namespace Marbles
{
    class PhysicsInputEvent : public godot::RefCounted
    {
        GDCLASS(PhysicsInputEvent, godot::RefCounted);

    public:
        int who;
        vec2_o force;
        vec2_o position_override;

        /*
            For RefCounted objects, the no parameter constructor MUST be public. We can create helpers to
            properly construct parametered instances
        */
        PhysicsInputEvent() : who(-1), force(std::nullopt), position_override(std::nullopt) {};
        static godot::Ref<PhysicsInputEvent> create(int const who_id, godot::Vector2 const force, godot::Vector2 const position)
        {
            vec2_o optional_force = force;
            vec2_o optional_position = position;
            godot::Ref<PhysicsInputEvent> event_ref;
            event_ref.instantiate();
            event_ref->who = who_id;
            event_ref->force = optional_force;
            event_ref->position_override = optional_position;
            return event_ref;
        }
        static godot::Ref<PhysicsInputEvent> create_force_only(int const who_id, godot::Vector2 const &force)
        {
            vec2_o optional_force = force;
            vec2_o optional_position = std::nullopt;
            godot::Ref<PhysicsInputEvent> event_ref;
            event_ref.instantiate();
            event_ref->who = who_id;
            event_ref->force = optional_force;
            event_ref->position_override = optional_position;
            return event_ref;
        }
        static godot::Ref<PhysicsInputEvent> create_position_only(int const who_id, godot::Vector2 const position)
        {
            vec2_o optional_force = std::nullopt;
            vec2_o optional_position = position;
            godot::Ref<PhysicsInputEvent> event_ref;
            event_ref.instantiate();
            event_ref->who = who_id;
            event_ref->force = optional_force;
            event_ref->position_override = optional_position;
            return event_ref;
        }

    protected:
        static void _bind_methods()
        {
            // Static methods use a slightly different binding method
            godot::ClassDB::bind_static_method(
                "PhysicsInputEvent",
                godot::D_METHOD("create", "who_id", "force", "position"),
                &PhysicsInputEvent::create);
            godot::ClassDB::bind_static_method(
                "PhysicsInputEvent",
                godot::D_METHOD("create_position_only", "who_id", "position"),
                &PhysicsInputEvent::create_position_only);
            godot::ClassDB::bind_static_method(
                "PhysicsInputEvent",
                godot::D_METHOD("create_force_only", "who_id", "force"),
                &PhysicsInputEvent::create_force_only);
        }
    };
}