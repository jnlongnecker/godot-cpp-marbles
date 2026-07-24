#pragma once

#include <godot_cpp/classes/node2d.hpp>
#include "Marble.h"

namespace Marbles
{
    class MarbleMod : public godot::Node2D
    {
        GDCLASS(MarbleMod, Node2D);

    public:
        virtual void on_wall_bounce(Marble *marble) {}
        virtual void on_marble_bounce(Marble *my_marble, Marble *other_marble) {}
        virtual void on_marble_stop(Marble *my_marble) {}
        virtual void on_marble_effect_enter(Marble *my_marble) {}
        virtual void on_marble_effect_exit(Marble *my_marble) {}

    protected:
        static void _bind_methods()
        {
        }
    };
}