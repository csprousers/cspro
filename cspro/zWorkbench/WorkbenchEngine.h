#pragma once

#include <zToolsO/CancelFlag.h>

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
    CancelFlag& GetCancelFlag() noexcept { return m_cancelFlag; }

    // Resets any variables related to previously compiled bytecode and
    // compiles the provided sources. The SharableString::IsSet method
    // is used to determine whether the logic and / or JavaScript
    // is compiled.
    void Compile(WorkbenchProperties properties,
                 std::shared_ptr<const std::vector<std::shared_ptr<const CDataDict>>> dictionaries,
                 SharableString messages,
                 SharableString logic,
                 SharableString js_script);

private:
    friend class WorkbenchExecutor;

    // Runs compiled bytecode.
    void Run();

private:
    void CompileMessages(const std::string& messages);
    void CompileLogic(const std::string& logic);
    void CompileJavaScript(const std::string& js_script);

private:
    RuntimeResultsView& m_runtimeResultsView;
    CancelFlag m_cancelFlag;
    std::optional<WorkbenchProperties> m_properties;
    std::shared_ptr<const std::vector<std::shared_ptr<const CDataDict>>> m_dictionaries;
};
