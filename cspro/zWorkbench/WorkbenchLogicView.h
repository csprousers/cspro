#pragma once

#include <zWorkbench/zWorkbench.h>
#include <zEditO/LogicView.h>


class ZWORKBENCH_API WorkbenchLogicView : public LogicView
{
    DECLARE_DYNCREATE(WorkbenchLogicView)

protected:
    WorkbenchLogicView();

public:
    // Returns true if viewing CSPro logic (as opposed to JavaScript).
    bool IsViewingLogic() const noexcept { return m_viewingLogic; }

    // Modifies whether CSPro logic or JavaScript is shown.
    void SetViewingLogic(bool viewing_logic);

    // Returns the non-null text source currently being viewed.
    std::shared_ptr<TextSourceEditable> GetViewingTextSource();

protected:
    DECLARE_MESSAGE_MAP()

    void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint) override;

    LRESULT OnRefreshCode(WPARAM wParam, LPARAM lParam);

private:
    WorkbenchDoc& GetWorkbenchDoc();

private:
    bool m_viewingLogic;
};
