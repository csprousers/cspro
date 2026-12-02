#pragma once

#include <zEngineO/zEngineO.h>


// --------------------------------------------------------------------------
// RuntimeDriver
//
// Used by the LogicInterpreter, this class has implementations of
// application-specific functionality.
// --------------------------------------------------------------------------

class ZENGINEO_API RuntimeDriver
{
public:
    virtual ~RuntimeDriver() noexcept = default;
};
