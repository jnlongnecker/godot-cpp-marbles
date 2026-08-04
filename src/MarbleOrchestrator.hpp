#pragma once

#include <godot_cpp/classes/node2d.hpp>
#include <vector>
#include "Marble.h"
#include "MarbleMod.hpp"

namespace Marbles
{
    class MarbleOrchestrator : public godot::Node2D
    {
        GDCLASS(MarbleOrchestrator, godot::Node2D);

    private:
        std::vector<MarbleMod *> mods;
        Marble *marble;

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
                if (marble == child)
                {
                    marble = nullptr;
                    update_registry();
                }
            }
        }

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
            connect("child_entered_tree", callable_mp(this, &MarbleOrchestrator::_on_child_added));
            connect("child_exiting_tree", callable_mp(this, &MarbleOrchestrator::_on_child_removed));
            orchestrator_id = -1;
        }
        Marble *get_marble() { return marble; }
        std::vector<MarbleMod *> *get_mods() { return &mods; }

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