#include "register_types.h"
#include "PhysicsProjection.h"

void initialize_marble_physics(godot::ModuleInitializationLevel p_level)
{
    if (p_level != godot::MODULE_INITIALIZATION_LEVEL_SCENE)
    {
        return;
    }

    GDREGISTER_CLASS(Marbles::MarbleStats);
    GDREGISTER_CLASS(Marbles::MarbleStatSnapshot);
    GDREGISTER_CLASS(Marbles::PhysicsEvent);
    GDREGISTER_CLASS(Marbles::MarblePhysicsState);
    GDREGISTER_CLASS(Marbles::MarbleStateBundle);
    GDREGISTER_CLASS(Marbles::PhysicsInputEvent);
    GDREGISTER_CLASS(Marbles::Marble);
    GDREGISTER_CLASS(Marbles::PhysicsProjection);
    GDREGISTER_CLASS(Marbles::TickState);
    GDREGISTER_CLASS(Marbles::MarbleMod);
    GDREGISTER_CLASS(Marbles::MarbleOrchestrator);
}

void uninitialize_marble_physics(godot::ModuleInitializationLevel p_level)
{
    if (p_level != godot::MODULE_INITIALIZATION_LEVEL_SCENE)
    {
        return;
    }
}

extern "C"
{
    // Initialization.
    GDExtensionBool GDE_EXPORT marble_lib_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, const GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization)
    {
        godot::GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);

        init_obj.register_initializer(initialize_marble_physics);
        init_obj.register_terminator(uninitialize_marble_physics);
        init_obj.set_minimum_library_initialization_level(godot::MODULE_INITIALIZATION_LEVEL_SCENE);

        return init_obj.init();
    }
}
