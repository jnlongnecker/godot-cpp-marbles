#pragma once

#include <godot_cpp/classes/node2d.hpp>
#include <vector>
#include "Marble.h"
#include "MarbleMod.hpp"

/*
    The idea behind the MarbleOrchestrator is to provide an intermediary between the marble and
    any mods that modify the marble. The MarbleMod needs to know about the Marble, but the Marble
    doesn't need to know about the MarbleMod. Normally, the proper way to handle this would be
    to use signals, but signals are not thread-safe and must be deferred for a main thread frame.
    This is a problem, because we need our mods to react immediately to physics events. The
    MarbleOrchestrator holds a marble and all of its mods so we can call the handlers implemented
    in the MarbleMod's without a circular dependency between Marble and MarbleMod
*/
namespace Marbles
{
    class MarbleOrchestrator : public godot::Node2D
    {
        GDCLASS(MarbleOrchestrator, godot::Node2D);

    private:
        std::vector<MarbleMod *> mods;
        Marble *marble;

        // Handles the signal for when a node is added as a direct child.
        // We can check the kind of child it is immediately, and place it
        // properly so we don't have to ever traverse the scene tree
        // or call additional runtime casts
        void _on_child_added(Node *child)
        {
            if (typeid(*child) == typeid(MarbleMod))
            {
                MarbleMod *mod = (MarbleMod *)child;
                register_mod(mod);
            }
            else if (typeid(*child) == typeid(Marble))
            {
                marble = (Marble *)child;
                update_registry();
            }
        }

        // Same as above, but for when a node is removed
        void _on_child_removed(Node *child)
        {
            if (typeid(*child) == typeid(MarbleMod))
            {
                MarbleMod *mod = (MarbleMod *)child;
                deregister_mod(mod);
            }
            else if (typeid(*child) == typeid(Marble))
            {
                // Only update the registry if the current active marble is being removed
                // Technically, multiple marbles can be added to a MarbleOrchestrator,
                // but only the most recently added marble will be used
                if (marble == child)
                {
                    marble = nullptr;
                    update_registry();
                }
            }
        }

        // Stores mods added as children to the MarbleOrchestrator in a vector for quick reference
        void register_mod(MarbleMod *mod)
        {
            if (mod->get_id() != -1)
            {
                godot::print_error("[MarbleOrchestrator.hpp] - Marble mod already initialized with an Id. Re-registering it would be invalid.");
                mod->queue_free();
                return;
            }

            int id = mods.size();
            mods.push_back(mod);
            mod->startup(id, marble);
        }

        void deregister_mod(MarbleMod *mod)
        {
            if (mod->get_id() == -1)
            {
                return;
            }

            mods.erase(mods.begin() + mod->get_id());
            mod->teardown();
        }

        // If the active marble is added after a mod is registered or is changed,
        // we need to update the MarbleMod's in the registry to point to the new marble
        void update_registry()
        {
            for (int i = 0; i < mods.size(); i++)
            {
                MarbleMod *mod = mods[i];
                mod->startup(i, marble);
            }
        }

    public:
        int orchestrator_id;

        MarbleOrchestrator()
        {
            // These signals fire when nodes are added or removed from this node
            connect("child_entered_tree", callable_mp(this, &MarbleOrchestrator::_on_child_added));
            connect("child_exiting_tree", callable_mp(this, &MarbleOrchestrator::_on_child_removed));
            orchestrator_id = -1;
        }
        Marble *get_marble() { return marble; }
        std::vector<MarbleMod *> *get_mods() { return &mods; }

        // We can safeguard our MarbleOrchestrator by forcing it to have had a Marble added
        // to it by the time the _ready lifecycle is hit.
        // If it has no marble, it's not a valid orchestrator
        void _ready() override
        {
            if (marble == nullptr)
            {
                godot::print_error("[MarbleOrchestrator.hpp] - Invalid marble orchestrator added to tree: No marble. Removing...");
                queue_free();
            }
        }

    protected:
        static void _bind_methods()
        {
            godot::ClassDB::bind_method(godot::D_METHOD("get_marble"), &MarbleOrchestrator::get_marble);
        }
    };
}