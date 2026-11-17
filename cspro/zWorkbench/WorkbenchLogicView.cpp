#include "StdAfx.h"
#include "WorkbenchLogicView.h"
#include <zDesignerF/OnUpdateHints.h>


IMPLEMENT_DYNCREATE(WorkbenchLogicView, LogicView)


BEGIN_MESSAGE_MAP(WorkbenchLogicView, LogicView)
    ON_MESSAGE(UWM::Workbench::RefreshCode, OnRefreshCode)
END_MESSAGE_MAP()


WorkbenchDoc& WorkbenchLogicView::GetWorkbenchDoc()
{
    return *assert_cast<WorkbenchDoc*>(GetDocument());
}


void WorkbenchLogicView::OnUpdate(CView* const pSender, const LPARAM lHint, CObject* const pHint)
{
    __super::OnUpdate(pSender, lHint, pHint);

    switch( lHint )
    {
        case Hint::DesignerDocLoaded:
        {
            ASSERT(&GetWorkbenchDoc() == assert_cast<DesignerDoc*>(pHint));
            SendMessage(UWM::Workbench::RefreshCode);
            break;
        }
    }
}


LRESULT WorkbenchLogicView::OnRefreshCode(WPARAM /*wParam*/, LPARAM /*lParam*/)
{
    WorkbenchDoc& workbench_doc = GetWorkbenchDoc();
    const WorkbenchProperties& properties = workbench_doc.GetProperties();

    const std::shared_ptr<TextSourceEditable> text_source = properties.IsViewingLogic()
        ? workbench_doc.GetLogicTextSource()
        : workbench_doc.GetJavaScriptTextSource();
    ASSERT(text_source != nullptr);

    // remove any text source modifier currently in use
    RegisterTextSourceModifier(nullptr);

    // set the proper lexer
    m_logicCtrl->ToggleLexer(properties.IsViewingLogic() ?
        Lexers::GetLexer_Logic(workbench_doc.GetLogicSettings()) :
        SCLEX_JAVASCRIPT
    );

    // set the text
    m_logicCtrl->SetTextAndSetSavePoint(text_source->GetText());
    m_logicCtrl->EmptyUndoBuffer();

    // add a new text source mofidier
    RegisterTextSourceModifier(text_source);

    return 1;
}
