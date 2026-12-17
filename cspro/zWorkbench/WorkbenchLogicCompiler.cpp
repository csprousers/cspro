#include "StdAfx.h"
#include "WorkbenchLogicCompiler.h"
#include "WorkbenchApplicationLoader.h"
#include <zMessageO/SystemMessageFormatter.h>
#include <zLogicO/DeprecationWarnings.h>


WorkbenchLogicCompiler::WorkbenchLogicCompiler(WorkbenchData& data, std::shared_ptr<WorkbenchApplicationLoader> workbench_application_loader)
    :   DynamicLogicCompiler_COMPILER_DLL_TODO(data.engine_data),
        m_data(data),
        m_workbenchApplicationLoader(std::move(workbench_application_loader)),
        m_loneAlphaFunctionCallTester(1, false)
{
    ASSERT(m_workbenchApplicationLoader != nullptr);
}


WorkbenchLogicCompiler::~WorkbenchLogicCompiler() = default;


void WorkbenchLogicCompiler::FormatMessageAndProcessParserMessage(Logic::ParserMessage& parser_message, va_list parg)
{
    if( ShouldSuppressErrorReporting() )
        return;

    // conditionally issue deprecation warnings
    if( parser_message.IsDeprecationWarning() && !DeprecationWarnings::Issue(parser_message) )
        return;

    parser_message.message_text = m_engineData->GetSystemMessageFormatter().GetFormattedMessageVA(
        parser_message.message_number,
        parg
    );

    m_workbenchApplicationLoader->AddParserMessage(parser_message);
}


std::tuple<int, bool>& WorkbenchLogicCompiler::get_COMPILER_DLL_TODO_m_loneAlphaFunctionCallTester()
{
    return m_loneAlphaFunctionCallTester;
}
