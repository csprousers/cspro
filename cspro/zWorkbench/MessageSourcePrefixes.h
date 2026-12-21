#pragma once

#include <zMessageO/MessageType.h>


class MessageSourcePrefixes
{
public:
    static constexpr const char* LogicResult          = "[logic result] ";

private:
    static constexpr const char* MessageAbortStart    = "[system message, abort: ";
    static constexpr const char* MessageErrorStart    = "[system message, error: ";
    static constexpr const char* MessageWarningStart  = "[system message, warning: ";
    static constexpr const char* MessageUserStart     = "[user message: ";

public:
    static constexpr const char* ParadataLogText      = "[paradata logtext] ";
    static constexpr const char* WriteFile            = "[write file] ";

    static constexpr const char* JavaScriptResult     = "[JavaScript result] ";
    static constexpr const char* JavaScriptPrint      = "[JavaScript print] ";
    static constexpr const char* JavaScriptConsoleLog = "[JavaScript console.log] ";


    static void Prefix(SharableString& text, const cs::string_sz prefix)
    {
        text.MakeModifiable().insert(0, prefix.c_str());
    }


    static void Prefix(SharableString& text, const MessageType message_type, const int message_number)
    {
        const char* const prefix_start =
            ( message_type == MessageType::Abort )   ? MessageAbortStart :
            ( message_type == MessageType::Error )   ? MessageErrorStart :
            ( message_type == MessageType::Warning ) ? MessageWarningStart :
            ( message_type == MessageType::User )    ? MessageUserStart :
                                                       ReturnProgrammingError("");

        Prefix(text, FormatText("%s%d] ", prefix_start, message_number));
    }
};
