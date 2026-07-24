#pragma once

#include <godot_cpp/classes/ref.hpp>
#include "MarblePhysicsState.h"
#include "MarbleStats.h"

namespace Marbles
{
    class MarbleStateBundle : public godot::RefCounted
    {
        GDCLASS(MarbleStateBundle, godot::RefCounted);

    public:
        godot::Ref<MarblePhysicsState> state;
        godot::Ref<MarbleStatSnapshot> stat_snapshot;

        godot::Ref<MarblePhysicsState> get_state()
        {
            return state;
        }
        godot::Ref<MarbleStatSnapshot> get_snapshot()
        {
            return stat_snapshot;
        }
        static godot::Ref<MarbleStateBundle> create(godot::Ref<MarblePhysicsState> const physics_state, godot::Ref<MarbleStatSnapshot> const snapshot)
        {
            godot::Ref<MarbleStateBundle> new_ref;
            new_ref.instantiate();
            new_ref->state = physics_state;
            new_ref->stat_snapshot = snapshot;
            return new_ref;
        }

    protected:
        static void _bind_methods()
        {
            godot::ClassDB::bind_method(godot::D_METHOD("get_state"), &MarbleStateBundle::get_state);
            godot::ClassDB::bind_method(godot::D_METHOD("get_snapshot"), &MarbleStateBundle::get_snapshot);
        }
    };
}