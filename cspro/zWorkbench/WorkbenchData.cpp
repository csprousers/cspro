#include "StdAfx.h"
#include "WorkbenchData.h"
#include "WorkbenchEngineAccessor.h"


WorkbenchData::WorkbenchData(RuntimeResultsView& runtime_results_view_)
    :   compiled_iteration_messages(-1),
        runtime_results_view(runtime_results_view_),
        engine_data(std::make_unique<EngineData>(std::make_unique<WorkbenchEngineAccessor>()))
{
}


WorkbenchData::~WorkbenchData() = default;
