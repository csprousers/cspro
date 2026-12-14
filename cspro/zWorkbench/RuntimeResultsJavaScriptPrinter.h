#include <zJavaScript/Executor.h>


class RuntimeResultsJavaScriptPrinter : public JavaScript::Printer
{
public:
    RuntimeResultsJavaScriptPrinter(RuntimeResultsView& runtime_results_view)
        :   m_runtimeResultsView(runtime_results_view)
    {
    }

private:
    void OnPrint(SharableString text) override
    {
        m_runtimeResultsView.AddText(std::move(text));
    }

    void OnConsoleLog(SharableString text) override
    {
        m_runtimeResultsView.AddText(std::move(text));
    }

private:
    RuntimeResultsView& m_runtimeResultsView;
};
