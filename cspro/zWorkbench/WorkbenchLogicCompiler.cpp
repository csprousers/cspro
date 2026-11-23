#include "StdAfx.h"
#include "WorkbenchLogicCompiler.h"
#include "WorkbenchApplicationLoader.h"
#include <zMessageO/SystemMessageFormatter.h>
#include <zLogicO/DeprecationWarnings.h>


WorkbenchLogicCompiler::WorkbenchLogicCompiler(WorkbenchData& data, std::shared_ptr<WorkbenchApplicationLoader> workbench_application_loader)
    :   DynamicLogicCompiler_COMPILER_DLL_TODO(data.engine_data),
        m_data(data),
        m_workbenchApplicationLoader(std::move(workbench_application_loader))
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

    if( m_data.system_message_formatter == nullptr )
        m_data.system_message_formatter = std::make_unique<SystemMessageFormatter>();

    parser_message.message_text = m_data.system_message_formatter->GetFormattedMessageVA(parser_message.message_number, parg);

    m_workbenchApplicationLoader->AddParserMessage(parser_message);
}
