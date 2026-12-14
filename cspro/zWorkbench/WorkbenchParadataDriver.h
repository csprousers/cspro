#pragma once

#include <zLogicO/FunctionTable.h>
#include <zEngineO/Interpreter/InterpreterParadataDriver.h>
#include <zParadataO/MessageEvent.h>
#include <zDesignerF/RuntimeResultsView.h>


class WorkbenchParadataDriver : public InterpreterParadataDriver
{
public:
    WorkbenchParadataDriver(LogicInterpreter& interpreter, RuntimeResultsView& runtime_results_view, const bool prefix_source)
        :   InterpreterParadataDriver(interpreter),
            m_runtimeResultsView(runtime_results_view),
            m_prefixSource(prefix_source)
    {
    }

    std::unique_ptr<Paradata::MessageEvent> CreateMessageEvent(const std::variant<MessageType, FunctionCode> message_type_or_function_code,
                                                               const int message_number, SharableString message_text) override
    {
        // add logged text to the Runtime Results
        if( std::holds_alternative<FunctionCode>(message_type_or_function_code) &&
            std::get<FunctionCode>(message_type_or_function_code) == FunctionCode::FNLOGTEXT_CODE )
        {
            SharableString message_text_to_display = message_text;

            if( m_prefixSource )
                MessageSourcePrefixes::Prefix(message_text_to_display, MessageSourcePrefixes::ParadataLogText);

            m_runtimeResultsView.AddText(std::move(message_text_to_display));
        }

        return InterpreterParadataDriver::CreateMessageEvent(message_type_or_function_code, message_number, std::move(message_text));
    }

private:
    RuntimeResultsView& m_runtimeResultsView;
    bool m_prefixSource;
};
