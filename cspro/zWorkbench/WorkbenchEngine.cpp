#include "StdAfx.h"
#include "WorkbenchEngine.h"
#include "WorkbenchApplicationLoader.h"
#include "WorkbenchLogicCompiler.h"
#include "WorkbenchLogicInterpreter.h"
#include "WorkbenchRuntimeDriver.h"
#include <zEngineO/ApplicationBuilder.h>


WorkbenchEngine::WorkbenchEngine(RuntimeResultsView& runtime_results_view)
    :   m_data(runtime_results_view),
        m_engineData(*m_data.engine_data),
        m_interpreter(nullptr)
{
}


void WorkbenchEngine::Compile(std::shared_ptr<WorkbenchApplicationLoader> workbench_application_loader,
                              const WorkbenchProperties& properties)
{
    ASSERT(workbench_application_loader != nullptr);
    m_workbenchApplicationLoader = std::move(workbench_application_loader);

    // reset the engine data
    m_engineData.ClearForRuntimeReuse();

    // create the Application object
    SetApplicationProperties(properties);

    // build the workbench script application
    BuildApplication(m_workbenchApplicationLoader, EngineAppType::Script);

    // compile the messages
    CompileMessages();

    // create the compiler
    ASSERT(!m_data.application->IsCompiled());

    WorkbenchLogicCompiler logic_compiler(m_data, m_workbenchApplicationLoader);

    // add the external dictionaries
    logic_compiler.AddApplicationObjects();

    // compile the logic and / or JavaScript
    CompileLogic(logic_compiler);
    CompileJavaScript(logic_compiler);

    m_data.application->SetCompiled(true);
}


void WorkbenchEngine::SetApplicationProperties(const WorkbenchProperties& properties)
{
    m_data.wb_properties = properties.GetWBProperties();

    m_data.application = std::make_unique<Application>(properties.GetApplication());
    m_engineData.application = m_data.application.get();

    // add the messages
    ASSERT(m_data.application->GetMessageFiles().empty());
    m_data.application->AddMessageFile(m_workbenchApplicationLoader->GetAppMessageFile());

    // add JavaScript
    ASSERT(m_data.application->GetCodeFiles().empty());
    const CodeFile* const js_code_file = m_workbenchApplicationLoader->GetJavaScriptCodeFile();

    if( js_code_file != nullptr )
        m_data.application->AddCodeFile(*js_code_file);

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
    ASSERT(m_engineData.system_message_manager != nullptr);
    ASSERT(m_engineData.system_message_manager->GetMessageFile().GetLoadParserMessages().empty());

    m_engineData.user_message_manager = m_workbenchApplicationLoader->GetUserMessages();
    ASSERT(m_engineData.user_message_manager != nullptr);

    for( const Logic::ParserMessage& parser_message : m_engineData.user_message_manager->GetMessageFile().GetLoadParserMessages() )
        m_workbenchApplicationLoader->AddParserMessage(parser_message);
}


void WorkbenchEngine::CompileLogic(LogicCompiler& logic_compiler)
{
    ASSERT(m_workbenchApplicationLoader != nullptr);

    if( m_workbenchApplicationLoader->GetLogicTextSource() == nullptr )
    {
        m_logicProgramIndex.reset();
        return;
    }

    logic_compiler.SetSourceBuffer(*m_workbenchApplicationLoader->GetLogicTextSource());

    m_logicProgramIndex = logic_compiler.CompileSourceBuffer(nullptr);
}


void WorkbenchEngine::CompileJavaScript(LogicCompiler& logic_compiler)
{
    ASSERT(( ( m_workbenchApplicationLoader->GetJavaScriptCodeFile() != nullptr ) ? 1 : 0 ) == m_data.application->GetCodeFiles().size());

    if( !m_data.application->GetCodeFiles().empty() )
        logic_compiler.CompileExternalCode();
}


void WorkbenchEngine::CancelOperation()
{
    if( m_interpreter != nullptr )
        m_interpreter->m_bStopProc = true;
}


void WorkbenchEngine::Run()
{
    ASSERT(m_engineData.runtime_driver == nullptr);
    m_engineData.runtime_driver = std::make_unique<WorkbenchRuntimeDriver>(m_data);

    WorkbenchLogicInterpreter interpreter(m_data);
    const RAII::SetValueAndRestoreOnDestruction interpreter_modifier(m_interpreter, &interpreter);

    interpreter.RunWorkbench(m_logicProgramIndex);
}
