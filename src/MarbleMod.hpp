#pragma once

#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/core/gdvirtual.gen.inc>
#include "Marble.h"

namespace Marbles
{
    class MarbleMod : public godot::Node2D
    {
        GDCLASS(MarbleMod, godot::Node2D);

    private:
        Marble *base_marble;
        int id;

    public:
        void set_id(int registry_id) { id = registry_id; }
        int get_id() { return id; }

        GDVIRTUAL1(on_wall_bounce, Marble *);
        GDVIRTUAL2(on_marble_bounce, Marble *, Marble *);
        GDVIRTUAL1(on_marble_stop, Marble *);
        GDVIRTUAL1(on_marble_effect_enter, Marble *);
        GDVIRTUAL1(on_marble_effect_exit, Marble *);

        void call_on_wall_bounce(Marble *marble)
        {
            GDVIRTUAL_CALL(on_wall_bounce, marble);
        }

        void call_on_marble_bounce(Marble *marble, Marble *other_marble)
        {
            GDVIRTUAL_CALL(on_marble_bounce, marble, other_marble);
        }

        void call_on_marble_stop(Marble *marble)
        {
            GDVIRTUAL_CALL(on_marble_stop, marble);
        }

        void call_on_marble_effect_enter(Marble *marble)
        {
            GDVIRTUAL_CALL(on_marble_effect_enter, marble);
        }

        void call_on_marble_effect_exit(Marble *marble)
        {
            GDVIRTUAL_CALL(on_marble_effect_exit, marble);
        }

        MarbleMod()
        {
            id = -1;
        }

        Marble *read_marble()
        {
            return base_marble;
        }

        void startup(int registry_id, Marble *marble)
        {
            set_id(registry_id);
            base_marble = marble;
        }

        void teardown()
        {
            id = -1;
            base_marble = nullptr;
        }

        void _ready() override
        {
            if (id != -1)
            {
                return;
            }

            godot::print_error("[MarbleMod.hpp] - Marble mod added to a non-marble or was improperly set up, which is invalid. Removing self.");
            queue_free();
        }

    protected:
        static void _bind_methods()
        {
            godot::ClassDB::bind_method(godot::D_METHOD("read_marble"), &MarbleMod::read_marble);
            GDVIRTUAL_BIND(on_wall_bounce);
            GDVIRTUAL_BIND(on_marble_bounce);
            GDVIRTUAL_BIND(on_marble_stop);
            GDVIRTUAL_BIND(on_marble_effect_enter);
            GDVIRTUAL_BIND(on_marble_effect_exit);
        }
    };
}