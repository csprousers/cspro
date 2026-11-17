#pragma once

#include <zWorkbench/zWorkbench.h>
#include <zWorkbench/WorkbenchDoc.h>
#include <zDesignerF/ApplicationChildWnd.h>
#include <zDesignerF/LogicDialogBar.h>
#include <zDesignerF/LogicReferenceWnd.h>


class ZWORKBENCH_API WorkbenchChildWnd : public ApplicationChildWnd
{
    DECLARE_DYNCREATE(WorkbenchChildWnd)

protected:
    WorkbenchChildWnd();

public:
    BOOL Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle = WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW,
                const RECT& rect = rectDefault, CMDIFrameWnd* pParentWnd = nullptr, CCreateContext* pContext = nullptr) override;

protected:
    DECLARE_MESSAGE_MAP()

    // ApplicationChildWnd overrides
    LogicView* GetSourceLogicView() override;
    LogicCtrl* GetSourceLogicCtrl() override;

    LogicDialogBar& GetLogicDialogBar() override       { return m_logicDlgBar; }
    LogicReferenceWnd& GetLogicReferenceWnd() override { return m_logicReferenceWnd; }

    // message handlers
    void OnMDIActivate(BOOL bActivate, CWnd* pActivateWnd, CWnd* pDeactivateWnd);

    void OnProperties();

    void OnViewCode(UINT nID);

    void OnCompile();
    void OnRun();
    void OnStop();

private:
    LogicDialogBar m_logicDlgBar;
    LogicReferenceWnd m_logicReferenceWnd;
    LogicView* m_logicView;
};
