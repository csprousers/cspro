#pragma once

#include <zDesignerF/zDesignerF.h>
#include <zDesignerF/UnfloatableDialogBar.h>

class CMFCTabCtrl;
class CWindowFocusSwitcher;
class CompilerOutputView;
class LogicCtrl;
class MessageEditView;
class RuntimeResultsView;


// --------------------------------------------------------------------------
// LogicDialogBar
//
// This container hosts windows as tabs, including:
//
// - compiler output  |  CompilerOutputView
// - runtime results  |  RuntimeResultsView (optional)
// - messages         |  MessageEditView
// --------------------------------------------------------------------------

class CLASS_DECL_ZDESIGNERF LogicDialogBar : public UnfloatableDialogBar
{
    DECLARE_DYNAMIC(LogicDialogBar)

    class LDB_WindowFocusSwitcher;

public:
    LogicDialogBar();
    ~LogicDialogBar();

    bool CreateAndDock(CFrameWnd* frame_wnd, CDocument* doc, bool use_runtime_results);

    // Returns, or selects, the "Compiler Output" tab.
    CompilerOutputView& GetCompilerOutputView() noexcept;
    void SelectCompilerOutputTab();

    // Returns, or selects, the "Runtime Results" tab.
    RuntimeResultsView* GetRuntimeResultsView() noexcept;
    void SelectRuntimeResultsTab();

    // Selects the "Messages" tab and returns the control used to edit messages.
    LogicCtrl* SelectMessageEditTab();

    // Creates a CWindowFocusSwitcher subclass that manages switching focus
    // between the tabs managed by the LogicDialogBar.
    static std::unique_ptr<CWindowFocusSwitcher> CreateWindowFocusSwitcher();

protected:
    DECLARE_MESSAGE_MAP()

    int OnCreate(LPCREATESTRUCT lpCreateStruct);
    void OnSize(UINT nType, int cx, int cy);

private:
    std::unique_ptr<CMFCTabCtrl> m_tabCtrl;
    CDocument* m_doc;
    CompilerOutputView* m_compilerOutputView;
    std::optional<RuntimeResultsView*> m_runtimeResultsView;
    int m_runtimeResultsTabIndex;
    MessageEditView* m_messageEditView;
    int m_messageEditTabIndex;
};
