#pragma once

#include <zWorkbench/WorkbenchData.h>
#include <zEngineO/ApplicationLoader.h>


class WorkbenchApplicationLoader : public ApplicationLoader
{
public:
    WorkbenchApplicationLoader(
        WorkbenchData& data,
        std::shared_ptr<const std::vector<std::shared_ptr<CDataDict>>> dictionaries,
        AppMessageFile app_message_file,
        std::shared_ptr<TextSource> logic_text_source,
        std::unique_ptr<CodeFile> js_code_file
    ) noexcept;

    // Returns, or adds, parser / compilation errors.
    const std::vector<Logic::ParserMessage>& GetParserMessages() const { return m_parserMessages; }
    void AddParserMessage(Logic::ParserMessage parser_message)         { m_parserMessages.emplace_back(std::move(parser_message)); }

    // Returns true if there were parsing / compilation errors that prevent running the application.
    bool HasErrors() const;

    // Returns any dictionaries to be added as external dictionaries.
    const std::vector<std::shared_ptr<CDataDict>>* GetDictionaries() noexcept { return m_dictionaries.get(); }

    // Returns the messages.
    const AppMessageFile& GetAppMessageFile() const noexcept { return m_appMessageFile; }

    // Returns the CSPro logic (when it should be part of the compilation).
    const TextSource* GetLogicTextSource() const noexcept { return m_logicTextSource.get(); }

    // Returns the JavaScript code (when it should be part of the compilation).
    const CodeFile* GetJavaScriptCodeFile() const noexcept { return m_jsCodeFile.get(); }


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
    std::vector<Logic::ParserMessage> m_parserMessages;
    std::shared_ptr<const std::vector<std::shared_ptr<CDataDict>>> m_dictionaries;
    AppMessageFile m_appMessageFile;
    std::shared_ptr<TextSource> m_logicTextSource;
    std::unique_ptr<CodeFile> m_jsCodeFile;
};
