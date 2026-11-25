#pragma once

#include <zDesignerF/zDesignerF.h>
#include <zUtilF/LoggingListBox.h>


// --------------------------------------------------------------------------
// RuntimeResultsView
//
// This view is for displaying the results of a runtime operation connected
// to a DesignerDoc. The results are shown using a LoggingListBox control.
// --------------------------------------------------------------------------

class CLASS_DECL_ZDESIGNERF RuntimeResultsView : public CView
{
    DECLARE_DYNCREATE(RuntimeResultsView)

protected:
    RuntimeResultsView() noexcept;

public:
    template<typename... Args>
    void AddText(Args&&... args);

    void Clear() { m_loggingListBox.Clear(false); }

protected:
    DECLARE_MESSAGE_MAP()

    int OnCreate(LPCREATESTRUCT lpCreateStruct);
    void OnSize(UINT nType, int cx, int cy);
    void OnDraw(CDC* pDC) override;

    BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo) override;

    void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint) override;

private:
    LoggingListBox m_loggingListBox;
    DesignerDoc* m_designerDoc; // non-null after OnUpdate's Hint::DesignerDocLoaded
};



// --------------------------------------------------------------------------
// inline implementations
// --------------------------------------------------------------------------

template<typename... Args>
void RuntimeResultsView::AddText(Args&&... args)
{
    m_loggingListBox.AddText(std::forward<Args>(args)...);
}
