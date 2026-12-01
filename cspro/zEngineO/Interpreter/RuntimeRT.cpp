#include "stdafx.h"
#include "IncludesRT.h"
#include <zUtilO/Randomizer.h>
#include <zListingO/WriteFile.h>


EngineAppType LogicInterpreter::GetEngineAppType() const noexcept
{
    return ( m_engineData->application != nullptr )
        ? m_engineData->application->GetEngineAppType()
        : EngineAppType::Invalid;
}


void LogicInterpreter::StartRuntime()
{
    // reset the randomizer to its initial state
    Randomizer::Reset();

    // open the listing and write files
    OpenListingFile();

    m_writeFile = OpenWriteFile();

    // once a listing file is open, the system message issuer must be non-null
    ASSERT(m_engineData->system_message_issuer != nullptr);

    // the system and user message managers should also be non-null
    ASSERT(m_engineData->system_message_manager != nullptr && m_engineData->user_message_manager != nullptr);

    // create the paradata driver
    m_paradataDriver = CreateParadataDriver();
    ASSERT(m_paradataDriver != nullptr);

    // set the logic version
    if( m_engineData->application != nullptr )
        m_usingLogicSettingsV0 = ( m_engineData->application->GetLogicSettings().GetVersion() == LogicSettings::Version::V0 );

    // INTERPRETER_DLL_TODO initialize any variables used by CIntDriver
    OnStartRuntime();

    // run OnStart events
    m_engineData->runtime_events_processor.RunEventsOnStart();

    // evaluate any JavaScript added to the application
    if( m_engineData->javascript_processor != nullptr )
        EvaluateJavaScriptAtRuntimeStart();
}


void LogicInterpreter::StopRuntime()
{
    // run OnStop events
    m_engineData->runtime_events_processor.RunEventsOnStop();

    // close the listing and write files
    CloseWriteFile();

    CloseListingFile();
}
