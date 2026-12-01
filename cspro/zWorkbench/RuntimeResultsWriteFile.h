#pragma once

#include <zListingO/WriteFile.h>
#include <zDesignerF/RuntimeResultsView.h>


class RuntimeResultsWriteFile : public Listing::WriteFile
{
public:
    RuntimeResultsWriteFile(RuntimeResultsView& runtime_results_view)
        :   m_runtimeResultsView(runtime_results_view)
    {
    }

    void WriteLine(SharableString text) override
    {
        m_runtimeResultsView.AddText(std::move(text));
    }

private:
    RuntimeResultsView& m_runtimeResultsView;
};
