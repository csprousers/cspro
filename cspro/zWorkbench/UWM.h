#pragma once

#include <zUtilO/UWMRanges.h>


namespace UWM::Workbench
{
    // the following messages are only used within the project
    constexpr unsigned RefreshCode                   = UWM::Ranges::WorkbenchStart + 0;
    constexpr unsigned IsScriptRunningToPreventClose = UWM::Ranges::WorkbenchStart + 1;
    constexpr unsigned ScriptComplete                = UWM::Ranges::WorkbenchStart + 2;

    CHECK_MESSAGE_NUMBERING(ScriptComplete, UWM::Ranges::WorkbenchLast)
}
