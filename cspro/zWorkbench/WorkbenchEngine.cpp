#include "StdAfx.h"
#include "WorkbenchEngine.h"
#include "WorkbenchApplicationLoader.h"
#include <zEngineO/ApplicationBuilder.h>


WorkbenchEngine::WorkbenchEngine(RuntimeResultsView& runtime_results_view)
    :   m_runtimeResultsView(runtime_results_view)
{
}


void WorkbenchEngine::Compile(std::shared_ptr<WorkbenchApplicationLoader> workbench_application_loader,
                              const WorkbenchProperties& properties,
                              const SharableString& logic,
                              const SharableString& js_script)
{
    ASSERT(workbench_application_loader != nullptr);
    ASSERT(logic.IsSet() || js_script.IsSet());

    m_workbenchApplicationLoader = std::move(workbench_application_loader);

    m_data.cancel_flag = false;

    SetApplicationProperties(properties);

    // build the workbench script application
    BuildApplication(m_workbenchApplicationLoader, EngineAppType::Script);

    // compile the messages
    CompileMessages();

    // compile the logic and / or JavaScript
    ASSERT(!m_data.application->IsCompiled());

    if( logic.IsSet() )
        CompileLogic(*logic);

    if( js_script.IsSet() )
        CompileJavaScript(*js_script);

    m_data.application->SetCompiled(true);
}


void WorkbenchEngine::SetApplicationProperties(const WorkbenchProperties& properties)
{
    m_data.wb_properties = properties.GetWBProperties();
    m_data.application = std::make_unique<Application>(properties.GetApplication());

    // add the messages
    ASSERT(m_data.application->GetMessageFiles().empty());
    m_data.application->AddMessageFile(m_workbenchApplicationLoader->GetAppMessageFile());

    // add any open dictionaries as external dictionaries
    const std::vector<std::shared_ptr<CDataDict>>* const dictionaries = m_workbenchApplicationLoader->GetDictionaries();

    if( dictionaries != nullptr )
    {
        ASSERT(m_data.wb_properties.add_open_dictionaries);

        std::set<std::string> dictionary_names;

        for( const std::shared_ptr<CDataDict>& dictionary : *dictionaries )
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


void WorkbenchEngine::CompileMessages()
{
    ASSERT(m_workbenchApplicationLoader != nullptr);

    m_workbenchApplicationLoader->GetSystemMessages();
    ASSERT(m_data.system_message_manager != nullptr);
    ASSERT(m_data.system_message_manager->GetMessageFile().GetLoadParserMessages().empty());

    m_workbenchApplicationLoader->GetUserMessages();
    ASSERT(m_data.user_message_manager != nullptr);

    for( const Logic::ParserMessage& parser_message : m_data.user_message_manager->GetMessageFile().GetLoadParserMessages() )
        m_workbenchApplicationLoader->AddParserMessage(parser_message);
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
