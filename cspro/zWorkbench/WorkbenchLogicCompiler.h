#pragma once

#include <zWorkbench/WorkbenchData.h>
#include <zEngineO/Compiler/DynamicLogicCompiler.h>

class WorkbenchApplicationLoader;


class WorkbenchLogicCompiler : public DynamicLogicCompiler_COMPILER_DLL_TODO
{
public:
    WorkbenchLogicCompiler(WorkbenchData& data, std::shared_ptr<WorkbenchApplicationLoader> workbench_application_loader);
    ~WorkbenchLogicCompiler();

protected:
    void FormatMessageAndProcessParserMessage(Logic::ParserMessage& parser_message, va_list parg) override;

    // overrides of functionality not currently allowed by DynamicLogicCompiler_COMPILER_DLL_TODO
    bool CompileExternalCodeJavaScript(const CodeFile& code_file) { return LogicCompiler::CompileExternalCodeJavaScript(code_file); }

private:
    WorkbenchData& m_data;
    std::shared_ptr<WorkbenchApplicationLoader> m_workbenchApplicationLoader;
};
