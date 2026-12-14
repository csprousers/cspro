#include "stdafx.h"
#include "RuntimeDriver.h"
#include "EngineValue.h"
#include <zJavaScript/Executor.h>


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


bool RuntimeDriver::JavaScriptEvaluationAtRuntimeStartCanUseActionInvoker() const noexcept
{
    // INTERPRETER_DLL_TODO: fully set up all application objects before JavaScript
    // is evaluated so that the Action Invoker can be used; the helps currently say:
    // "The Action Invoker is not available during the application startup, so any use
    // of the Action Invoker cannot occur in the global context but must instead occur
    // in functions."
    return false;
}


std::unique_ptr<JavaScript::Printer> RuntimeDriver::CreateJavaScriptPrinter()
{
    return nullptr;
}
