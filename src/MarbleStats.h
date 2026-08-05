#pragma once

#include <godot_cpp/variant/typed_dictionary.hpp>
#include <godot_cpp/variant/typed_array.hpp>
#include <godot_cpp/classes/resource.hpp>
#include <godot_cpp/classes/ref_counted.hpp>

/*
    MarbleStats is a bundle of numbers that describe a particular marble. We implement
    it as a Resource to allow us to make instances of stats in the editor. The MarbleStatSnapshot
    is a compact structure to store the state of the stats at a given point in time
*/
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
        /*
            We can utilize enums defined in cpp in GDScript. They'll have the same values in both places
            so we can easily pass them back and forth.

            In GDScript, enums show up as properties of the class (i.e. MarbleStats.STAT_FRICTION, MarbleStats.STAT_SIZE, etc).
            It's helpful to prefix the enum name with a word that describes the enum since we lose the StatType portion of the enum
        */
        enum StatType
        {
            STAT_FRICTION,
            STAT_SHOT_POWER,
            STAT_SIZE,
            STAT_MASS,
            STAT_ATTACK,
            Count // Trick to know how many values are in the enum list. Keep this last
        };
        /*
            Signals require a StringName to specify what signal to call or connect to. We can
            define our signals as constants like so to be sure that if we want to change the name
            of a signal, we can change it in one place and ensure that we don't have any bugs from
            misspelling.

            We cannot define them as StringNames, because it's not accessible in GDExtension when
            the constant is constructed. Instead, we can store them as c-strings, as StringName
            can be constructed natively from a c-string.
        */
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

/*
    Here is where we tell godot that our class has an enum that
    should be accessible in GDScript.
    This is an important step, and it needs to be done outside of the
    class definition
*/
VARIANT_ENUM_CAST(Marbles::MarbleStats::StatType);