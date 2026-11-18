#include "StdAfx.h"
#include "WorkbenchEngine.h"


WorkbenchEngine::WorkbenchEngine(RuntimeResultsView& runtime_results_view)
    :   m_runtimeResultsView(runtime_results_view)
{
}


void WorkbenchEngine::Compile(WorkbenchProperties properties,
                              std::shared_ptr<const std::vector<std::shared_ptr<const CDataDict>>> dictionaries,
                              const SharableString messages,
                              const SharableString logic,
                              const SharableString js_script)
{
    m_cancelFlag = false;

    m_properties.emplace(std::move(properties));
    m_dictionaries = std::move(dictionaries);

    ASSERT(messages.IsSet());
    CompileMessages(*messages);

    if( logic.IsSet() )
        CompileLogic(*logic);

    if( js_script.IsSet() )
        CompileJavaScript(*js_script);
}


void WorkbenchEngine::CompileMessages(const std::string& messages)
{
    // WB_TODO
}


void WorkbenchEngine::CompileLogic(const std::string& logic)
{
    // WB_TODO
}


void WorkbenchEngine::CompileJavaScript(const std::string& js_script)
{
    // WB_TODO
}


void WorkbenchEngine::Run()
{
    ASSERT(!m_cancelFlag);
    // WB_TODO
}
