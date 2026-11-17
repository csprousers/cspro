#include "StdAfx.h"
#include "WorkbenchChildWnd.h"
#include <zEditO/LogicView.h>


IMPLEMENT_DYNCREATE(WorkbenchChildWnd, ApplicationChildWnd)


BEGIN_MESSAGE_MAP(WorkbenchChildWnd, ApplicationChildWnd)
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
