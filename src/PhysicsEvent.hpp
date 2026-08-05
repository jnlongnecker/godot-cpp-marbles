#pragma once

#include <godot_cpp/classes/ref_counted.hpp>

/*
    PhysicsEvents are logs of notable things that happen
    during the physics simulation. They're good to store because it
    allows us to run the simulation to completion on a separate thread
    for performance, but still know when things happened so we can react
    to them in the UI on the right frame
*/
namespace Marbles
{

    class PhysicsEvent : public godot::RefCounted
    {
        GDCLASS(PhysicsEvent, godot::RefCounted);

    public:
        enum PhysicsEventType
        {
            COLLISION,
            BOARD_BOUNCE,
            STOPPED
        };
        int who;
        int with;
        PhysicsEventType did_what;

        int get_who() const { return who; }
        void set_who(const int val) { who = val; }
        int get_with() const { return with; }
        void set_with(const int val) { with = val; }
        PhysicsEventType get_did_what() const { return did_what; }
        void set_did_what(const PhysicsEventType val) { did_what = val; }

    protected:
        static void _bind_methods()
        {
            godot::ClassDB::bind_method(godot::D_METHOD("get_who"), &PhysicsEvent::get_who);
            godot::ClassDB::bind_method(godot::D_METHOD("set_who", "val"), &PhysicsEvent::set_who);
            godot::ClassDB::bind_method(godot::D_METHOD("get_with"), &PhysicsEvent::get_with);
            godot::ClassDB::bind_method(godot::D_METHOD("set_with", "val"), &PhysicsEvent::set_with);
            godot::ClassDB::bind_method(godot::D_METHOD("get_did_what"), &PhysicsEvent::get_did_what);
            godot::ClassDB::bind_method(godot::D_METHOD("set_did_what", "val"), &PhysicsEvent::set_did_what);

            // For more in-depth on properties & enums, see MarbleStats.cpp
            ADD_PROPERTY(godot::PropertyInfo(godot::Variant::INT, "who"), "set_who", "get_who");
            ADD_PROPERTY(godot::PropertyInfo(godot::Variant::INT, "with"), "set_with", "get_with");
            ADD_PROPERTY(godot::PropertyInfo(godot::Variant::INT, "did_what"), "set_did_what", "get_did_what");
            BIND_ENUM_CONSTANT(COLLISION);
            BIND_ENUM_CONSTANT(BOARD_BOUNCE);
            BIND_ENUM_CONSTANT(STOPPED);
        };
    };
}
VARIANT_ENUM_CAST(Marbles::PhysicsEvent::PhysicsEventType);