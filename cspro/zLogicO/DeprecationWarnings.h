#pragma once

#include <zToolsO/EnumHelpers.h>
#include <zToolsO/WinSettings.h>
#include <zEditO/resource_shared.h>
#include <zLogicO/ParserMessage.h>


namespace DeprecationWarnings
{
    enum class Level { None, Most, All };
    constexpr Level DefaultLevel = Level::Most;

    inline Level GetLevel()
    {
        return static_cast<Level>(WinSettings::Read<DWORD>(WinSettings::Type::DeprecationWarnings, static_cast<DWORD>(DefaultLevel)));
    }

    inline void SetLevel(const Level level)
    {
        WinSettings::Write<DWORD>(WinSettings::Type::DeprecationWarnings, static_cast<DWORD>(level));
    }

    constexpr Level GetLevelFromId(const UINT nID)
    {
        return AddToEnum(Level::None, nID - ID_CODE_DEPRECATION_WARNINGS_NONE);
    }

    // WB_TODO create a central function to process compiler messages, also generating the
    // full text of the compilation messages, as in WorkbenchChildWnd::ShowCompilationResults
    inline bool Issue(const Logic::ParserMessage& parser_message)
    {
        ASSERT(parser_message.IsDeprecationWarning());

        switch( DeprecationWarnings::GetLevel() )
        {
            case DeprecationWarnings::Level::None:
                return false;

            case DeprecationWarnings::Level::Most:
                return ( parser_message.type == Logic::ParserMessage::Type::DeprecationMajor );

            default:
                ASSERT(DeprecationWarnings::GetLevel() == DeprecationWarnings::Level::All);
                return true;
        }
    }
}
