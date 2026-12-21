#include "StdAfx.h"
#include "WorkbenchRuntimeDriver.h"
#include "RuntimeResultsJavaScriptPrinter.h"


WorkbenchRuntimeDriver::WorkbenchRuntimeDriver(WorkbenchData& data) noexcept
    :   m_data(data)
{
}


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


std::unique_ptr<JavaScript::Printer> WorkbenchRuntimeDriver::CreateJavaScriptPrinter()
{
    return std::make_unique<RuntimeResultsJavaScriptPrinter>(
        m_data.runtime_results_view,
        m_data.wb_properties.display_message_sources
    );
}
