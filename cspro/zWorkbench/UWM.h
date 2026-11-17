#pragma once

#include <zUtilO/UWMRanges.h>


namespace UWM::Workbench
{
    // the following message is only used within the project
    constexpr unsigned RefreshCode = UWM::Ranges::WorkbenchStart + 0;

    CHECK_MESSAGE_NUMBERING(RefreshCode, UWM::Ranges::WorkbenchLast)
}
