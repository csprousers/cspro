#pragma once

#include <zWorkbench/zWorkbench.h>
#include <zDesignerF/DesignerDoc.h>

class WorkbenchChildWnd;
class WorkbenchProperties;


class ZWORKBENCH_API WorkbenchDoc : public DesignerDoc
{
    DECLARE_DYNCREATE(WorkbenchDoc)

protected:
    WorkbenchDoc();

public:
    ~WorkbenchDoc();

    // Saves the logic, JavaScript, and message text sources.
    // Errors are suppressed (but reported using ErrorMessage::PostMessageForDisplay).
    void SaveTextSources();

    const WorkbenchProperties& GetProperties() const noexcept { return *m_properties; }
    WorkbenchProperties& GetProperties() noexcept             { return *m_properties; }

    std::shared_ptr<TextSourceEditable> GetLogicTextSource() noexcept      { return m_csTextSource; }
    std::shared_ptr<TextSourceEditable> GetJavaScriptTextSource() noexcept { return m_jsTextSource; }

    // DesignerDoc overrides
    const Application& GetApplication() override;
    const LogicSettings& GetLogicSettings() override;
    std::shared_ptr<TextSourceEditable> GetMessageTextSource() override { return m_messageTextSource; }
    ApplicationChildWnd* GetApplicationChildWnd() override;

protected:
    void SetTitle(LPCTSTR lpszTitle) override;

    BOOL OnNewDocument() override;
    void OnCloseDocument() override;

    BOOL DoFileSave() override;

    BOOL SaveModified() override;

private:
    WorkbenchChildWnd& GetWorkbenchChildWnd();

private:
    std::string m_workbenchDirectory;
    std::unique_ptr<WorkbenchProperties> m_properties;
    std::shared_ptr<TextSourceEditable> m_csTextSource;
    std::shared_ptr<TextSourceEditable> m_jsTextSource;
    std::shared_ptr<TextSourceEditable> m_messageTextSource;

    WorkbenchChildWnd* m_workbenchChildWnd;
};
