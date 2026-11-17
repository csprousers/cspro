#pragma once

#include <zWorkbench/zWorkbench.h>
#include <zEditO/LogicView.h>


class ZWORKBENCH_API WorkbenchLogicView : public LogicView
{
    DECLARE_DYNCREATE(WorkbenchLogicView)

protected:
    WorkbenchLogicView() = default;

protected:
    DECLARE_MESSAGE_MAP()

    void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint) override;

    LRESULT OnRefreshCode(WPARAM wParam, LPARAM lParam);

private:
    WorkbenchDoc& GetWorkbenchDoc();
};
