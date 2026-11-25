#include "stdafx.h"
#include "IncludesRT.h"


EngineAppType LogicInterpreter::GetEngineAppType() const noexcept
{
    return ( m_engineData->application != nullptr ) ? m_engineData->application->GetEngineAppType() :
                                                      EngineAppType::Invalid;
}


void LogicInterpreter::StartRuntime()
{
    // open the listing file
    OpenListingFile();

    if( m_engineData->application != nullptr )
        m_usingLogicSettingsV0 = ( m_engineData->application->GetLogicSettings().GetVersion() == LogicSettings::Version::V0 );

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

    // close the listing file
    CloseListingFile();
}
