#pragma once

#include <zEngineO/zEngineO.h>

namespace Engine { class Value; }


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

    // Returns the operator ID.
    // The default implementation returns an undefined string.
    virtual Engine::Value GetOperatorId();

    // Sets the operator ID, returning true if successful.
    // The default implementation returns false.
    virtual bool SetOperatorId(SharableString operator_id);

    // If true, the interpreter will create a paradata event for
    // the logtext function even if a paradata log is not open.
    // The default implementation returns false.
    virtual bool LogTextIfParadataLogIsNotOpen() const noexcept;
};
