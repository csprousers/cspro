#pragma once

#include <zAppO/LogicSettings.h>


class WorkbenchProperties
{
public:
    // Reads the properties from the specified file.
    // On error, default properties are used.
    WorkbenchProperties(std::string properties_file_path) noexcept;

    // Saves the properties.
    // Errors writing the file are ignored.
    void SaveProperties() const noexcept;

    // Returns true if viewing CSPro logic (as opposed to JavaScript).
    bool IsViewingLogic() const noexcept              { return m_viewingLogic; }
    void SetViewingLogic(bool viewing_logic) noexcept { m_viewingLogic = viewing_logic; }

    const LogicSettings& GetLogicSettings() const noexcept { return *m_logicSettings; }

private:
    void ParseProperties(const JsonNode& json_node);

private:
    std::string m_propertiesFilePath;
    bool m_viewingLogic;
    std::optional<LogicSettings> m_logicSettings;
};
