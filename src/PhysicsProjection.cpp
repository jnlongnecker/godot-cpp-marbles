#include "PhysicsProjection.h"
#include <algorithm>

using namespace Marbles;

bool PhysicsProjection::has_unread_state()
{
    return max_tick > max_read_tick;
}

void Marbles::PhysicsProjection::start_physics_thread(double delta, int from_tick)
{
    gate.instantiate();
    working_thread.instantiate();
    max_tick_index = 0;
    min_tick = from_tick;
    max_tick = from_tick;
    godot::print_line("Ticking initial physics state");
    godot::Ref<TickState> state_0 = tick_physics(0, from_tick);
    computed_tick_states.push_back(state_0);

    working_thread->start(callable_mp(this, &Marbles::PhysicsProjection::_physics_projection_thread), godot::Thread::PRIORITY_NORMAL);
}

void Marbles::PhysicsProjection::end_physics_thread()
{
    kill_thread = true;
    gate->post();
    if (working_thread.is_valid())
    {
        working_thread->wait_to_finish();
    }
}

godot::Ref<TickState> Marbles::PhysicsProjection::read_tick(int tick)
{
    // Clamp the tick to read to the available ticks
    if (tick < min_tick)
    {
        return computed_tick_states[0];
    }
    if (tick > max_tick)
    {
        return computed_tick_states[max_tick_index];
    }

    int offset = tick - min_tick;
    if (tick > max_read_tick)
    {
        max_read_tick = tick;
    }
    return computed_tick_states[offset];
}

godot::Ref<TickState> Marbles::PhysicsProjection::tick_physics(double delta, int tick)
{
    // TODO - Does this even need to exist?
    // Load specific tick to ensure we're projecting from the right place
    // if (tick < min_tick)
    // {
    //     _load_tick_state(0);
    // }
    // else if (tick < max_tick)
    // {
    //     int offset = tick - min_tick;
    //     _load_tick_state(std::max<int>(offset - 1, 0));
    // }

    // Apply any input events occurring this tick
    if (input_events.find(tick) != input_events.end())
    {
        const std::vector<godot::Ref<PhysicsInputEvent>> evts_this_tick = input_events[tick];
        _apply_input_events(evts_this_tick);
    }

    // Run physics
    bool all_settled = true;
    curr_state.instantiate();
    curr_state->tick = tick;
    for (int i = 0; i < marbles.size(); i++)
    {
        Marble *marble = &marbles[i];
        if (marble->tick(delta))
        {
            _on_marble_stopped(marble);
        }
        if (marble->physics_state->state != MarblePhysicsState::MOVING)
        {
            curr_state->marble_data.append(MarbleStateBundle::create(marble->physics_state->copy(), marble->stats->get_snapshot()));
            continue;
        }
        if (marble->collide_boundaries(board_min, board_max))
        {
            _on_marble_collide_wall(marble);
        }
        // for (int j = i; j < marbles.size(); j++)
        // {
        //     Marble *other_marble = &marbles[j];
        //     if (other_marble->physics_state->state == MarblePhysicsState::DISABLED)
        //     {
        //         continue;
        //     }
        //     if (marble->collide_marble(other_marble))
        //     {
        //         _on_marble_collide_marble(marble, other_marble);
        //     }
        // }
        curr_state->marble_data.append(MarbleStateBundle::create(marble->physics_state->copy(), marble->stats->get_snapshot()));
        if (marble->physics_state->velocity.length_squared() != 0)
        {
            all_settled = false;
        }
    }

    curr_state->all_settled = all_settled;
    return curr_state;
}

void Marbles::PhysicsProjection::want_physics_input(godot::Ref<PhysicsInputEvent> const evt, int const at_tick)
{
    std::vector<godot::Ref<PhysicsInputEvent>> evts;
    if (input_events.find(at_tick) == input_events.end())
    {
        evts = std::vector<godot::Ref<PhysicsInputEvent>>();
    }
    else
    {
        evts = input_events.at(at_tick);
    }
    evts.push_back(evt);
    input_events.insert_or_assign(at_tick, evts);
    projection_starting_tick = at_tick;
    gate->post();
}

void Marbles::PhysicsProjection::want_bulk_physics_input(godot::TypedArray<godot::Ref<PhysicsInputEvent>> const &new_events, int at_tick)
{
    std::vector<godot::Ref<PhysicsInputEvent>> evts;
    if (input_events.find(at_tick) == input_events.end())
    {
        evts = std::vector<godot::Ref<PhysicsInputEvent>>();
    }
    else
    {
        evts = input_events.at(at_tick);
    }
    for (int i = 0; i < new_events.size(); i++)
    {
        godot::Ref<PhysicsInputEvent> event = new_events[i];
        evts.push_back(event);
    }
    input_events.insert_or_assign(at_tick, evts);
    projection_starting_tick = at_tick;
    gate->post();
}

void Marbles::PhysicsProjection::update_marble_list(godot::TypedArray<Marble> const &new_marbles)
{
    if (!marbles.empty())
    {
        for (int i = 0; i < marbles.size(); i++)
        {
            Marble *marble = &marbles[i];
            marble->disconnect(Marble::SIGNAL_MARBLE_COLLIDE_MARBLE, godot::Callable(this, HANDLER_MARBLE_COLLIDE_MARBLE));
            marble->disconnect(Marble::SIGNAL_MARBLE_COLLIDE_WALL, godot::Callable(this, HANDLER_MARBLE_COLLIDE_WALL));
            marble->disconnect(Marble::SIGNAL_MARBLE_STOPPED, godot::Callable(this, HANDLER_MARBLE_STOPPED));
        }
    }
    marbles.clear();
    for (int i = 0; i < new_marbles.size(); i++)
    {
        Object *elem = new_marbles[i];
        Marble *marble = Object::cast_to<Marble>(elem);
        marbles.push_back(*marble);
        marble->connect(Marble::SIGNAL_MARBLE_COLLIDE_MARBLE, godot::Callable(this, HANDLER_MARBLE_COLLIDE_MARBLE));
        marble->connect(Marble::SIGNAL_MARBLE_COLLIDE_WALL, godot::Callable(this, HANDLER_MARBLE_COLLIDE_WALL));
        marble->connect(Marble::SIGNAL_MARBLE_STOPPED, godot::Callable(this, HANDLER_MARBLE_STOPPED));
    }
}

godot::TypedArray<godot::Ref<TickState>> Marbles::PhysicsProjection::project(double delta, int steps)
{
    godot::TypedArray<godot::Ref<TickState>> result = godot::TypedArray<godot::Ref<TickState>>();
    for (int iterations = 0; iterations < steps; iterations++)
    {
        godot::Ref<TickState> state = tick_physics(delta, iterations);
        result.append(state);
        if (state->all_settled)
        {
            break;
        }
    }
    return result;
}

void Marbles::PhysicsProjection::set_to(godot::Ref<TickState> state, int on_tick)
{
    computed_tick_states[0] = state;
    max_tick_index = 0;
    max_tick = on_tick;
    min_tick = on_tick;
    _load_tick_state(0);
}

Marbles::PhysicsProjection::PhysicsProjection()
{
    board_max = godot::Vector2{0, 0};
    board_min = godot::Vector2{0, 0};
    marbles = std::vector<Marble>();

    input_events = std::unordered_map<int, std::vector<godot::Ref<PhysicsInputEvent>>>();
    computed_tick_states = std::vector<godot::Ref<TickState>>();
    kill_thread = false;
    running = false;
    default_delta = 0.016666666f;

    curr_state.instantiate();

    projection_starting_tick = 0;
    min_tick = 0;
    max_tick = 0;
    max_tick_index = -1;
    max_read_tick = -1;
}

void Marbles::PhysicsProjection::_physics_projection_thread()
{
    while (!kill_thread)
    {
        // Wait for the semaphore to clear for the next iteration to run
        running = false;
        gate->wait();
        if (kill_thread)
        {
            break;
        }
        running = true;
        int steps = 0;
        min_tick = projection_starting_tick;

        // The projection runs until all marbles are settled
        bool all_settled = false;
        while (!all_settled)
        {
            godot::Ref<TickState> const state = tick_physics(default_delta, steps + min_tick);

            // If the current tick goes past the size, append it to avoid index out of bounds
            if (computed_tick_states.size() <= steps)
            {
                computed_tick_states.push_back(state);
            }
            // Otherwise, overwrite the current index
            else
            {
                computed_tick_states[steps] = state;
            }
            all_settled = state->all_settled;

            // The new max tick is the one we just calculated
            max_tick = steps + projection_starting_tick;
            max_tick_index = steps;

            steps++;
        }
        godot::print_line("Settled simulation in ", steps, " steps. End tick: ", max_tick);
    }
}

void Marbles::PhysicsProjection::_load_tick_state(int index)
{
    index = std::clamp<int>(index, 0, max_tick_index);
    godot::Ref<TickState> state = computed_tick_states[index];
    for (int i = 0; i < state->marble_data.size(); i++)
    {
        Marble *marble = &marbles[i];
        godot::Ref<MarbleStateBundle> bundle = state->marble_data[i];
        marble->load_physics_state(bundle->state);
        marble->stats->load_snapshot(bundle->stat_snapshot);
    }
}

void Marbles::PhysicsProjection::_apply_input_events(std::vector<godot::Ref<PhysicsInputEvent>> const &events)
{
    for (int i = 0; i < events.size(); i++)
    {
        godot::Ref<PhysicsInputEvent> evt = events[i];
        Marble *marble = &marbles[evt->who];
        if (evt->position_override.has_value())
        {
            marble->physics_state->set_position(evt->position_override.value());
        }
        if (evt->force.has_value())
        {
            marble->physics_state->apply_force(evt->force.value());
        }
    }
}

void Marbles::PhysicsProjection::_on_marble_stopped(Marble *marble)
{
    godot::Ref<PhysicsEvent> evt;
    evt.instantiate();
    evt->who = marble->marble_id;
    evt->did_what = PhysicsEvent::STOPPED;
    curr_state->events.append(evt);
}

void Marbles::PhysicsProjection::_on_marble_collide_marble(Marble *m1, Marble *m2)
{
    godot::Ref<PhysicsEvent> evt;
    evt.instantiate();
    evt->who = m1->marble_id;
    evt->with = m2->marble_id;
    evt->did_what = PhysicsEvent::COLLISION;
    curr_state->events.append(evt);
}

void Marbles::PhysicsProjection::_on_marble_collide_wall(Marble *marble)
{
    godot::Ref<PhysicsEvent> evt;
    evt.instantiate();
    evt->who = marble->marble_id;
    evt->did_what = PhysicsEvent::BOARD_BOUNCE;
    curr_state->events.append(evt);
}

void Marbles::PhysicsProjection::_bind_methods()
{
    godot::ClassDB::bind_method(godot::D_METHOD(HANDLER_MARBLE_STOPPED, "marble"), &Marbles::PhysicsProjection::_on_marble_stopped);
    godot::ClassDB::bind_method(godot::D_METHOD(HANDLER_MARBLE_COLLIDE_MARBLE, "m1", "m2"), &Marbles::PhysicsProjection::_on_marble_collide_marble);
    godot::ClassDB::bind_method(godot::D_METHOD(HANDLER_MARBLE_COLLIDE_WALL, "marble"), &Marbles::PhysicsProjection::_on_marble_collide_wall);
    godot::ClassDB::bind_method(godot::D_METHOD("want_physics_input", "event", "on_tick"), &Marbles::PhysicsProjection::want_physics_input);
    godot::ClassDB::bind_method(godot::D_METHOD("read_tick", "tick_to_read"), &Marbles::PhysicsProjection::read_tick);
    godot::ClassDB::bind_method(godot::D_METHOD("start_physics_thread", "delta", "starting_tick"), &Marbles::PhysicsProjection::start_physics_thread);
    godot::ClassDB::bind_static_method(
        "PhysicsProjection",
        godot::D_METHOD("create", "marbles", "board_min", "board_max"),
        &Marbles::PhysicsProjection::create);
}