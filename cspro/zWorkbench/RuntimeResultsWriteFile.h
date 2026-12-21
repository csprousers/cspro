#pragma once

#include <zWorkbench/MessageSourcePrefixes.h>
#include <zListingO/WriteFile.h>
#include <zDesignerF/RuntimeResultsView.h>


class RuntimeResultsWriteFile : public Listing::WriteFile
{
public:
    RuntimeResultsWriteFile(RuntimeResultsView& runtime_results_view, const bool prefix_source)
        :   m_runtimeResultsView(runtime_results_view),
            m_prefixSource(prefix_source)
    {
    }

    void WriteLine(SharableString text) override
    {
        if( m_prefixSource )
            MessageSourcePrefixes::Prefix(text, MessageSourcePrefixes::WriteFile);

        m_runtimeResultsView.AddText(std::move(text));
    }

private:
    RuntimeResultsView& m_runtimeResultsView;
    bool m_prefixSource;
};
