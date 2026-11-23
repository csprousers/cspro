#pragma once

#include <zToolsO/CancelFlag.h>

struct EngineData;
class MessageManager;
class SystemMessageFormatter;


struct WorkbenchData
{
    WorkbenchData();
    ~WorkbenchData();

    // --------------------------------------------------------------------------
    // compilation inputs
    // --------------------------------------------------------------------------

    int64_t compiled_iteration_messages;


    // --------------------------------------------------------------------------
    // compilation and runtime objects
    // --------------------------------------------------------------------------

    CancelFlag cancel_flag;

    // workbench properties
    WBProperties wb_properties;

    // non-null following WorkbenchEngine::SetApplicationProperties
    std::unique_ptr<Application> application;

    // non-null following WorkbenchEngine::CompileMessages
    std::shared_ptr<MessageManager> system_message_manager;
    std::shared_ptr<MessageManager> user_message_manager;

    // non-null, and reset, following WorkbenchEngine:ResetEngineData
    std::shared_ptr<EngineData> engine_data;

    // created on demand
    std::unique_ptr<SystemMessageFormatter> system_message_formatter;
};
