#pragma once

#include <zListingO/Lister.h>

class RuntimeResultsView;


class RuntimeResultsLister : public Listing::Lister
{
public:
    RuntimeResultsLister(RuntimeResultsView& runtime_results_view);

protected:
    void WriteMessages(const Messages& messages) override;

private:
    RuntimeResultsView& m_runtimeResultsView;
};
