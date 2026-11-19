#pragma once

#include <zToolsO/CancelFlag.h>

class MessageManager;


struct WorkbenchData
{
    // --------------------------------------------------------------------------
    // compilation inputs
    // --------------------------------------------------------------------------

    int64_t compiled_iteration_messages = -1;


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
};
