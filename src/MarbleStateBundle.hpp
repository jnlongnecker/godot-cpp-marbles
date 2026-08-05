#pragma once

#include <godot_cpp/classes/ref.hpp>
#include "MarblePhysicsState.h"
#include "MarbleStats.h"

/*
    The MarbleStateBundle is a packet that describes the complete mutable state
    of a Marble for a given frame
*/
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

        /*
            RefCounted objects MUST be initialized with the .instantiate() method, meaning that the 0 param constructor must
            be public and must exist because .instantiate() will call it. If we want to construct our RefCounted objects with
            "default parameters", then we use a pattern like this to do so
        */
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