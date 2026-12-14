#include "StdAfx.h"
#include "WorkbenchRuntimeDriver.h"


bool WorkbenchRuntimeDriver::LogTextIfParadataLogIsNotOpen() const noexcept
{
    // no paradata log is open for the workbench, but we will return true so that
    // logtext messages are displayed in the Runtime Results (by WorkbenchParadataDriver)
    return true;
}


bool WorkbenchRuntimeDriver::JavaScriptEvaluationAtRuntimeStartCanUseActionInvoker() const noexcept
{
    return true;
}
