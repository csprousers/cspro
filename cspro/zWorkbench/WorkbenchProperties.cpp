#include "StdAfx.h"
#include "WorkbenchProperties.h"


CREATE_JSON_VALUE_TEXT_OVERRIDE(CSProLogic, CSPro-Logic)
CREATE_JSON_VALUE(JavaScript)


WorkbenchProperties::WorkbenchProperties(std::string properties_file_path) noexcept
    :   m_propertiesFilePath(std::move(properties_file_path)),
        m_viewingLogic(true)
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

    // set the default properties
    m_logicSettings = LogicSettings::GetUserDefaultSettings();
}


void WorkbenchProperties::ParseProperties(const JsonNode& json_node)
{
    m_viewingLogic = ( json_node.GetFromStringOptions(JK::view, { JV::CSProLogic, JV::JavaScript }) == 0 );
    m_logicSettings = LogicSettings::CreateFromJson(json_node.Get(JK::logicSettings));
}


void WorkbenchProperties::SaveProperties() const noexcept
{
    try
    {
        const std::unique_ptr<JsonFileWriter> json_writer = Json::CreateFileWriter(m_propertiesFilePath);

        json_writer->BeginObject()
                    .Write(JK::view, m_viewingLogic ? JV::CSProLogic : JV::JavaScript)
                    .Write(JK::logicSettings, *m_logicSettings)
                    .EndObject();
    }

    catch(...)
    {
        ASSERT(false);
    }
}
