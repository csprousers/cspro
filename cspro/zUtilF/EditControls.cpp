#include "StdAfx.h"
#include "EditControls.h"


// --------------------------------------------------------------------------
// EditWithSelectAll
// --------------------------------------------------------------------------

BOOL EditWithSelectAll::PreTranslateMessage(MSG* const pMsg)
{
    if( pMsg->message == WM_KEYDOWN && pMsg->wParam == 'A' && GetKeyState(VK_CONTROL) < 0 )
    {
        SetSel(0, -1, FALSE);
        return TRUE;
    }

    return __super::PreTranslateMessage(pMsg);
}



// --------------------------------------------------------------------------
// EditWithReturnProcessing
// --------------------------------------------------------------------------

BOOL EditWithReturnProcessing::PreTranslateMessage(MSG* const pMsg)
{
    if( pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN )
    {
        GetParent()->PostMessage(UWM::UtilF::EditControlReturnPressed, reinterpret_cast<WPARAM>(this));
        return TRUE;
    }

    return __super::PreTranslateMessage(pMsg);
}
