#pragma once

#include <zToolsO/CancelFlag.h>


struct WorkbenchData
{
    CancelFlag cancel_flag;

    // workbench properties
    WBProperties wb_properties;

    // non-null following WorkbenchEngine::SetApplicationProperties
    std::unique_ptr<Application> application;

    // non-null when attaching open dictionaries to the workbench
    std::shared_ptr<const std::vector<std::shared_ptr<CDataDict>>> dictionaries;
};
