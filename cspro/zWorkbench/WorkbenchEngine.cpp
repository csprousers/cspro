#include "StdAfx.h"
#include "WorkbenchEngine.h"
#include "WorkbenchApplicationLoader.h"
#include "WorkbenchEngineAccessor.h"
#include "WorkbenchLogicCompiler.h"
#include "WorkbenchLogicInterpreter.h"
#include <zEngineO/ApplicationBuilder.h>
#include <zEngineO/EngineData.h>


WorkbenchEngine::WorkbenchEngine(RuntimeResultsView& runtime_results_view)
    :   m_data(runtime_results_view),
        m_interpreter(nullptr),
        m_logicProgramIndex(-1)
{
}


void WorkbenchEngine::Compile(std::shared_ptr<WorkbenchApplicationLoader> workbench_application_loader,
                              const WorkbenchProperties& properties)
{
    ASSERT(workbench_application_loader != nullptr);
    m_workbenchApplicationLoader = std::move(workbench_application_loader);

    SetApplicationProperties(properties);

    ResetEngineData();

    // build the workbench script application
    BuildApplication(m_workbenchApplicationLoader, EngineAppType::Script);

    // compile the messages
    CompileMessages();

    // compile the logic and / or JavaScript
    ASSERT(!m_data.application->IsCompiled());

    WorkbenchLogicCompiler logic_compiler(m_data, m_workbenchApplicationLoader);

    // add the external dictionaries
    logic_compiler.AddApplicationObjects();

    CompileLogic(logic_compiler);
    CompileJavaScript(logic_compiler);

    m_data.application->SetCompiled(true);
}


void WorkbenchEngine::SetApplicationProperties(const WorkbenchProperties& properties)
{
    m_data.wb_properties = properties.GetWBProperties();
    m_data.application = std::make_unique<Application>(properties.GetApplication());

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


void WorkbenchEngine::ResetEngineData()
{
    if( m_data.engine_data == nullptr )
    {
        m_data.engine_data = std::make_unique<EngineData>(std::make_unique<WorkbenchEngineAccessor>());
    }

    else
    {
        m_data.engine_data->ClearForRuntimeReuse();
    }

    m_data.engine_data->application = m_data.application.get();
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


void WorkbenchEngine::CompileLogic(LogicCompiler& logic_compiler)
{
    ASSERT(m_workbenchApplicationLoader != nullptr);

    if( m_workbenchApplicationLoader->GetLogicTextSource() == nullptr )
        return;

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
    WorkbenchLogicInterpreter interpreter(m_data);
    const RAII::SetValueAndRestoreOnDestruction interpreter_modifier(m_interpreter, &interpreter);

    interpreter.RunWorkbench(m_logicProgramIndex);
}
