#include "StdAfx.h"
#include "WorkbenchData.h"
#include <zMessageO/SystemMessageFormatter.h>


WorkbenchData::WorkbenchData(RuntimeResultsView& runtime_results_view_)
    :   compiled_iteration_messages(-1),
        runtime_results_view(runtime_results_view_)
{
}


WorkbenchData::~WorkbenchData() = default;
