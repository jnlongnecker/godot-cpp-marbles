#pragma once

#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/ref.hpp>
#include <godot_cpp/classes/shape2d.hpp>
#include <set>
#include "MarbleStats.h"
#include "MarblePhysicsState.h"

namespace Marbles
{
    class Marble : public godot::Node2D
    {
        GDCLASS(Marble, godot::Node2D);

    private:
        std::set<godot::StringName> checked_marbles;
        void _apply_friction(double delta);

    public:
        int marble_id;
        godot::Ref<MarbleStats> stats;
        godot::Ref<MarblePhysicsState> physics_state;
        // Can't be a StringName, causes a crash of the extension
        inline static const char *SIGNAL_MARBLE_COLLIDE_MARBLE = "marble_collide_marble";
        inline static const char *SIGNAL_MARBLE_COLLIDE_WALL = "marble_collide_wall";
        inline static const char *SIGNAL_MARBLE_COLLIDE_SHAPE = "marble_collide_shape";
        inline static const char *SIGNAL_MARBLE_STOPPED = "marble_stopped";

        Marble();
        void _enter_tree() override;
        void set_id(int new_id) { marble_id = new_id; }
        godot::Ref<MarbleStats> get_stats() { return stats; }
        void set_stats(godot::Ref<MarbleStats> new_stats) { stats = new_stats; }
        godot::Ref<MarblePhysicsState> get_physics() const;
        void load_physics_state(godot::Ref<MarblePhysicsState> new_state);
        void stop();
        bool tick(double delta);
        void mark_checked(Marble *marble);
        bool collide_boundaries(godot::Vector2 min, godot::Vector2 max);
        bool collide_marble(Marble *other_marble);
        bool collide_shape(godot::Shape2D const &shape);

    protected:
        static void _bind_methods();
    };
}