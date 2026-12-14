#include "StdAfx.h"
#include "WorkbenchLogicInterpreter.h"
#include "RuntimeResultsLister.h"
#include "RuntimeResultsSystemMessageIssuer.h"
#include "RuntimeResultsWriteFile.h"
#include "WorkbenchParadataDriver.h"
#include <zToolsO/ApplicationInterfaceCreator.h>
#include <zMessageO/RuntimeMessage.h>
#include <zEngineO/Interpreter/ProgramControlException.h>
#include <zEngineO/Nodes/BaseNodes.h>
#include <engine/InterpreterAccessor.h>


WorkbenchLogicInterpreter::WorkbenchLogicInterpreter(WorkbenchData& data)
    :   LogicInterpreter(data.engine_data, ApplicationInterface::Create()),
        m_data(data)
{
}


void WorkbenchLogicInterpreter::RunWorkbench(const std::optional<int> logic_program_index)
{
    StartRuntime();

    if( logic_program_index.has_value() )
    {
        Engine::Value result = ExecuteInstructions(*logic_program_index);

        if( ( m_data.wb_properties.display_last_result == WBProperties::DisplayLastResult::Always ) ||
            ( m_data.wb_properties.display_last_result == WBProperties::DisplayLastResult::WhenNotUndefined && !result.IsUndefined() ) )
        {
            SharableString result_text = std::move(result).as<SharableString>();

            if( m_data.wb_properties.display_message_sources )
                MessageSourcePrefixes::Prefix(result_text, MessageSourcePrefixes::LogicResult);

            m_data.runtime_results_view.AddText(std::move(result_text));
        }
    }

    StopRuntime();
}


void WorkbenchLogicInterpreter::OpenListingFile()
{
    ASSERT(m_engineData->lister == nullptr);

    m_engineData->lister = std::make_unique<RuntimeResultsLister>(
        m_data.runtime_results_view,
        m_data.wb_properties.display_message_sources
    );

    m_engineData->system_message_issuer = std::make_unique<RuntimeResultsSystemMessageIssuer>(
        this,
        m_data.runtime_results_view,
        m_data.wb_properties.display_message_sources
    );
}


void WorkbenchLogicInterpreter::CloseListingFile()
{
    ASSERT(m_engineData->lister != nullptr);
    m_engineData->lister.reset();
}


std::unique_ptr<Listing::WriteFile> WorkbenchLogicInterpreter::OpenWriteFile()
{
    return std::make_unique<RuntimeResultsWriteFile>(m_data.runtime_results_view, m_data.wb_properties.display_message_sources);
}


std::unique_ptr<InterpreterParadataDriver> WorkbenchLogicInterpreter::CreateParadataDriver()
{
    return std::make_unique<WorkbenchParadataDriver>(*this, m_data.runtime_results_view, m_data.wb_properties.display_message_sources);
}


Engine::Value WorkbenchLogicInterpreter::EvaluateJavaScriptAtRuntimeStart()
{
    Engine::Value value = LogicInterpreter::EvaluateJavaScriptAtRuntimeStart();

    if( ( m_data.wb_properties.display_last_result == WBProperties::DisplayLastResult::Always ) ||
        ( m_data.wb_properties.display_last_result == WBProperties::DisplayLastResult::WhenNotUndefined && !value.IsUndefined() ) )
    {
        SharableString value_text = value.as<SharableString>();

        if( m_data.wb_properties.display_message_sources )
            MessageSourcePrefixes::Prefix(value_text, MessageSourcePrefixes::JavaScriptResult);

        m_data.runtime_results_view.AddText(std::move(value_text));
    }

    return value;
}


Engine::Value WorkbenchLogicInterpreter::ExecuteInstructions(int program_index)
{
    std::optional<Engine::Value> last_evaluated_value;

    // execute a block of statements
    while( program_index >= 0 && !m_bStopProc )
    {
        const auto& statement_node = GetNode<Nodes::Statement>(program_index);

        try
        {
            last_evaluated_value = ExecuteInstruction(statement_node.function_code, program_index);
        }

        catch( LogicStackSaver& logic_stack_saver )
        {
            // add the next statement to the logic stack
            logic_stack_saver.PushStatement(statement_node.next_st);
            throw;
        }

        // advance to the next statement
        program_index = statement_node.next_st;

#if 0 // INTERPRETER_DLL_TODO reference from CIntDriver::ExecuteProgramStatements
        // update the execution flags
        m_bStopExec = ( m_bSkipStmt || m_bStopProc );

        if( GetRequestIssued() )
            break;
#endif
    }

    // return the last evaluated value
    if( last_evaluated_value.has_value() )
        return std::move(*last_evaluated_value);

    return Engine::Value::Undefined<double>();
}


int WorkbenchLogicInterpreter::HandleErrorMessage(const MessageType message_type, const RuntimeMessage& runtime_message)
{
    std::optional<int> selected_button;

    if( m_data.wb_properties.errmsg_mode != WBProperties::ErrmsgMode::Display )
    {
        ASSERT(m_engineData->lister != nullptr);
        m_engineData->lister->Write(message_type, runtime_message.message_number_for_display, runtime_message.message_text);
    }

    if( m_data.wb_properties.errmsg_mode != WBProperties::ErrmsgMode::Log )
    {
        selected_button = DisplayUserMessage(message_type, runtime_message);
    }

    return selected_button.value_or(1);
}


const std::string& WorkbenchLogicInterpreter::GetCurrentApplicationFilePath()
{
    // the workbench does not have an application file, so we will create a fake application file path;
    // this path is mostly used for the purpose of creating absolute paths from relative paths, so it
    // does not need to point to a real file
    if( m_fakeApplicationFilePath.empty() )
    {
        ASSERT(!m_engineData->application->GetMessageFiles().empty());

        m_fakeApplicationFilePath = Path::Combine(
            PortableFunctions::PathGetDirectory(m_engineData->application->GetMessageFiles().front().GetFilePath()),
            "fake.app"
        );
    }

    return m_fakeApplicationFilePath;
}


std::string WorkbenchLogicInterpreter::GetCurrentProcName() const
{
    return "Logic Workbench";
}


const CSettings* WorkbenchLogicInterpreter::GetSettings_INTERPRETER_DLL_TODO() const
{
    return nullptr;
}



// --------------------------------------------------------------------------
// implementations of methods that must be overridden (INTERPRETER_DLL_TODO)
//
// CIntDrive implements each of these, but for now these methods will
// simply throw exceptions
// --------------------------------------------------------------------------

CSProException WorkbenchLogicInterpreter::CreateUnimplementedException(const char* const missing_method)
{
    return CSProException("There was an error running the engine. CSPro currently supports the dynamic execution "
                          "of only some logic statements and functions. Missing method: %s",
                          ( missing_method != nullptr ) ? missing_method : ReturnProgrammingError("<unknown>"));
}


#pragma warning(disable:4100) // 'identifier': unreferenced formal parameter

Engine::Value WorkbenchLogicInterpreter::evalexpr_INTERPRETER_DLL_TODO(Engine::Value (CIntDriver::*instruction)(int), int program_index) { throw CreateUnimplementedException("evalexpr_INTERPRETER_DLL_TODO"); }
double WorkbenchLogicInterpreter::evalexpr_INTERPRETER_DLL_TODO(double (CIntDriver::*instruction)(int), int program_index) { throw CreateUnimplementedException("evalexpr_INTERPRETER_DLL_TODO"); }
InterpreterExecuteResult WorkbenchLogicInterpreter::Report_Evaluate_INTERPRETER_DLL_TODO(Report& report) { throw CreateUnimplementedException("Report_Evaluate_INTERPRETER_DLL_TODO"); }
Engine::Value WorkbenchLogicInterpreter::RunSoonToBeRemovedFeature(std::string_view feature_sv, int program_index, void* tag) { throw CreateUnimplementedException("RunSoonToBeRemovedFeature"); }
Engine::Value WorkbenchLogicInterpreter::ExecSpecialFunction(int symbol_index, SpecialFunction::Code special_function, std::vector<std::variant<double, SharableString>> arguments) { throw CreateUnimplementedException("ExecSpecialFunction"); }
int WorkbenchLogicInterpreter::Get_m_iExSymbol_INTERPRETER_DLL_TODO() { throw CreateUnimplementedException("Get_m_iExSymbol_INTERPRETER_DLL_TODO"); }
Symbol* WorkbenchLogicInterpreter::GetFromSymbolOrEngineItemWorker_INTERPRETER_DLL_TODO(const SymbolReference<Symbol*>& symbol_reference, bool use_exceptions) { throw CreateUnimplementedException("GetFromSymbolOrEngineItemWorker_INTERPRETER_DLL_TODO"); }
std::shared_ptr<Symbol> WorkbenchLogicInterpreter::GetFromSymbolOrEngineItemWorker_INTERPRETER_DLL_TODO(const SymbolReference<std::shared_ptr<Symbol>>& symbol_reference, bool use_exceptions) { throw CreateUnimplementedException("GetFromSymbolOrEngineItemWorker_INTERPRETER_DLL_TODO"); }
EvaluatedEngineItemSubscript WorkbenchLogicInterpreter::EvaluateEngineItemSubscript(const EngineItem& engine_item, const Nodes::ItemSubscript& item_subscript_node) { throw CreateUnimplementedException("EvaluateEngineItemSubscript"); }
bool WorkbenchLogicInterpreter::IsDataAccessible(const Symbol& symbol, bool issue_error_if_inaccessible) { throw CreateUnimplementedException("IsDataAccessible"); }
int WorkbenchLogicInterpreter::SelectDlgHelper_pre77(int iFunCode, const CString& csHeading, const std::vector<std::vector<CString>*>* paData, const std::vector<CString>* paColumnTitles, std::vector<bool>* pbaSelections, const std::vector<PortableColor>* row_text_colors) { throw CreateUnimplementedException("SelectDlgHelper_pre77"); }
Engine::Value WorkbenchLogicInterpreter::CallUserFunction(UserFunction& user_function, UserFunctionArgumentEvaluator& argument_evaluator) { throw CreateUnimplementedException("CallUserFunction"); }
void WorkbenchLogicInterpreter::ExecuteCallbackUserFunction(int field_symbol_index, UserFunctionArgumentEvaluator& argument_evaluator) { throw CreateUnimplementedException("ExecuteCallbackUserFunction"); }
std::unique_ptr<UserFunctionArgumentEvaluator> WorkbenchLogicInterpreter::EvaluateArgumentsForCallbackUserFunction(int program_index, FunctionCode function_code) { throw CreateUnimplementedException("EvaluateArgumentsForCallbackUserFunction"); }
Engine::Value WorkbenchLogicInterpreter::ex_Freq_view(const NamedFrequency& named_frequency, const ViewerOptions* viewer_options, int frequency_parameters_node_index) { throw CreateUnimplementedException("ex_Freq_view"); }
Engine::Value WorkbenchLogicInterpreter::exCase_view(const CSymbolDict& dictionary, const ViewerOptions* viewer_options) { throw CreateUnimplementedException("exCase_view"); }
Engine::Value WorkbenchLogicInterpreter::ExExecPFF_INTERPRETER_DLL_TODO(LogicPff& logic_pff) { throw CreateUnimplementedException("ExExecPFF_INTERPRETER_DLL_TODO"); }
FrequencyDriver* WorkbenchLogicInterpreter::GetFrequencyDriver_INTERPRETER_DLL_TODO() { throw CreateUnimplementedException("GetFrequencyDriver_INTERPRETER_DLL_TODO"); }
void WorkbenchLogicInterpreter::AssignValueToVART_INTERPRETER_DLL_TODO(int variable_compilation, double value) { throw CreateUnimplementedException("AssignValueToVART_INTERPRETER_DLL_TODO"); }
void WorkbenchLogicInterpreter::AssignValueToVART_INTERPRETER_DLL_TODO(int variable_compilation, SharableString value) { throw CreateUnimplementedException("AssignValueToVART_INTERPRETER_DLL_TODO"); }
void WorkbenchLogicInterpreter::AssignValueToVART_INTERPRETER_DLL_TODO(VART& vart, int zero_based_occurrence, double value) { throw CreateUnimplementedException("AssignValueToVART_INTERPRETER_DLL_TODO"); }
void WorkbenchLogicInterpreter::AssignValueToVART_INTERPRETER_DLL_TODO(VART& vart, int zero_based_occurrence, SharableString value) { throw CreateUnimplementedException("AssignValueToVART_INTERPRETER_DLL_TODO"); }
double WorkbenchLogicInterpreter::EvaluateVARTValue_double_INTERPRETER_DLL_TODO(int variable_compilation) { throw CreateUnimplementedException("EvaluateVARTValue_double_INTERPRETER_DLL_TODO"); }
SharableString WorkbenchLogicInterpreter::EvaluateVARTValue_SharableString_INTERPRETER_DLL_TODO(int variable_compilation) { throw CreateUnimplementedException("EvaluateVARTValue_SharableString_INTERPRETER_DLL_TODO"); }
Engine::Value WorkbenchLogicInterpreter::ModifyVARTValue_INTERPRETER_DLL_TODO(int variable_compilation, const std::function<void(double&)>& modify_value_function, std::unique_ptr<Paradata::FieldInfo>* paradata_field_info/* = nullptr*/) { throw CreateUnimplementedException("ModifyVARTValue_INTERPRETER_DLL_TODO"); }
Engine::Value WorkbenchLogicInterpreter::ModifyVARTValue_INTERPRETER_DLL_TODO(int variable_compilation, const std::function<void(SharableString&)>& modify_value_function, std::unique_ptr<Paradata::FieldInfo>* paradata_field_info/* = nullptr*/) { throw CreateUnimplementedException("ModifyVARTValue_INTERPRETER_DLL_TODO"); }
int WorkbenchLogicInterpreter::SymbolTableSearch_INTERPRETER_DLL_TODO(std::string_view full_symbol_name_sv, SymbolType preferred_symbol_type, const std::vector<SymbolType>* allowable_symbol_types) const { throw CreateUnimplementedException("SymbolTableSearch_INTERPRETER_DLL_TODO"); }
bool WorkbenchLogicInterpreter::GetRequestIssued_INTERPRETER_DLL_TODO() const { throw CreateUnimplementedException("GetRequestIssued_INTERPRETER_DLL_TODO"); }
void WorkbenchLogicInterpreter::Execute_INTERPRETER_DLL_TODO(bool before_running_callback_function) { throw CreateUnimplementedException("Execute_INTERPRETER_DLL_TODO"); }
bool WorkbenchLogicInterpreter::InAdvance_INTERPRETER_DLL_TODO() const { throw CreateUnimplementedException("InAdvance_INTERPRETER_DLL_TODO"); }
bool WorkbenchLogicInterpreter::Get_m_bStopExec_INTERPRETER_DLL_TODO() const { throw CreateUnimplementedException("Get_m_bStopExec_INTERPRETER_DLL_TODO"); }
void WorkbenchLogicInterpreter::SetStopCode_INTERPRETER_DLL_TODO() const { throw CreateUnimplementedException("SetStopCode_INTERPRETER_DLL_TODO"); }
std::unique_ptr<EngineDictionaryModifier> WorkbenchLogicInterpreter::CreateEngineDictionaryModifier_INTERPRETER_DLL_TODO(Symbol& symbol) { throw CreateUnimplementedException("CreateEngineDictionaryModifier_INTERPRETER_DLL_TODO"); }
