#pragma once

#include <zWorkbench/zWorkbench.h>
#include <zDesignerF/DesignerDoc.h>


class ZWORKBENCH_API WorkbenchDoc : public DesignerDoc
{
    DECLARE_DYNCREATE(WorkbenchDoc)

protected:
    WorkbenchDoc();

public:
    ~WorkbenchDoc();

    // DesignerDoc overrides
    std::shared_ptr<TextSourceEditable> GetMessageTextSource() override;

protected:
    void SetTitle(LPCTSTR lpszTitle) override;

    BOOL OnNewDocument() override;

private:
    std::string m_workbenchDirectory;
    std::shared_ptr<TextSourceEditable> m_messageTextSource;
};
