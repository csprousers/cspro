#pragma once

#include <zWorkbench/WorkbenchData.h>
#include <zEngineO/Interpreter/LogicInterpreter.h>


class WorkbenchLogicInterpreter : public LogicInterpreter
{
public:
    WorkbenchLogicInterpreter(WorkbenchData& data);

    void RunWorkbench();

protected:
    void OpenListingFile() override;
    void CloseListingFile() override;

    Engine::Value EvaluateJavaScriptAtRuntimeStart() override;
    bool EvaluateJavaScriptAtRuntimeStartWithFullRuntimeAccess() const override;

private:
    static CSProException CreateUnimplementedException(const char* missing_method);

    std::string GetCurrentProcName() const override;
    Engine::Value ExecuteInstructions(int program_index) override;
    void IssueMessageWorker(MessageType message_type, int message_number, ...) override;
    std::string GetFormattedMessageWorker(int message_number, ...) override;
    Engine::Value evalexpr_INTERPRETER_DLL_TODO(Engine::Value (CIntDriver::*instruction)(int), int program_index) override;
    double evalexpr_INTERPRETER_DLL_TODO(double (CIntDriver::*instruction)(int), int program_index) override;
    SharableString EvaluateTextFill(int program_index) override;
    InterpreterExecuteResult Report_Evaluate_INTERPRETER_DLL_TODO(Report& report) override;
    Engine::Value RunSoonToBeRemovedFeature(std::string_view feature_sv, int program_index, void* tag) override;
    bool HasSpecialFunction(SpecialFunction::Code special_function) override;
    Engine::Value ExecSpecialFunction(int symbol_index, SpecialFunction::Code special_function, std::vector<std::variant<double, SharableString>> arguments) override;
    int Get_m_iExSymbol_INTERPRETER_DLL_TODO() override;
    Symbol* GetFromSymbolOrEngineItemWorker_INTERPRETER_DLL_TODO(const SymbolReference<Symbol*>& symbol_reference, bool use_exceptions) override;
    std::shared_ptr<Symbol> GetFromSymbolOrEngineItemWorker_INTERPRETER_DLL_TODO(const SymbolReference<std::shared_ptr<Symbol>>& symbol_reference, bool use_exceptions) override;
    EvaluatedEngineItemSubscript EvaluateEngineItemSubscript(const EngineItem& engine_item, const Nodes::ItemSubscript& item_subscript_node) override;
    bool IsDataAccessible(const Symbol& symbol, bool issue_error_if_inaccessible) override;
    int SelectDlgHelper_pre77(int iFunCode, const CString& csHeading, const std::vector<std::vector<CString>*>* paData, const std::vector<CString>* paColumnTitles, std::vector<bool>* pbaSelections, const std::vector<PortableColor>* row_text_colors) override;
    EngineParadataDriver& GetEngineParadataDriver_INTERPRETER_DLL_TODO() override;
    Engine::Value CallUserFunction(UserFunction& user_function, UserFunctionArgumentEvaluator& argument_evaluator) override;
    void ExecuteCallbackUserFunction(int field_symbol_index, UserFunctionArgumentEvaluator& argument_evaluator) override;
    std::unique_ptr<UserFunctionArgumentEvaluator> EvaluateArgumentsForCallbackUserFunction(int program_index, FunctionCode function_code) override;
    Engine::Value ex_Freq_view(const NamedFrequency& named_frequency, const ViewerOptions* viewer_options, int frequency_parameters_node_index) override;
    Engine::Value exCase_view(const CSymbolDict& dictionary, const ViewerOptions* viewer_options) override;
    Engine::Value ExExecPFF_INTERPRETER_DLL_TODO(LogicPff& logic_pff) override;
    FrequencyDriver* GetFrequencyDriver_INTERPRETER_DLL_TODO() override;
    void AssignValueToVART_INTERPRETER_DLL_TODO(int variable_compilation, double value) override;
    void AssignValueToVART_INTERPRETER_DLL_TODO(int variable_compilation, SharableString value) override;
    void AssignValueToVART_INTERPRETER_DLL_TODO(VART& vart, int zero_based_occurrence, double value) override;
    void AssignValueToVART_INTERPRETER_DLL_TODO(VART& vart, int zero_based_occurrence, SharableString value) override;
    double EvaluateVARTValue_double_INTERPRETER_DLL_TODO(int variable_compilation) override;
    SharableString EvaluateVARTValue_SharableString_INTERPRETER_DLL_TODO(int variable_compilation) override;
    Engine::Value ModifyVARTValue_INTERPRETER_DLL_TODO(int variable_compilation, const std::function<void(double&)>& modify_value_function, std::unique_ptr<Paradata::FieldInfo>* paradata_field_info = nullptr) override;
    Engine::Value ModifyVARTValue_INTERPRETER_DLL_TODO(int variable_compilation, const std::function<void(SharableString&)>& modify_value_function, std::unique_ptr<Paradata::FieldInfo>* paradata_field_info = nullptr) override;
    int SymbolTableSearch_INTERPRETER_DLL_TODO(std::string_view full_symbol_name_sv, SymbolType preferred_symbol_type, const std::vector<SymbolType>* allowable_symbol_types) const override;
    bool GetRequestIssued_INTERPRETER_DLL_TODO() const override;
    void Execute_INTERPRETER_DLL_TODO(bool before_running_callback_function) override;
    Paradata::ParadataDriver& GetParadataDriver_INTERPRETER_DLL_TODO() override;
    void ClearParadataCachedObjects_INTERPRETER_DLL_TODO() override;
    const CSettings* GetSettings_INTERPRETER_DLL_TODO() const override;
    Listing::WriteFile* GetWriteFile_INTERPRETER_DLL_TODO() override;
    MessageEvaluator& GetUserMessageEvaluator_INTERPRETER_DLL_TODO() override;
    MessageManager& GetUserMessageManager_INTERPRETER_DLL_TODO() override;
    std::shared_ptr<SystemMessageIssuer> GetSharedSystemMessageIssuer_INTERPRETER_DLL_TODO() override;
    int HandleErrorMessage_INTERPRETER_DLL_TODO(MessageType message_type, const RuntimeMessage& runtime_message) override;
    bool InAdvance_INTERPRETER_DLL_TODO() const override;
    LoopStack& GetLoopStack() override;
    bool Get_m_bStopExec_INTERPRETER_DLL_TODO() const override;
    void SetStopCode_INTERPRETER_DLL_TODO() const override;
    std::unique_ptr<EngineDictionaryModifier> CreateEngineDictionaryModifier_INTERPRETER_DLL_TODO(Symbol& symbol) override;

private:
    WorkbenchData& m_data;
};
