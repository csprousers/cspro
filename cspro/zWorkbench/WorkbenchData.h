#pragma once

#include <zWorkbench/WorkbenchProperties.h>
#include <zEngineO/EngineData.h>

class RuntimeResultsView;


struct WorkbenchData
{
    WorkbenchData(RuntimeResultsView& runtime_results_view);
    ~WorkbenchData();

    // --------------------------------------------------------------------------
    // compilation inputs and cached compilations
    // --------------------------------------------------------------------------

    int64_t compiled_iteration_messages;
    std::shared_ptr<MessageManager> user_message_manager;


    // --------------------------------------------------------------------------
    // compilation and runtime objects
    // --------------------------------------------------------------------------

    // the Runtime Results view
    RuntimeResultsView& runtime_results_view;

    // workbench properties
    WBProperties wb_properties;

    // non-null
    std::shared_ptr<EngineData> engine_data;

    // non-null following WorkbenchEngine::SetApplicationProperties
    std::unique_ptr<Application> application;
};
