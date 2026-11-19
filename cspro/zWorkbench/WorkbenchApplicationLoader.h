#pragma once

#include <zWorkbench/WorkbenchData.h>
#include <zEngineO/ApplicationLoader.h>


class WorkbenchApplicationLoader : public ApplicationLoader
{
public:
    WorkbenchApplicationLoader(
        WorkbenchData& data,
        std::shared_ptr<const std::vector<std::shared_ptr<CDataDict>>> dictionaries,
        std::shared_ptr<const TextSourceEditable> messages_text_source
    ) noexcept;

    // The errors flag indicates if there are errors that preventing running the application.
    bool HasErrors() const noexcept { return m_hasErrors; }
    void SetHasErrors() noexcept    { m_hasErrors = true; }

    // Returns any dictionaries to be added as external dictionaries.
    const std::vector<std::shared_ptr<CDataDict>>* GetDictionaries() noexcept { return m_dictionaries.get(); }


    // --------------------------------------------------------------------------
    // ApplicationLoader overrides
    // --------------------------------------------------------------------------

    Application* GetApplication() override;

    std::shared_ptr<CDataDict> GetDictionary(const std::string& dictionary_file_path) override;

    std::shared_ptr<CDEFormFile> GetFormFile(const std::string& form_file_path) override;

    std::shared_ptr<CTabSet> GetTableSpec(const std::string& table_spec_file_path) override;

    std::shared_ptr<MessageManager> GetSystemMessages() override;
    std::shared_ptr<MessageManager> GetUserMessages() override;

private:
    WorkbenchData& m_data;
    bool m_hasErrors;
    std::shared_ptr<const std::vector<std::shared_ptr<CDataDict>>> m_dictionaries;
    std::shared_ptr<const TextSourceEditable> m_messagesTextSource;
};
