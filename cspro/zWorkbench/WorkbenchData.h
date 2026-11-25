#pragma once

struct EngineData;
class MessageManager;
class RuntimeResultsView;
class SystemMessageFormatter;


struct WorkbenchData
{
    WorkbenchData(RuntimeResultsView& runtime_results_view);
    ~WorkbenchData();

    // --------------------------------------------------------------------------
    // compilation inputs
    // --------------------------------------------------------------------------

    int64_t compiled_iteration_messages;


    // --------------------------------------------------------------------------
    // compilation and runtime objects
    // --------------------------------------------------------------------------

    // the Runtime Results view
    RuntimeResultsView& runtime_results_view;

    // workbench properties
    WBProperties wb_properties;

    // non-null following WorkbenchEngine::SetApplicationProperties
    std::unique_ptr<Application> application;

    // non-null following WorkbenchEngine::CompileMessages
    std::shared_ptr<MessageManager> system_message_manager;
    std::shared_ptr<MessageManager> user_message_manager;

    // non-null, and reset, following WorkbenchEngine:ResetEngineData
    std::shared_ptr<EngineData> engine_data;
};
