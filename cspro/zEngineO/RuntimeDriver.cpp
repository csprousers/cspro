#include "stdafx.h"
#include "RuntimeDriver.h"
#include "EngineValue.h"


Engine::Value RuntimeDriver::GetOperatorId()
{
    return Engine::Value::Undefined<SharableString>();
}


bool RuntimeDriver::SetOperatorId(SharableString /*operator_id*/)
{
    return false;
}


bool RuntimeDriver::LogTextIfParadataLogIsNotOpen() const noexcept
{
    return false;
}
