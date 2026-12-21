#pragma once

// AplDoc.h : header file
//

#include <zAppO/Application.h>
#include <zDesignerF/DesignerDoc.h>
#include <zDictF/LangGrid.h>

class CapiQuestionManager;
class CDEItemBase;
class CNPifFile;
class CRunAplEntry;
class TextSourceEditable;


/////////////////////////////////////////////////////////////////////////////
// CAplDoc document


class CAplDoc : public DesignerDoc
{
    friend class CCSProApp;

    DECLARE_DYNCREATE(CAplDoc)

protected:
    CAplDoc();           // protected constructor used by dynamic creation

public:
    ~CAplDoc();

    // Attributes
    const Application& GetAppObject() const           { return *m_application; }
    Application& GetAppObject()                       { return *m_application; }
    std::shared_ptr<Application> GetSharedAppObject() { return m_application; }

    void ReplaceAppObject(std::unique_ptr<Application> application);

    HTREEITEM BuildAllTrees();

    EngineAppType GetEngineAppType() const { return m_application->GetEngineAppType(); }

    std::vector<std::tuple<std::string, std::shared_ptr<CDataDict>>> GetAllDictionaries(); // path / dictionary
    std::vector<const CDataDict*> GetAllDictsInApp();

    std::vector<std::tuple<std::string, std::shared_ptr<CDEFormFile>>> GetAllFormFiles(); // path / form file

    std::vector<std::tuple<std::string, std::shared_ptr<CTabSet>>> GetAllTableSpecs(); // path / table spec

    void SetAppObjects(void);
    BOOL OpenAllDocuments();
    bool IsAppModified();
    BOOL Reconcile(CString& csErr, bool bSilent, bool bAutoFix);
    void SetEDictObjects();
    BOOL ProcessFormOpen();
    BOOL ProcessTabOpen();
    BOOL ProcessOrderOpen();
    BOOL ProcessEDictsOpen();

    void RefreshExternalLogicAndReportNodes();

    std::shared_ptr<TextSourceEditable> GetLogicMainCodeFileTextSource();

    // DesignerDoc overrides
    const Application& GetApplication() override { return *m_application; }
    const LogicSettings& GetLogicSettings() override;
    std::shared_ptr<TextSourceEditable> GetMessageTextSource() override;
    ApplicationChildWnd* GetApplicationChildWnd() override { return m_applicationChildWnd; }

    BOOL AreAplDictsOK(void);

private:
    void SaveAllDictionaries();
    void SaveOrders();
    void SaveForms();
    void SaveTabSpecs();
    void ReleaseTabSpecs();
    void ReleaseForms();
    void ReleaseOrders();
    void ReleaseEDicts();

    void SaveFormDicts();
    void SaveOrderDicts();
    void SaveTableDicts();

    bool IsNameUniqueInForms(const CString& name) const;
    bool IsNameUniqueInFormDictionaries(const CString& name) const;
    bool IsNameUniqueInExternalDictionaries(const CString& name) const;

    bool IsNameUniqueInOrders(const CString& name) const;
    bool IsNameUniqueInOrderDictionaries(const CString& name) const;

public:
    bool IsNameUnique(const CDocument* pDoc, const CString& name) const;
    BOOL CheckUniqueNames(BOOL bSilent = FALSE);
    BOOL Reconcile(BOOL bSilent = FALSE);
    std::vector<CString> GetOrder() const;
    void ReconcileDictTypes();
    bool FindDictName(const std::string& dictionary_file_path, const std::wstring& sFormName);
    void BuildQuestMgr();
    void SetCapiTextForAllConditions(CDEItemBase* item_base, SharableString question_text, const std::string& language_name = SO::Empty_string);
    bool IsQHAvailable(const CDEItemBase* item_base);
    void ProcessLangs(std::vector<CLangInfo>& arrInfo);
    void ChangeCapiName(const CDEItemBase* item_base, const std::string& old_name);
    void ChangeCapiDictName(const CDataDict& dictionary);

    BOOL OnOpenDocument(LPCTSTR lpszPathName) override;
    void OnCloseDocument() override;
    BOOL OnSaveDocument(LPCTSTR lpszPathName) override;

protected:
    DECLARE_MESSAGE_MAP()

    //Attributes
public:
    bool m_bIsClosing;
    std::shared_ptr<CapiQuestionManager> m_questionManager;
    HWND m_deployWnd;

private:
    std::shared_ptr<Application> m_application;
    ApplicationChildWnd* m_applicationChildWnd;
    bool m_bSrcLoaded;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.
