#pragma once

#include <CSPro/PropertiesDlgPage.h>
#include <zUToolO/TreePrps.h>
#include <zDesignerF/PropertiesDlgRunner.h>

class PropertiesDlgApplicationPropertiesFilePage;
class PropertiesDlgLogicSettingsPage;


class PropertiesDlg : public CTreePropertiesDlg
{
public:
    PropertiesDlg(const Application& application, PropertiesDlgRunner* properties_dlg_runner, CWnd* pParent = nullptr);

    ApplicationProperties ReleaseApplicationProperties() { return std::move(m_applicationProperties); }

    const std::string& GetApplicationPropertiesFilePath() const;

    const LogicSettings& GetLogicSettings() const;

protected:
    DECLARE_MESSAGE_MAP()

    void ResizeDlg(const CRect& new_page_rect) override;

    bool OnPageChange(CDialog* old_page, CDialog* new_page) override;

    void OnOK() override;

    void OnResetProperties();

private:
    void AddPage(const wchar_t* caption, CDialog* dialog, UINT dialog_template_id,
                 std::shared_ptr<PropertiesDlgPage> page, CDialog* parent_page = nullptr);

    template<typename T>
    std::shared_ptr<T> AddPage(const wchar_t* caption, std::shared_ptr<T> page, CDialog* parent_page = nullptr);

private:
    PropertiesDlgRunner* m_propertiesDlgRunner;
    ApplicationProperties m_applicationProperties;

    std::map<CDialog*, std::shared_ptr<PropertiesDlgPage>> m_propertiesDlgPagesMap;
    std::shared_ptr<PropertiesDlgApplicationPropertiesFilePage> m_propertiesDlgApplicationPropertiesFilePage;
    std::shared_ptr<PropertiesDlgLogicSettingsPage> m_propertiesDlgLogicSettingsPage;
};
