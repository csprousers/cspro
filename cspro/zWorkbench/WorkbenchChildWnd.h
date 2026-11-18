#pragma once

#include <zWorkbench/zWorkbench.h>
#include <zDesignerF/ApplicationChildWnd.h>
#include <zDesignerF/LogicDialogBar.h>
#include <zDesignerF/LogicReferenceWnd.h>

class WorkbenchDoc;
class WorkbenchEngine;
class WorkbenchExecutor;
class WorkbenchLogicView;


class ZWORKBENCH_API WorkbenchChildWnd : public ApplicationChildWnd
{
    DECLARE_DYNCREATE(WorkbenchChildWnd)

protected:
    WorkbenchChildWnd();

public:
    ~WorkbenchChildWnd();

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
    void OnUpdateViewCode(CCmdUI* pCmdUI);

    void OnUpdateScriptNotRunning(CCmdUI* pCmdUI);
    LRESULT OnIsScriptRunningToPreventClose(WPARAM wParam, LPARAM lParam);
    LRESULT OnScriptComplete(WPARAM wParam, LPARAM lParam);

    void OnCompile();
    void OnRun();

    void OnStop();
    void OnUpdateStop(CCmdUI* pCmdUI);

private:
    WorkbenchDoc& GetWorkbenchDoc();
    WorkbenchLogicView& GetWorkbenchLogicView();

    // Compiles the script, returning false if there are errors.
    bool Compile();

    std::shared_ptr<const std::vector<std::shared_ptr<const CDataDict>>> GetOpenDictionaries();

private:
    LogicDialogBar m_logicDlgBar;
    LogicReferenceWnd m_logicReferenceWnd;
    WorkbenchLogicView* m_workbenchLogicView;

    std::unique_ptr<WorkbenchEngine> m_workbenchEngine;

    std::unique_ptr<WorkbenchExecutor> m_workbenchExecutor;
    bool m_stopPending;
    bool m_closeAfterScriptCompletion;

    std::shared_ptr<std::vector<std::shared_ptr<const CDataDict>>> m_dictionaries;
};
