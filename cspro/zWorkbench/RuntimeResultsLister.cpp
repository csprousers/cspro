#include "StdAfx.h"
#include "RuntimeResultsLister.h"


RuntimeResultsLister::RuntimeResultsLister(RuntimeResultsView& runtime_results_view)
    :   Lister(std::make_unique<ProcessSummary>()),
        m_runtimeResultsView(runtime_results_view)
{
    // disable the grouping of messages by source so that we
    // immediately add messages to the Runtime Results tab
    m_writeMessagesBySource = false;
}


void RuntimeResultsLister::WriteMessages(const Messages& messages)
{
    ASSERT(messages.messages.size() == 1);

    m_runtimeResultsView.AddText(messages.messages.front().text);
}
