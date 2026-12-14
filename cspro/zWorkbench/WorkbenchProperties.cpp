#include "StdAfx.h"
#include "WorkbenchProperties.h"


CREATE_JSON_KEY(addOpenDictionaries)
CREATE_JSON_KEY(application)
CREATE_JSON_KEY(displayLastResult)
CREATE_JSON_KEY(displayMessageSources)
CREATE_JSON_KEY(errmsgMode)
CREATE_JSON_KEY(evaluateJavaScriptWithLogic)

CREATE_ENUM_JSON_SERIALIZER(WBProperties::ErrmsgMode,
    { WBProperties::ErrmsgMode::Log,     "log" },
    { WBProperties::ErrmsgMode::Display, "display" },
    { WBProperties::ErrmsgMode::Both,    "both" })

CREATE_ENUM_JSON_SERIALIZER(WBProperties::DisplayLastResult,
    { WBProperties::DisplayLastResult::Always,           "always" },
    { WBProperties::DisplayLastResult::WhenNotUndefined, "whenNotUndefined" },
    { WBProperties::DisplayLastResult::Never,            "never" })



// --------------------------------------------------------------------------
// WBProperties
// --------------------------------------------------------------------------

bool WBProperties::operator==(const WBProperties& rhs) const noexcept
{
    return ( memcmp(this, &rhs, sizeof(WBProperties)) == 0 );
}



// --------------------------------------------------------------------------
// WorkbenchProperties
// --------------------------------------------------------------------------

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
    m_wbProperties.add_open_dictionaries = json_node.Get<bool>(JK::addOpenDictionaries);
    m_wbProperties.evaluate_js_with_logic = json_node.Get<bool>(JK::evaluateJavaScriptWithLogic);
    m_wbProperties.errmsg_mode = json_node.Get<WBProperties::ErrmsgMode>(JK::errmsgMode);
    m_wbProperties.display_last_result = json_node.Get<WBProperties::DisplayLastResult>(JK::displayLastResult);
    m_wbProperties.display_message_sources = json_node.Get<bool>(JK::displayMessageSources);

    m_application.emplace(json_node.Get<Application>(JK::application));
}


void WorkbenchProperties::SaveProperties() const noexcept
{
    try
    {
        const std::unique_ptr<JsonFileWriter> json_writer = Json::CreateFileWriter(m_propertiesFilePath);

        json_writer->BeginObject()
                    .Write(JK::addOpenDictionaries, m_wbProperties.add_open_dictionaries)
                    .Write(JK::evaluateJavaScriptWithLogic, m_wbProperties.evaluate_js_with_logic)
                    .Write(JK::errmsgMode, m_wbProperties.errmsg_mode)
                    .Write(JK::displayLastResult, m_wbProperties.display_last_result)
                    .Write(JK::displayMessageSources, m_wbProperties.display_message_sources)
                    .Write(JK::application, *m_application)
                    .EndObject();
    }

    catch(...)
    {
        ASSERT(false);
    }
}
