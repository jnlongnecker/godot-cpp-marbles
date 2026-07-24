#pragma once

#include <godot_cpp/variant/typed_dictionary.hpp>
#include <godot_cpp/variant/typed_array.hpp>
#include <godot_cpp/classes/resource.hpp>
#include <godot_cpp/classes/ref_counted.hpp>

namespace Marbles
{
    class MarbleStatSnapshot : public godot::RefCounted
    {
        GDCLASS(MarbleStatSnapshot, godot::RefCounted);

    public:
        godot::TypedArray<real_t> values;
        godot::TypedArray<real_t> read_values() const;
        static godot::Ref<MarbleStatSnapshot> create(godot::TypedArray<real_t> &values);
        MarbleStatSnapshot();

    protected:
        static void _bind_methods();
    };

    class MarbleStats : public godot::Resource
    {
        GDCLASS(MarbleStats, Resource);

    public:
        enum StatType
        {
            STAT_FRICTION,
            STAT_SHOT_POWER,
            STAT_SIZE,
            STAT_MASS,
            STAT_ATTACK,
            Count
        };
        inline const static char *SIGNAL_STAT_CHANGED = "stat_changed";

        void load_snapshot(godot::Ref<MarbleStatSnapshot> snapshot);
        godot::Ref<MarbleStatSnapshot> get_snapshot();
        real_t get(StatType stat);
        void set(StatType stat, real_t new_value);
        void print_debug();

        void _set_dict(godot::TypedDictionary<int, real_t> dict);
        godot::TypedDictionary<int, real_t> _get_dict();

        MarbleStats();

    private:
        godot::TypedDictionary<int, real_t> stats;

    protected:
        static void _bind_methods();
    };

}

VARIANT_ENUM_CAST(Marbles::MarbleStats::StatType);