#pragma once

#include <zWorkbench/WorkbenchData.h>
#include <zEngineO/ApplicationLoader.h>


class WorkbenchApplicationLoader : public ApplicationLoader
{
public:
    WorkbenchApplicationLoader(WorkbenchData& data) noexcept;

protected:
    Application* GetApplication() override;

    std::shared_ptr<CDataDict> GetDictionary(const std::string& dictionary_file_path) override;

    std::shared_ptr<CDEFormFile> GetFormFile(const std::string& form_file_path) override;

    std::shared_ptr<CTabSet> GetTableSpec(const std::string& table_spec_file_path) override;

    std::shared_ptr<MessageManager> GetSystemMessages() override;
    std::shared_ptr<MessageManager> GetUserMessages() override;

private:
    WorkbenchData& m_data;
};
