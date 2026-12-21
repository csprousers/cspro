#include "StdAfx.h"
#include "RuntimeResultsSystemMessageIssuer.h"
#include "MessageSourcePrefixes.h"
#include <zEngineO/Interpreter/InterpreterVariableArgumentsMessageParameterEvaluator.h>


RuntimeResultsSystemMessageIssuer::RuntimeResultsSystemMessageIssuer(LogicInterpreter* const interpreter, RuntimeResultsView& runtime_results_view,
                                                                     const bool prefix_source)
    :   SystemMessageIssuer(std::make_unique<InterpreterVariableArgumentsMessageParameterEvaluator>(interpreter)),
        m_runtimeResultsView(runtime_results_view),
        m_prefixSource(prefix_source)
{
}


void RuntimeResultsSystemMessageIssuer::OnIssue(const MessageType message_type, const int message_number, const std::string& message_text)
{
    SharableString message_text_to_display = message_text;

    if( m_prefixSource )
        MessageSourcePrefixes::Prefix(message_text_to_display, message_type, message_number);

    m_runtimeResultsView.AddText(std::move(message_text_to_display));
}


void RuntimeResultsSystemMessageIssuer::OnIssue(const Logic::ParserMessage& parser_message)
{
    RuntimeResultsSystemMessageIssuer::OnIssue(
        ( parser_message.type == Logic::ParserMessage::Type::Error ) ? MessageType::Error : MessageType::Warning,
        parser_message.message_number,
        parser_message.message_text
    );
}


void RuntimeResultsSystemMessageIssuer::OnAbort(const std::string& message_text)
{
    throw CSProException(message_text);
}
