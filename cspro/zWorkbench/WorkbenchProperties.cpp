#include "StdAfx.h"
#include "WorkbenchProperties.h"


CREATE_JSON_KEY(application)


WorkbenchProperties::WorkbenchProperties(std::string properties_file_path) noexcept
    :   m_propertiesFilePath(std::move(properties_file_path))
{
    ASSERT(!m_propertiesFilePath.empty());

    if( PortableFunctions::FileIsRegular(m_propertiesFilePath) )
    {
        try
        {
            const JsonNode json_node = Json::ParseFile(m_propertiesFilePath);
            ParseProperties(json_node);
            return;
        }

        catch(...)
        {
            ASSERT(false);
        }
    }

    // set the default properties when they cannot be read
    m_application.emplace();
    m_application->SetEngineAppType(EngineAppType::Script);
    m_application->SetLogicSettings(LogicSettings::GetUserDefaultSettings());
}


void WorkbenchProperties::ParseProperties(const JsonNode& json_node)
{
    m_application.emplace(json_node.Get<Application>(JK::application));
}


void WorkbenchProperties::SaveProperties() const noexcept
{
    try
    {
        const std::unique_ptr<JsonFileWriter> json_writer = Json::CreateFileWriter(m_propertiesFilePath);

        json_writer->BeginObject()
                    .Write(JK::application, *m_application)
                    .EndObject();
    }

    catch(...)
    {
        ASSERT(false);
    }
}
