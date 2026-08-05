#pragma once

#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/variant/typed_array.hpp>
#include "MarbleStateBundle.hpp"
#include "PhysicsEvent.hpp"

using MarbleList = godot::TypedArray<godot::Ref<Marbles::MarbleStateBundle>>;
using EventList = godot::TypedArray<godot::Ref<Marbles::PhysicsEvent>>;

/*
    The TickState holds the complete state data of a tick. The simulation should be able to
    be stepped frame by frame with just the information from the TickState
*/
namespace Marbles
{
    class TickState : public godot::RefCounted
    {
        GDCLASS(TickState, godot::RefCounted);

    public:
        bool all_settled;
        int tick;
        MarbleList marble_data;
        EventList events;

        bool is_settled() const { return all_settled; }
        int get_tick() const { return tick; }
        MarbleList read_data() const { return marble_data; }
        EventList read_events() const { return events; }

        TickState() : all_settled(false), tick(-1), marble_data(MarbleList()), events(EventList()) {};

    protected:
        static void _bind_methods()
        {
            godot::ClassDB::bind_method(godot::D_METHOD("is_settled"), &TickState::is_settled);
            godot::ClassDB::bind_method(godot::D_METHOD("get_tick"), &TickState::get_tick);
            godot::ClassDB::bind_method(godot::D_METHOD("read_data"), &TickState::read_data);
            godot::ClassDB::bind_method(godot::D_METHOD("read_events"), &TickState::read_events);
        }
    };
}