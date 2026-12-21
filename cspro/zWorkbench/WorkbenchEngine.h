#pragma once

class LogicCompiler;
class RuntimeResultsView;
class WorkbenchApplicationLoader;
class WorkbenchLogicInterpreter;


// --------------------------------------------------------------------------
// WorkbenchEngine
//
// Runtime operations are run in a thread using the WorkbenchExecutor.
// --------------------------------------------------------------------------

class WorkbenchEngine
{
public:
    WorkbenchEngine(RuntimeResultsView& runtime_results_view);

    // Returns the workbench data.
    WorkbenchData& GetWorkbenchData() noexcept { return m_data; }

    // Resets any variables related to previously compiled bytecode and compiles
    // the inputs attached to the WorkbenchApplicationLoader. This compilation must
    // happen in the UI thread, as the text sources are accessed during compilation.
    void Compile(std::shared_ptr<WorkbenchApplicationLoader> workbench_application_loader,
                 const WorkbenchProperties& properties);

private:
    friend class WorkbenchExecutor;

    // Set the cancelation flag.
    void CancelOperation();

    // Runs compiled bytecode.
    void Run();

private:
    // Sets the application properties and sets EngineData::application.
    void SetApplicationProperties(const WorkbenchProperties& properties);

    // Compiles the messages and sets EngineData::system_message_manager
    // and EngineData::user_message_manager.
    void CompileMessages();

    void CompileLogic(LogicCompiler& logic_compiler);

    void CompileJavaScript(LogicCompiler& logic_compiler);

private:
    WorkbenchData m_data;
    EngineData& m_engineData;
    std::shared_ptr<WorkbenchApplicationLoader> m_workbenchApplicationLoader;
    WorkbenchLogicInterpreter* m_interpreter;
    std::optional<int> m_logicProgramIndex;
};
