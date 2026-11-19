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
                              std::shared_ptr<const TextSourceEditable> messages_text_source,
                              const SharableString& logic,
                              const SharableString& js_script)
{
    ASSERT(logic.IsSet() || js_script.IsSet());

    m_data.cancel_flag = false;
    m_data.dictionaries = std::move(dictionaries);
    m_data.messages_text_source = std::move(messages_text_source);

    SetApplicationProperties(properties);

    m_workbenchApplicationLoader = std::make_unique<WorkbenchApplicationLoader>(m_data);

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

    if( m_workbenchApplicationLoader->HasErrors() )
        throw CSProException("Compile Failed!");

    m_data.application->SetCompiled(true);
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


void WorkbenchEngine::CompileMessages()
{
    ASSERT(m_workbenchApplicationLoader != nullptr);

    m_data.system_message_manager = m_workbenchApplicationLoader->GetSystemMessages();
    ASSERT(m_data.system_message_manager->GetMessageFile().GetLoadParserMessages().empty());

    m_data.user_message_manager = m_workbenchApplicationLoader->GetUserMessages();

    for( const Logic::ParserMessage& parser_message : m_data.user_message_manager->GetMessageFile().GetLoadParserMessages() )
    {
        if( parser_message.type == Logic::ParserMessage::Type::Error )
            m_workbenchApplicationLoader->SetHasErrors();
    }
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
