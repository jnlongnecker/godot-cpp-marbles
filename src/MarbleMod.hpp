#pragma once

#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/core/gdvirtual.gen.inc>
#include "Marble.h"

/*
    The idea of the marble mod are nodes that modify the behavior of marbles.
    Since they can react to things that happen in the simulation, the base
    is implemented in cpp so it can be accessed.
*/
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

        // The GDVIRTUAL macro creates a virtual method for overloading in GDScript
        // GDVIRTUAL1 <- 1 refers to number of parameters
        // GDVIRTUALR <- R refers to "returns a value"
        // GDVIRTUALC <- C refers to "constant"
        // These can be combined (GDVIRTUAL1RC, GDVIRTUALC, GDVIRTUALRC, etc)
        GDVIRTUAL1(on_wall_bounce, Marble *);
        GDVIRTUAL2(on_marble_bounce, Marble *, Marble *);
        GDVIRTUAL1(on_marble_stop, Marble *);
        GDVIRTUAL1(on_marble_effect_enter, Marble *);
        GDVIRTUAL1(on_marble_effect_exit, Marble *);

        // This pattern can be used to provide a default implementation of virtual methods
        // In this case, nothing should happen if the virtual method is not implemented in GDScript
        // You can use GDVIRTUAL_IS_OVERRIDDEN(virtual_method_name) to check if this is the case
        // GDVIRTUAL_CALL does nothing if it's not overridden, so it wasn't necessary here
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

        // Done to distinguish from the node lifecyle methods.
        // The MarbleOrchestrator configures these details automatically through the startup() & teardown() methods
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

        // We can check to see if the mod has been properly set up when it's ready to run
        // If it hasn't been set up properly, we can remove it to avoid crashes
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

            // Virtual methods are bound using the GDVIRTUAL_BIND macro
            GDVIRTUAL_BIND(on_wall_bounce, "marble");
            GDVIRTUAL_BIND(on_marble_bounce, "marble", "other_marble");
            GDVIRTUAL_BIND(on_marble_stop, "marble");
            GDVIRTUAL_BIND(on_marble_effect_enter, "marble");
            GDVIRTUAL_BIND(on_marble_effect_exit, "marble");
        }
    };
}