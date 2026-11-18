#pragma once

#include <zAppO/Application.h>


class WorkbenchProperties
{
public:
    // Reads the properties from the specified file.
    // On error, default properties are used.
    WorkbenchProperties(std::string properties_file_path) noexcept;

    // Saves the properties.
    // Errors writing the file are ignored.
    void SaveProperties() const noexcept;

    const Application& GetApplication() const noexcept    { return *m_application; }
    Application& GetApplication() noexcept                { return *m_application; }
    void SetApplication(Application application) noexcept { m_application.emplace(std::move(application)); }

private:
    void ParseProperties(const JsonNode& json_node);

private:
    std::string m_propertiesFilePath;
    std::optional<Application> m_application;
};
