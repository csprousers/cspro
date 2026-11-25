#include "StdAfx.h"
#include "RuntimeResultsSystemMessageIssuer.h"


RuntimeResultsSystemMessageIssuer::RuntimeResultsSystemMessageIssuer(RuntimeResultsView& runtime_results_view)
    :   m_runtimeResultsView(runtime_results_view)
{
}


void RuntimeResultsSystemMessageIssuer::OnIssue(MessageType /*message_type*/, int /*message_number*/, const std::string& message_text)
{
    m_runtimeResultsView.AddText(message_text);
}


void RuntimeResultsSystemMessageIssuer::OnIssue(const Logic::ParserMessage& parser_message)
{
    m_runtimeResultsView.AddText(parser_message.message_text);
}


void RuntimeResultsSystemMessageIssuer::OnAbort(const std::string& message_text)
{
    throw CSProException(message_text);
}
