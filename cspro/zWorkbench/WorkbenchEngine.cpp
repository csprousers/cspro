#include "StdAfx.h"
#include "WorkbenchEngine.h"
#include "WorkbenchApplicationLoader.h"
#include <zEngineO/ApplicationBuilder.h>


WorkbenchEngine::WorkbenchEngine(RuntimeResultsView& runtime_results_view)
    :   m_runtimeResultsView(runtime_results_view)
{
}


void WorkbenchEngine::Compile(const WorkbenchProperties& properties,
                              std::shared_ptr<const std::vector<std::shared_ptr<CDataDict>>> dictionaries,
                              const SharableString& messages,
                              const SharableString& logic,
                              const SharableString& js_script)
{
    m_data.cancel_flag = false;

    m_data.dictionaries = std::move(dictionaries);

    SetApplicationProperties(properties);

    // build the workbench script application
    BuildApplication(std::make_unique<WorkbenchApplicationLoader>(m_data), EngineAppType::Script);

    ASSERT(messages.IsSet());
    CompileMessages(*messages);

    if( logic.IsSet() )
        CompileLogic(*logic);

    if( js_script.IsSet() )
        CompileJavaScript(*js_script);
}


void WorkbenchEngine::SetApplicationProperties(const WorkbenchProperties& properties)
{
    m_data.wb_properties = properties.GetWBProperties();
    m_data.application = std::make_unique<Application>(properties.GetApplication());

    // add any open dictionaries as external dictionaries
    if( m_data.dictionaries != nullptr )
    {
        ASSERT(m_data.wb_properties.add_open_dictionaries);

        std::set<std::string> dictionary_names;

        for( const std::shared_ptr<CDataDict>& dictionary : *m_data.dictionaries )
        {
            // in case there are multiple dictionaries with the same name
            // (e.g., two working storage dictionaries), only add the "first" one
            if( dictionary_names.contains(dictionary->GetName()) )
                continue;

            dictionary_names.insert(dictionary->GetName());

            m_data.application->AddDictionaryDescription(DictionaryDescription(
                dictionary->GetFilePath(),
                std::string(), // parent_file_path,
                DictionaryType::External
            ));

            m_data.application->AddExternalDictionary(dictionary->GetFilePath());
        }
    }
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
    ASSERT(!m_data.cancel_flag);
    // WB_TODO
}
