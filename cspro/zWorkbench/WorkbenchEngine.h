#pragma once

#include <zWorkbench/WorkbenchData.h>

class RuntimeResultsView;


// --------------------------------------------------------------------------
// WorkbenchEngine
//
// Runtime operations are run in a thread using the WorkbenchExecutor.
// --------------------------------------------------------------------------

class WorkbenchEngine
{
public:
    WorkbenchEngine(RuntimeResultsView& runtime_results_view);

    // Returns the cancelation flag.
    CancelFlag& GetCancelFlag() noexcept { return m_data.cancel_flag; }

    // Resets any variables related to previously compiled bytecode and
    // compiles the provided sources. The SharableString::IsSet method
    // is used to determine whether the logic and / or JavaScript
    // is compiled.
    void Compile(const WorkbenchProperties& properties,
                 std::shared_ptr<const std::vector<std::shared_ptr<CDataDict>>> dictionaries,
                 const SharableString& messages,
                 const SharableString& logic,
                 const SharableString& js_script);

private:
    friend class WorkbenchExecutor;

    // Runs compiled bytecode.
    void Run();

private:
    void SetApplicationProperties(const WorkbenchProperties& properties);

    void CompileMessages(const std::string& messages);
    void CompileLogic(const std::string& logic);
    void CompileJavaScript(const std::string& js_script);

private:
    RuntimeResultsView& m_runtimeResultsView;
    WorkbenchData m_data;
};
