#pragma once

#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/ref.hpp>
#include <godot_cpp/classes/shape2d.hpp>
#include <set>
#include <functional>
#include "MarbleStats.h"
#include "MarblePhysicsState.h"

/*
    The Marble is the node that works with all the details of being a marble
*/
namespace Marbles
{
    class Marble : public godot::Node2D
    {
        GDCLASS(Marble, godot::Node2D);

    private:
        std::set<godot::StringName> checked_marbles;
        void _apply_friction(double delta);

    public:
        godot::Ref<MarbleStats> stats;
        godot::Ref<MarblePhysicsState> physics_state;

        void _enter_tree() override;
        godot::Ref<MarbleStats> get_stats() { return stats; }
        void set_stats(godot::Ref<MarbleStats> new_stats) { stats = new_stats; }
        godot::Ref<MarblePhysicsState> get_physics() const;
        void load_physics_state(godot::Ref<MarblePhysicsState> new_state);
        void stop();
        bool tick(double delta);
        void mark_checked(Marble *marble);
        bool collide_boundaries(godot::Vector2 min, godot::Vector2 max);
        bool collide_marble(Marble *other_marble);

    protected:
        static void _bind_methods();
    };
}