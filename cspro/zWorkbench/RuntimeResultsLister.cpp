#include "StdAfx.h"
#include "RuntimeResultsLister.h"
#include "MessageSourcePrefixes.h"


RuntimeResultsLister::RuntimeResultsLister(RuntimeResultsView& runtime_results_view, const bool prefix_source)
    :   Lister(std::make_unique<ProcessSummary>()),
        m_runtimeResultsView(runtime_results_view),
        m_prefixSource(prefix_source)
{
    // disable the grouping of messages by source so that we
    // immediately add messages to the Runtime Results tab
    m_writeMessagesBySource = false;
}


void RuntimeResultsLister::WriteMessages(const Messages& messages)
{
    ASSERT(messages.messages.size() == 1);

    const Message& message = messages.messages.front();
    SharableString message_text = message.text;

    if( m_prefixSource )
    {
        if( message.details.has_value() )
        {
            MessageSourcePrefixes::Prefix(message_text, message.details->type, message.details->number);
        }

        else
        {
            ASSERT(false);
        }
    }

    m_runtimeResultsView.AddText(std::move(message_text));
}
