#include "MarbleStats.h"

using namespace Marbles;

// ---- MarbleStatSnapshot

// real_t comes from godot. I use it here because it's used in the vector2d class,
// and (I think) it is like this because you can change the precision in the editor.
godot::TypedArray<real_t> MarbleStatSnapshot::read_values() const
{
    return values;
}

godot::Ref<MarbleStatSnapshot> Marbles::MarbleStatSnapshot::create(godot::TypedArray<real_t> &values)
{
    godot::Ref<MarbleStatSnapshot> new_ref;
    new_ref.instantiate();
    new_ref->values = values;
    return new_ref;
}

MarbleStatSnapshot::MarbleStatSnapshot()
    : values(godot::TypedArray<real_t>()) {}

void MarbleStatSnapshot::_bind_methods()
{
    godot::ClassDB::bind_method(godot::D_METHOD("read_values"), &MarbleStatSnapshot::read_values);
}

// ---- MarbleStats

void MarbleStats::load_snapshot(godot::Ref<MarbleStatSnapshot> snapshot)
{
    for (int i = 0; i < snapshot->values.size(); i++)
    {
        StatType stat = (StatType)i;
        set(stat, snapshot->values.get(i));
    }
}

godot::Ref<MarbleStatSnapshot> MarbleStats::get_snapshot()
{
    godot::TypedArray<real_t> values = godot::TypedArray<real_t>();
    // Here is where we make use of the Count enum value to "iterate" over our enum values
    for (int i = 0; i < StatType::Count; i++)
    {
        StatType stat = (StatType)i;
        values.append(get(stat));
    }
    return MarbleStatSnapshot::create(values);
}

real_t MarbleStats::get(StatType stat)
{
    if (!stats.has(stat))
    {
        return std::numeric_limits<real_t>::lowest();
    }
    return stats[stat];
}

void MarbleStats::set(StatType stat, real_t new_value)
{
    stats[stat] = new_value;
    emit_signal(SIGNAL_STAT_CHANGED, stat, new_value);
}

void Marbles::MarbleStats::print_debug()
{
    godot::print_line("[MarbleStats.cpp] - START DEBUG PRINT ------");
    for (int i = 0; i < stats.keys().size(); i++)
    {
        int key_int = stats.keys()[i];
        StatType stat_key = (StatType)(key_int);
        real_t stat_value = stats[stat_key];
        godot::print_line(stat_key, ": ", stat_value);
    }
    godot::print_line("[MarbleStats.cpp] - END DEBUG PRINT ------");
}

void Marbles::MarbleStats::_set_dict(godot::TypedDictionary<int, real_t> dict)
{
    stats = dict;
}

godot::TypedDictionary<int, real_t> Marbles::MarbleStats::_get_dict()
{
    return stats;
}

void MarbleStats::_bind_methods()
{
    godot::ClassDB::bind_method(godot::D_METHOD("set", "stat_type", "value"), &MarbleStats::set);
    godot::ClassDB::bind_method(godot::D_METHOD("get"), &MarbleStats::get);
    godot::ClassDB::bind_method(godot::D_METHOD("_set_dict", "dict"), &MarbleStats::_set_dict);
    godot::ClassDB::bind_method(godot::D_METHOD("_get_dict"), &MarbleStats::_get_dict);
    /*
        We add a signal with the ADD_SIGNAL macro, which requires us to define some details about the handler method
        for the signal. Here, we specify the name of the signal (using that constant from earlier) as well as the arguments to the signal
    */
    ADD_SIGNAL(godot::MethodInfo(MarbleStats::SIGNAL_STAT_CHANGED, godot::PropertyInfo(godot::Variant::INT, "stat_type"), godot::PropertyInfo(godot::Variant::FLOAT, "new_value")));

    /*
        We can add an editor property with the ADD_PROPERTY macro. This is similar to the @export annotation in GDScript.
        We need to specify the details of the property. Here, we specify:
        - The property's type
        - The name of the property in the editor
        - The hint for the editor
        Afterwards, we specify the name of the setter and getter method (both must be defined) that sets and gets the property we want exposed.

        Here, I am additionally making use of a more complex editor hint string. If we specify the PROPERTY_HINT_NONE, we can pass in a string representing
        a more complex property hint, which is useful if our property is something more complex than one of the default enums can handle.

        This allows us to properly explain to godot all the nested types of our exposed property.
        Here, I specify the first value in the dictionary is an integer (2). We say that integer is actually an enum (2/2:), and then we specify
        the strings that should be shown for each value (2/2:Friction,Shot Power, Size (Radius),Mass, Attack). An important note is that these strings
        DO NOT have to be the same names as the actual enum, and the order you place them in is EXTREMELY IMPORTANT! The order represents the value they
        get mapped to: the first in the list maps to 0, the second to 1 and so on.
        Finally, the ";" is used because this is a Dictionary, and it tells godot what the value type is (float).

        The simplified, in-English version of this hint string is this:
        An integer (with these named values) is the key, and maps to float values

        More on property hints: https://docs.godotengine.org/en/stable/classes/class_%40globalscope.html#enum-globalscope-propertyhint
    */
    ADD_PROPERTY(
        godot::PropertyInfo(
            godot::Variant::DICTIONARY,
            "stats",
            godot::PROPERTY_HINT_NONE,
            "2/2:Friction,Shot Power,Size (Radius),Mass,Attack;float"),
        "_set_dict", "_get_dict");

    // We use the BIND_ENUM_CONSTANT macro to define the enum values we want to expose to GDScript
    // The names will be constructed from the enum value name.
    // These don't have to be written in any specific order
    BIND_ENUM_CONSTANT(STAT_FRICTION);
    BIND_ENUM_CONSTANT(STAT_SHOT_POWER);
    BIND_ENUM_CONSTANT(STAT_SIZE);
    BIND_ENUM_CONSTANT(STAT_MASS);
    BIND_ENUM_CONSTANT(STAT_ATTACK);
}

MarbleStats::MarbleStats()
{
    stats = godot::TypedDictionary<int, real_t>();
}
