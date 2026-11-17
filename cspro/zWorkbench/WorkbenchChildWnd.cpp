#include "StdAfx.h"
#include "WorkbenchChildWnd.h"
#include <zEditO/LogicView.h>
#include <zDesignerF/resource_shared.h>
#include <zDesignerF/UWM.h>


IMPLEMENT_DYNCREATE(WorkbenchChildWnd, ApplicationChildWnd)


BEGIN_MESSAGE_MAP(WorkbenchChildWnd, ApplicationChildWnd)
    ON_WM_MDIACTIVATE()
    ON_COMMAND(ID_PROPERTIES, OnProperties)
    ON_COMMAND_RANGE(ID_VIEW_CSPRO_LOGIC, ID_VIEW_CSPRO_LOGIC, OnViewCode)
    ON_COMMAND_RANGE(ID_VIEW_JAVASCRIPT, ID_VIEW_JAVASCRIPT, OnViewCode)
    ON_COMMAND(ID_COMPILE, OnCompile)
    ON_COMMAND(ID_RUN, OnRun)
    ON_COMMAND(ID_STOP, OnStop)
END_MESSAGE_MAP()


WorkbenchChildWnd::WorkbenchChildWnd()
    :   m_logicView(nullptr)
{
}


BOOL WorkbenchChildWnd::Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName,
                               const DWORD dwStyle/* = WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW*/, const RECT& rect/* = rectDefault*/,
                               CMDIFrameWnd* const pParentWnd/* = nullptr*/, CCreateContext* const pContext/* = nullptr*/)
{
    if( !__super::Create(lpszClassName, lpszWindowName, dwStyle, rect, pParentWnd, pContext) )
        return FALSE;

    EnableDocking(CBRS_ALIGN_ANY);

    // create the compiler output, runtime results, and messages tabs
    constexpr bool use_runtime_results = true;

    if( !m_logicDlgBar.CreateAndDock(this, pContext->m_pCurrentDoc, use_runtime_results) )
        return FALSE;

    // create the reference window
    if( !m_logicReferenceWnd.CreateAndDock(this, pContext->m_pCurrentDoc) )
        return FALSE;

    return TRUE;
}


LogicView* WorkbenchChildWnd::GetSourceLogicView()
{
    if( m_logicView == nullptr )
        m_logicView = assert_nullable_cast<LogicView*>(GetActiveView());

    return m_logicView;
}


LogicCtrl* WorkbenchChildWnd::GetSourceLogicCtrl()
{
    LogicView* const logic_view = WorkbenchChildWnd::GetSourceLogicView();
    ASSERT(logic_view != nullptr);
    return logic_view->GetLogicCtrl();
}


void WorkbenchChildWnd::OnMDIActivate(const BOOL bActivate, CWnd* const pActivateWnd, CWnd* const pDeactivateWnd)
{
    __super::OnMDIActivate(bActivate, pActivateWnd, pDeactivateWnd);

    WindowsDesktopMessage::Send(bActivate ? UWM::Designer::ShowToolbar : UWM::Designer::HideToolbar, 0, this);
}


void WorkbenchChildWnd::OnProperties()
{
    AfxMessageBox(L"WB_TODO OnProperties");
}


void WorkbenchChildWnd::OnViewCode(const UINT nID)
{
    AfxMessageBox("WB_TODO OnViewCode " + IntToString(nID));
}


void WorkbenchChildWnd::OnCompile()
{
    AfxMessageBox(L"WB_TODO OnCompile");
}


void WorkbenchChildWnd::OnRun()
{
    AfxMessageBox(L"WB_TODO OnRun");
}


void WorkbenchChildWnd::OnStop()
{
    AfxMessageBox(L"WB_TODO OnStop");
}
