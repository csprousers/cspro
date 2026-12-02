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

    // If true, the interpreter will create a paradata event for
    // the logtext function even if a paradata log is not open.
    // The default implementation returns false.
    virtual bool LogTextIfParadataLogIsNotOpen() const noexcept;
};
