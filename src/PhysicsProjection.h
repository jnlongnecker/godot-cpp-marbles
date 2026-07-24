#pragma once

#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/variant/typed_array.hpp>
#include <godot_cpp/variant/typed_dictionary.hpp>
#include <godot_cpp/classes/thread.hpp>
#include <godot_cpp/classes/semaphore.hpp>
#include <unordered_map>
#include <vector>
#include "Marble.h"
#include "TickState.hpp"
#include "PhysicsInputEvent.hpp"

namespace Marbles
{
    class PhysicsProjection : public godot::RefCounted
    {
        GDCLASS(PhysicsProjection, godot::RefCounted);

    public:
        // Signal handlers
        inline const static char *HANDLER_MARBLE_COLLIDE_MARBLE = "_on_marble_collide_marble";
        inline const static char *HANDLER_MARBLE_COLLIDE_WALL = "_on_marble_collide_wall";
        inline const static char *HANDLER_MARBLE_STOPPED = "_on_marble_stopped";

        // Public State
        bool running;
        bool has_unread_state();

        // Functions
        void start_physics_thread(double delta, int from_tick);
        void end_physics_thread();
        godot::Ref<TickState> read_tick(int tick);
        godot::Ref<TickState> tick_physics(double delta, int tick);
        void want_physics_input(godot::Ref<PhysicsInputEvent> const evt, int at_tick);
        void want_bulk_physics_input(godot::TypedArray<godot::Ref<PhysicsInputEvent>> const &evts, int at_tick);
        void update_marble_list(godot::TypedArray<Marble> const &marbles);
        godot::TypedArray<godot::Ref<TickState>> project(double delta, int steps = std::numeric_limits<int>::max());
        void set_to(godot::Ref<TickState> state, int on_tick);

        static godot::Ref<PhysicsProjection> create(godot::TypedArray<Marble> marbles, godot::Vector2 board_min, godot::Vector2 board_max)
        {
            godot::Ref<PhysicsProjection> projection;
            projection.instantiate();
            projection->update_marble_list(marbles);
            godot::print_line("Initialized list with ", projection->marbles.size(), " marbles");
            projection->board_max = board_max;
            projection->board_min = board_min;
            godot::print_line("Board Max: ", board_max, " | Board Min: ", board_min);
            return projection;
        }
        PhysicsProjection();

    private:
        // Threading Data
        godot::Ref<godot::Thread> working_thread;
        godot::Ref<godot::Semaphore> gate;
        bool kill_thread;

        // Physics Data
        std::vector<Marble> marbles;
        godot::Vector2 board_min;
        godot::Vector2 board_max;
        double default_delta;

        // Tick Data
        std::unordered_map<int, std::vector<godot::Ref<PhysicsInputEvent>>> input_events;
        std::vector<godot::Ref<TickState>> computed_tick_states;
        godot::Ref<TickState> curr_state;
        int projection_starting_tick;
        int min_tick;
        int max_tick;
        int max_tick_index;
        int max_read_tick;

        // Functions
        void _physics_projection_thread();
        void _load_tick_state(int index);
        void _apply_input_events(std::vector<godot::Ref<PhysicsInputEvent>> const &events);

    protected:
        void _on_marble_stopped(Marble *marble);
        void _on_marble_collide_marble(Marble *m1, Marble *m2);
        void _on_marble_collide_wall(Marble *marble);
        static void _bind_methods();
    };
}