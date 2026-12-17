#pragma once

#include <zUtilO/UWMRanges.h>


namespace UWM::Edit
{
    constexpr unsigned GetLexerLanguage   = UWM::Ranges::EditStart + 0;
    constexpr unsigned RefreshLexer       = UWM::Ranges::EditStart + 1;
    constexpr unsigned AutoComplete       = UWM::Ranges::EditStart + 2;
    constexpr unsigned InsertProcName     = UWM::Ranges::EditStart + 3;
    constexpr unsigned ShowLogicReference = UWM::Ranges::EditStart + 4;
    constexpr unsigned ShowLogicHelp      = UWM::Ranges::EditStart + 5;
    constexpr unsigned GoToDeclaration    = UWM::Ranges::EditStart + 6;

    // the following message is only used within the project
    constexpr unsigned HandleContextMenu  = UWM::Ranges::EditStart + 7;

    CHECK_MESSAGE_NUMBERING(HandleContextMenu, UWM::Ranges::EditLast)
}
