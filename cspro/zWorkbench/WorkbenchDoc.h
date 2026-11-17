#pragma once

#include <zWorkbench/zWorkbench.h>
#include <zDesignerF/DesignerDoc.h>

class WorkbenchChildWnd;


class ZWORKBENCH_API WorkbenchDoc : public DesignerDoc
{
    DECLARE_DYNCREATE(WorkbenchDoc)

protected:
    WorkbenchDoc();

public:
    ~WorkbenchDoc();

    // DesignerDoc overrides
    std::shared_ptr<TextSourceEditable> GetMessageTextSource() override;
    ApplicationChildWnd* GetApplicationChildWnd() override;

protected:
    void SetTitle(LPCTSTR lpszTitle) override;

    BOOL OnNewDocument() override;

private:
    WorkbenchChildWnd* GetWorkbenchChildWnd();

private:
    std::string m_workbenchDirectory;
    std::shared_ptr<TextSourceEditable> m_messageTextSource;

    WorkbenchChildWnd* m_workbenchChildWnd;
};
