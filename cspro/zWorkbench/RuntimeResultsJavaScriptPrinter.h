#pragma once

#include <zWorkbench/MessageSourcePrefixes.h>
#include <zJavaScript/Executor.h>


class RuntimeResultsJavaScriptPrinter : public JavaScript::Printer
{
public:
    RuntimeResultsJavaScriptPrinter(RuntimeResultsView& runtime_results_view, const bool prefix_source)
        :   m_runtimeResultsView(runtime_results_view),
            m_prefixSource(prefix_source)
    {
    }

private:
    void OnPrint(SharableString text) override
    {
        if( m_prefixSource )
            MessageSourcePrefixes::Prefix(text, MessageSourcePrefixes::JavaScriptPrint);

        m_runtimeResultsView.AddText(std::move(text));
    }

    void OnConsoleLog(SharableString text) override
    {
        if( m_prefixSource )
            MessageSourcePrefixes::Prefix(text, MessageSourcePrefixes::JavaScriptConsoleLog);

        m_runtimeResultsView.AddText(std::move(text));
    }

private:
    RuntimeResultsView& m_runtimeResultsView;
    bool m_prefixSource;
};
