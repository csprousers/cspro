#pragma once

#include <CSPro/MDlgBar.h>
#include <zToolsO/RaiiHelpers.h>
#include <zUtilO/BCMenu.h>
#include <zUtilF/ApplicationShutdownRunner.h>
#include <zExTab/zExTab.h>
#include <zInterfaceF/LangDlgBar.h>
#include <zBridgeO/NPff.h>
#include <zTableF/TabDoc.h>

class ObjectTransporter;


class CMainFrame : public COXMDIFrameWndSizeDock
{
    DECLARE_DYNAMIC(CMainFrame)

public:
    CMainFrame();
    ~CMainFrame();

    HMENU CreateSharedMenu(UINT frame_id);
    HMENU CreateDefaultMenu();

protected:
    BOOL PreCreateWindow(CREATESTRUCT& cs) override;

public:
    CMDlgBar& GetDlgBar() { return m_SizeDlgBar; }

    LRESULT OnGetObjectTransporter(WPARAM wParam, LPARAM lParam);

    LRESULT ShowToolBar(WPARAM wParam, LPARAM lParam);
    LRESULT HideToolBar(WPARAM wParam, LPARAM lParam);

    LRESULT OnFormUpdateStatusBar(WPARAM wParam, LPARAM lParam);

    LRESULT OnLaunchActiveApp(WPARAM wParam, LPARAM lParam);
    LRESULT OnLaunchActiveAppAsBch(WPARAM wParam, LPARAM lParam);
    LRESULT OnGenerateBinary(WPARAM wParam, LPARAM lParam); // 20100819: wParam will mean type now, 0 = binary, 1 = XML
    LRESULT OnPublishAndDeploy(WPARAM wParam, LPARAM lParam);

    BOOL IsOKToClose();

    LRESULT OnRunBatch(WPARAM wParam, LPARAM lParam);

    LRESULT SelectTab(WPARAM wParam, LPARAM lParam);

    LRESULT OnShowCapiText(WPARAM wParam, LPARAM lParam);

    LRESULT ProcessLangs(WPARAM wParam, LPARAM lParam);

    // gets the application using this form file (or order); if there are multiple ones,
    // the user must select which one to use
    CAplDoc* GetApplicationUsingFormFile(const std::string& form_file_path, bool silent = false);

    // If the document is not null and derives from DesignerDoc, the document is returned.
    // Otherwise, ProcessFOForSrcCode is called and its result is returned.
    DesignerDoc* GetDesignerDoc(CDocument* doc);

    CAplDoc* ProcessFOForSrcCode(CDocument& document);

private:
    static std::unique_ptr<CImageList> Load24BitColorToolbarImages(CToolBar* pToolBar, UINT nIDResource);

    template<typename T>
    T* GetNodeIdForSourceCode(T* pNodeId = nullptr);

    template<typename T>
    int GetLexerLanguageForSourceCode(const Application& application, const T& app_tree_node) const;

public:
    void SetSourceCode(CAplDoc* pDoc);
    void SetSourceCode(LogicView& logic_view, const SharableString& source_code, int lexer_language, bool bAppSrcCode);
    bool PutSourceCode(CFormID* pFormID, bool bForceCompile);
    bool CompileAll(CFormDoc* form_doc);

    void SetOSourceCode(CAplDoc* pAplDoc);
    bool PutOSourceCode(AppTreeNode* app_tree_node, bool bForceCompile);

    LRESULT ShowSrcCode(WPARAM wParam, LPARAM lParam);
    LRESULT UpdateSrcCode(WPARAM wParam, LPARAM lParam);
    LRESULT UpdateTabSrcCode(WPARAM wParam, LPARAM lParam);
    LRESULT CheckSyntax4TableLogic(WPARAM wParam, LPARAM lParam);

    LRESULT ShowOSrcCode(WPARAM wParam, LPARAM lParam);
    LRESULT UpdateOSrcCode(WPARAM wParam, LPARAM lParam);
    LRESULT IsNameUnique(WPARAM wParam, LPARAM lParam);

    LRESULT OnSetStatusBarText(WPARAM wParam, LPARAM lParam);
    LRESULT OnIMSASetFocus(WPARAM wParam, LPARAM lParam);
    LRESULT OnOrderHasLogic(WPARAM wParam, LPARAM lParam);
    LRESULT OnFormHasLogic(WPARAM wParam, LPARAM lParam);
    LRESULT OnUpdateSymbolTblFlag(WPARAM wParam, LPARAM lParam);

    LRESULT OnGetApplicationBeingLoaded(WPARAM wParam, LPARAM lParam);
    LRESULT OnGetApplication(WPARAM wParam, LPARAM lParam);
    LRESULT OnGetFormFileOrDictionary(WPARAM wParam, LPARAM lParam);

    LRESULT OnCanCodeFileCompilationBeSkipped(WPARAM wParam, LPARAM lParam);
    LRESULT OnSetCodeFileSuccessfullyCompiled(WPARAM wParam, LPARAM lParam);

    LRESULT OnTokenizeLogic_V0(WPARAM wParam, LPARAM lParam);
    LRESULT OnCreateCapiLogicCompiler(WPARAM wParam, LPARAM lParam);

    LRESULT OnRunOnUIThread(WPARAM wParam, LPARAM lParam);
    LRESULT OnGetApplicationShutdownRunner(WPARAM wParam, LPARAM lParam);

    LRESULT OnGetDictionaryType(WPARAM wParam, LPARAM lParam);
    LRESULT OnDictNameChange(WPARAM wParam, LPARAM lParam);//On changing the names of dict/level/recordin the dictionary
    LRESULT OnDictValueLabelChange(WPARAM wParam, LPARAM lParam);

    bool CopyEnt2Bch(CAplDoc* pAplDoc);
    bool PreparePieceRun(CNPifFile* pPIFFile,PROCESS eProcess);

    LRESULT OnIMSATabConvert(WPARAM wParam, LPARAM lParam);

    bool PutTabSourceCode(const TableElementTreeNode& table_element_tree_node, bool bForceCompile);
    bool CheckSyntax4TableLogic(const TableElementTreeNode& table_element_tree_node, XTABSTMENT_TYPE eXTabStatementType);

    LRESULT IsTabNameUnique(WPARAM wParam, LPARAM lParam);
    LRESULT PutTallyProc(WPARAM wParam, LPARAM lParam);
    LRESULT ReplaceLvlProc4Area(WPARAM wParam, LPARAM lParam);
    LRESULT RenameProc(WPARAM wParam, LPARAM lParam);
    LRESULT DeleteTblLogic(WPARAM wParam, LPARAM lParam);
    LRESULT ShowTblSrcCode(WPARAM wParam, LPARAM lParam);
    LRESULT ReconcileLinkObj(WPARAM wParam, LPARAM lParam);
    void SetTblSourceCode(CAplDoc* pDoc);
    bool DoEmulateBCHApp(Application* pApp) ; // called on a tab app
    bool UndoEmulateBCHApp(Application* pApp) ; // called on a tab app
    bool GetLinkTables(CTabulateDoc* pTabDoc, CArray<CLinkTable*,CLinkTable*>& aLinkTables , bool bSilent =true);

private:
    std::tuple<CAplDoc*, CDEItemBase*> GetCapiItemDetails(CFormDoc* pFormDoc, CFormID* form_id = nullptr);

public:
    LRESULT OnIsQuestion(WPARAM wParam, LPARAM lParam);
    LRESULT OnReconcileQsfFieldName(WPARAM wParam, LPARAM lParam); // 20120710
    LRESULT OnReconcileQsfDictName(WPARAM wParam, LPARAM lParam);

public:
    LRESULT OnGetApplicationPff(WPARAM wParam, LPARAM lParam);

    bool ForceLogicUpdate4Tab(CTabulateDoc* pTabDoc);

    void DoPostRunTabCleanUp(CNPifFile* pPifFile);

    // Generated message map functions
protected:
    DECLARE_MESSAGE_MAP()

    void OnUpdateFrameTitle(BOOL bAddToTitle) override;

    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg void OnActivateApp(BOOL bActive, DWORD dwThreadID);
    afx_msg void OnClose();
    afx_msg void OnUpdateKeyOvertype(CCmdUI* pCmdUI);
    afx_msg void OnEndSession(BOOL bEnding);
    afx_msg LRESULT OnMenuChar(UINT nChar, UINT nFlags, CMenu* pMenu);
    afx_msg void OnAbout1();
    LRESULT OnRunTab(WPARAM wParam, LPARAM lParam);
    afx_msg void OnUpdateAreaComboBox(CCmdUI* pCmdUI);
    afx_msg void OnUpdateZoomComboBox(CCmdUI* pCmdUI);
    afx_msg void OnDropFiles(HDROP hDropInfo); // 20110128
    afx_msg void OnUpdateIfApplicationIsAvailable(CCmdUI* pCmdUI);
    afx_msg void OnOptionsProperties();
    LRESULT OnShowPropertiesDialog(WPARAM wParam, LPARAM lParam);
    LRESULT OnSetExternalApplicationProperties(WPARAM wParam, LPARAM lParam);
    LRESULT OnShowFileProperties(WPARAM wParam, LPARAM lParam);
    LRESULT OnIsReservedWord(WPARAM wParam, LPARAM lParam);
    LRESULT OnCapiMacros(WPARAM wParam, LPARAM lParam);

    LRESULT OnUpdateLanguageList(WPARAM wParam, LPARAM lParam);
    LRESULT OnSelectLanguage(WPARAM wParam, LPARAM lParam);
    LRESULT OnGetCurrentLanguageName(WPARAM wParam, LPARAM lParam);
    afx_msg void OnChangeDictionaryLanguage();

    LRESULT OnCreateCopiesOfOpenDictionaries(WPARAM wParam, LPARAM lParam);


    // document functions
    // --------------------------------------------------------------------------
public:
    RAII::SetValueAndRestoreOnDestruction<CDocument*> SetUpdateViewsDocument(CDocument* document);

private:
    // the filter extension should be provided with a dot, e.g.: .dcf or .json;.geojson
    CDocTemplate* GetDocTemplate(std::wstring_view filter_extension_sv);

    // the callback function to the foreach iterators should return true to keep processing
    template<typename DocumentType, typename CF>
    void ForeachDocument(const CF& callback_function);

    template<typename DocumentType, typename CF>
    void ForeachDocumentUsingDictionary(const CDataDict& dictionary, const CF& callback_function);

    template<typename CF>
    void ForeachApplicationDocumentUsingFormFile(const CDEFormFile& form_file, const CF& callback_function);

    template<typename CF>
    void ForeachLogicAndReportTextSource(const CF& callback_function);


    // logic functions
    // --------------------------------------------------------------------------
private:
    void OnViewLogic(int position_in_buffer);
    void GotoExternalLogicOrReportNode(const CDocument* pDoc, LogicCtrl* logic_control, NullTerminatedString filename,
                                       bool using_line_number, int line_number_or_position_in_buffer);

    // Returns the symbol name for the selected item, returning a blank string for the form file (PROC GLOBAL).
    static std::optional<CString> GetSymbolName(const CDEFormBase* form_base, const CFormID* pFormID);

protected:
    void OnViewTopLogic();
    bool OnLogicReference(LogicCtrl* const logic_ctrl, bool activated_by_f1, bool goto_declaration);
    LRESULT OnShowLogicReference(WPARAM wParam, LPARAM lParam);
    LRESULT OnShowLogicHelp(WPARAM wParam, LPARAM lParam);
    LRESULT OnGoToDeclaration(WPARAM wParam, LPARAM lParam);
    LRESULT OnSymbolsAdded(WPARAM wParam, LPARAM lParam);
    LRESULT OnLogicAutoComplete(WPARAM wParam, LPARAM lParam);
    LRESULT OnLogicInsertProcName(WPARAM wParam, LPARAM lParam);

    LRESULT OnCanAddResources(WPARAM wParam, LPARAM lParam);
    LRESULT OnCopyToResourceDirectory(WPARAM wParam, LPARAM lParam);

    LRESULT OnUpdateApplicationExternalities(WPARAM wParam, LPARAM lParam);
    LRESULT OnFindOpenTextSourceEditable(WPARAM wParam, LPARAM lParam);

    LRESULT OnGoToLogicError(WPARAM wParam, LPARAM lParam);

    LRESULT OnGetLexerLanguage(WPARAM wParam, LPARAM lParam);


    // text template functions
    // --------------------------------------------------------------------------
protected:
    void OnViewPreviewTextTemplate();
    void OnUpdateViewPreviewTextTemplate(CCmdUI* pCmdUI);

private:
    std::variant<std::monostate, const CapiText*, const TextSource*> GetHtmlOrDerivableTextTemplateCurrentlyEditing(std::string* report_name_for_report_preview);
    static SharableString CreateQuestionTextHtmlPreview(const Application& application, const CapiText& capi_text) noexcept;


    // Code menu handlers
    // --------------------------------------------------------------------------
protected:
    void OnUpdateIfLogicIsShowing(CCmdUI* pCmdUI);

    void OnStringEncoder();
    void OnPathAdjuster();

    void OnSymbolAnalysis();


    // other functions
    // --------------------------------------------------------------------------
    LRESULT OnGetDesignerIcon(WPARAM wParam, LPARAM lParam);
    LRESULT OnDisplayErrorMessage(WPARAM wParam, LPARAM lParam);
    LRESULT OnEngineUI(WPARAM wParam, LPARAM lParam);

    // property grid functions
    LRESULT OnRedrawPropertyGrid(WPARAM wParam, LPARAM lParam);


public:
    static FrameType GetFrameType(CWnd* pWnd = nullptr);


private:
    LPCTSTR m_pszClassName;
    CString m_csWindowText;

    std::vector<std::unique_ptr<BCMenu>> m_sharedMenus;
    BCMenu m_DefaultMenu;

    CStatusBar m_wndStatusBar;
    CReBar m_wndReBar;
    CDialogBar m_wndDlgBar;
    LangDlgBar m_wndLangDlgBar;

    std::unique_ptr<CToolBar> m_pWndToolBar;
    std::unique_ptr<CImageList> m_pWndToolBarImages;
    std::unique_ptr<CToolBar> m_pWndDictTBar;
    std::unique_ptr<CToolBar> m_pWndFormTBar;
    std::unique_ptr<CToolBar> m_pWndOrderTBar;
    std::unique_ptr<CImageList> m_pWndOrderTBarImages;
    std::unique_ptr<CToolBar> m_pWndTabTBar;
    std::unique_ptr<CToolBar> m_pWndWorkbenchTBar;

    BOOL m_bDictToolbar;
    BOOL m_bFormToolbar;
    BOOL m_bOrderToolbar;
    BOOL m_bTabToolbar;
    BOOL m_bWorkbenchToolbar;

    CMDlgBar m_SizeDlgBar;

    CComboBox m_tabAreaComboBox;
    CComboBox m_tabZoomComboBox;
    CButton m_printViewCloseButton;

    PROCESS m_eProcess;

    CDocument* m_updateViewsDocument;

    bool m_bRemovingPossibleDuplicateProcs;

    std::map<std::string, std::tuple<CodeType, int64_t>> m_codeFileSuccessfulCompilations;

    std::unique_ptr<ObjectTransporter> m_objectTransporter;
    ApplicationShutdownRunner m_applicationShutdownRunner;
};
