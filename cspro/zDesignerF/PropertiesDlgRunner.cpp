#include "StdAfx.h"
#include "PropertiesDlgRunner.h"
#include <zAppO/Properties/ApplicationProperties.h>


PropertiesDlgRunner::PropertiesDlgRunner(const Application& application) noexcept
    :   m_referenceApplication(application)
{
}


std::optional<Application> PropertiesDlgRunner::ShowDialog()
{
    if( WindowsDesktopMessage::Send(UWM::Designer::ShowPropertiesDialog, this) == 1 )
    {
        ASSERT(m_application.has_value());

        if( m_application->GetApplicationProperties() != m_referenceApplication.GetApplicationProperties() ||
            m_application->GetLogicSettings() != m_referenceApplication.GetLogicSettings() )
        {
            return std::move(m_application);
        }
    }

    return std::nullopt;
}
