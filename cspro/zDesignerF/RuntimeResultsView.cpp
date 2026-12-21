#include "stdafx.h"
#include "RuntimeResultsView.h"


IMPLEMENT_DYNCREATE(RuntimeResultsView, CView)


BEGIN_MESSAGE_MAP(RuntimeResultsView, CView)
    ON_WM_CREATE()
    ON_WM_SIZE()
END_MESSAGE_MAP()


RuntimeResultsView::RuntimeResultsView() noexcept
    :   m_designerDoc(nullptr)
{
}


int RuntimeResultsView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if( __super::OnCreate(lpCreateStruct) == -1 )
        return -1;

    if( !m_loggingListBox.Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP, CRect(), this, static_cast<UINT>(-1)) )
        return -1;

    return 0;
}


void RuntimeResultsView::OnSize(const UINT nType, const int cx, const int cy)
{
    __super::OnSize(nType, cx, cy);

    if( m_loggingListBox.GetSafeHwnd() != nullptr )
        m_loggingListBox.MoveWindow(0, 0, cx, cy);
}


void RuntimeResultsView::OnDraw(CDC* /*pDC*/)
{
    // defined as CView subclasses must override OnDraw
}


BOOL RuntimeResultsView::OnCmdMsg(const UINT nID, const int nCode, void* const pExtra, AFX_CMDHANDLERINFO* const pHandlerInfo)
{
    if( __super::OnCmdMsg(nID, nCode, pExtra, pHandlerInfo) )
        return TRUE;

    // forward command messages to the logging list box
    if( m_loggingListBox.GetSafeHwnd() != nullptr &&
        m_loggingListBox.OnCmdMsg(nID, nCode, pExtra, pHandlerInfo) )
    {
        return TRUE;
    }

    return FALSE;
}


void RuntimeResultsView::OnUpdate(CView* const pSender, const LPARAM lHint, CObject* const pHint)
{
    __super::OnUpdate(pSender, lHint, pHint);

    if( lHint == Hint::DesignerDocLoaded )
        m_designerDoc = assert_cast<DesignerDoc*>(pHint);
}
