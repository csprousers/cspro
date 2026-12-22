#pragma once

#include <zUtilF/zUtilF.h>


// CEdit subclasses


// --------------------------------------------------------------------------
// EditWithSelectAll
//
// - Selects all text on Ctrl + A.
// --------------------------------------------------------------------------

class CLASS_DECL_ZUTILF EditWithSelectAll : public CEdit
{
protected:
    BOOL PreTranslateMessage(MSG* pMsg) override;
};


// --------------------------------------------------------------------------
// EditWithReturnProcessing
//
// - (all the functionality of EditWithSelectAll)
//
// - Posts a UWM::UtilF::EditControlReturnPressed message to the parent
//   when the return key is pressed. WPARAM is the pointer to
//   EditWithReturnProcessing.
// --------------------------------------------------------------------------

class CLASS_DECL_ZUTILF EditWithReturnProcessing : public EditWithSelectAll
{
protected:
    BOOL PreTranslateMessage(MSG* pMsg) override;
};
