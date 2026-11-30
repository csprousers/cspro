#pragma once

#include <zUtilO/zUtilO.h>


// --------------------------------------------------------------------------
// Randomizer
//
// A portable randomizer to ensure that random numbers generated on Windows
// and other platforms (e.g., Android) are the same.
// --------------------------------------------------------------------------

class CLASS_DECL_ZUTILO Randomizer
{
public:
    // Resets the randomizer to its initial state.
    static void Reset();

    // Seeds the randomizer.
    static void Seed(uint32_t seed);

    // Returns the next random number, a value in the range [0.0, 1.0).
    static double Next();

    // Returns a seed value that can be used for calls to things like
    // std::default_random_engine.
    static uint32_t NextSeed();


    struct State;

    class StateSaver
    {
    public:
        StateSaver(bool reset_to_default_state);
        ~StateSaver();

    private:
        std::unique_ptr<State> m_state;
    };
};
