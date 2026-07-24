#include "MarbleStats.h"

using namespace Marbles;

// ---- MarbleStatSnapshot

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
    ADD_SIGNAL(godot::MethodInfo(MarbleStats::SIGNAL_STAT_CHANGED, godot::PropertyInfo(godot::Variant::INT, "stat_type"), godot::PropertyInfo(godot::Variant::FLOAT, "new_value")));
    ADD_PROPERTY(
        godot::PropertyInfo(
            godot::Variant::DICTIONARY,
            "stats",
            godot::PROPERTY_HINT_NONE,
            "2/2:Friction,Shot Power,Size (Radius),Mass,Attack;float"),
        "_set_dict", "_get_dict");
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
