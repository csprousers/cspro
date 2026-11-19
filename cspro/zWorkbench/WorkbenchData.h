#pragma once

#include <zToolsO/CancelFlag.h>

class MessageManager;


struct WorkbenchData
{
    // --------------------------------------------------------------------------
    // compilation inputs
    // --------------------------------------------------------------------------

    std::shared_ptr<const TextSourceEditable> messages_text_source;
    std::optional<std::tuple<int64_t, std::shared_ptr<MessageManager>>> cached_user_message_manager;


    // --------------------------------------------------------------------------
    // compilation and runtime objects
    // --------------------------------------------------------------------------

    CancelFlag cancel_flag;

    // workbench properties
    WBProperties wb_properties;

    // non-null following WorkbenchEngine::SetApplicationProperties
    std::unique_ptr<Application> application;

    // non-null when attaching open dictionaries to the workbench
    std::shared_ptr<const std::vector<std::shared_ptr<CDataDict>>> dictionaries;

    // non-null following WorkbenchEngine::CompileMessages
    std::shared_ptr<MessageManager> system_message_manager;
    std::shared_ptr<MessageManager> user_message_manager;
};
