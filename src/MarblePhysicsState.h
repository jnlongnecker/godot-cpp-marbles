#pragma once

#include <godot_cpp/variant/vector2.hpp>
#include <godot_cpp/classes/ref_counted.hpp>

/*
    The MarblePhysicsState handles the low-level physics details like
    the forces acting on the marble, its mass, position, velocity, and
    provides APIs to manipulate the physics
*/
namespace Marbles
{

    struct MarblePhysicsState : public godot::RefCounted
    {
        GDCLASS(MarblePhysicsState, godot::RefCounted);

    public:
        enum PhysicsState
        {
            IDLE,
            MOVING,
            DISABLED
        };
        godot::Vector2 position;
        godot::Vector2 velocity;
        godot::Vector2 forces;
        PhysicsState state;
        double rotation;
        double spin;
        double mass;

        // Functions
        godot::Vector2 get_position() const;
        void set_position(godot::Vector2 const &new_position);
        void add_to_position(godot::Vector2 const &adjustment);
        void sub_from_position(godot::Vector2 const &adjustment);
        void set_mass(double new_mass);
        void apply_force(godot::Vector2 const &force);
        bool tick();
        void stop();
        void disable();
        void enable();
        godot::Ref<MarblePhysicsState> copy();

        MarblePhysicsState();
        static godot::Ref<MarblePhysicsState> with_mass(double starting_mass);

    protected:
        static void _bind_methods();
    };
}

VARIANT_ENUM_CAST(Marbles::MarblePhysicsState::PhysicsState);