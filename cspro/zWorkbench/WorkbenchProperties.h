#pragma once

#include <zAppO/Application.h>


// --------------------------------------------------------------------------
// WBProperties: Workbench-specific properties
// --------------------------------------------------------------------------

struct WBProperties
{
    enum class ErrmsgMode { Log, Display, Both };
    enum class DisplayLastResult { Always, WhenNotUndefined, Never };

    bool add_open_dictionaries = true;
    bool evaluate_js_with_logic = false;
    ErrmsgMode errmsg_mode = ErrmsgMode::Log;
    DisplayLastResult display_last_result = DisplayLastResult::WhenNotUndefined;
    bool display_message_sources = false;

    bool operator==(const WBProperties& rhs) const noexcept;
    bool operator!=(const WBProperties& rhs) const noexcept { return !( *this == rhs ); }
};


// --------------------------------------------------------------------------
// WorkbenchProperties: Application, and workbench-specific, properties
// --------------------------------------------------------------------------

class WorkbenchProperties
{
public:
    // Reads the properties from the specified file.
    // On error, default properties are used.
    WorkbenchProperties(std::string properties_file_path) noexcept;

    // Saves the properties.
    // Errors writing the file are ignored.
    void SaveProperties() const noexcept;

    const WBProperties& GetWBProperties() const noexcept      { return m_wbProperties; }
    void SetWBProperties(WBProperties wb_properties) noexcept { m_wbProperties = std::move(wb_properties); }

    const Application& GetApplication() const noexcept    { return *m_application; }
    void SetApplication(Application application) noexcept { m_application.emplace(std::move(application)); }

private:
    void ParseProperties(const JsonNode& json_node);

private:
    std::string m_propertiesFilePath;
    WBProperties m_wbProperties;
    std::optional<Application> m_application;
};
