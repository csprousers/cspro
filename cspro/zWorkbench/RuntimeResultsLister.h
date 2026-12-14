#pragma once

#include <zListingO/Lister.h>

class RuntimeResultsView;


class RuntimeResultsLister : public Listing::Lister
{
public:
    RuntimeResultsLister(RuntimeResultsView& runtime_results_view, bool prefix_source);

protected:
    void WriteMessages(const Messages& messages) override;

private:
    RuntimeResultsView& m_runtimeResultsView;
    bool m_prefixSource;
};
