#pragma once

#include <zDesignerF/zDesignerF.h>
#include <zAppO/Application.h>

class PropertiesDlgPage;


// --------------------------------------------------------------------------
// PropertiesDlgRunner provides a way, from zDesignerF, to access the
// PropertiesDlg object defined in the CSPro project. Eventually
// PropertiesDlg can be moved to zDesignerF.
// --------------------------------------------------------------------------

class CLASS_DECL_ZDESIGNERF PropertiesDlgRunner
{
public:
    PropertiesDlgRunner(const Application& application) noexcept;
    virtual ~PropertiesDlgRunner() noexcept = default;

    const Application& GetReferenceApplication() const noexcept { return m_referenceApplication; }

    void SetApplication(Application application) noexcept { m_application.emplace(std::move(application)); }

    // Shows the dialog, releasing the application if modified.
    std::optional<Application> ShowDialog();

    virtual bool AddApplicationPropertiesFilePage() const noexcept { return true; }

    using AddCustomPagesCallback = std::function<void(const wchar_t* caption, CDialog* const dialog, UINT dialog_template_id, std::shared_ptr<PropertiesDlgPage> page)>;
    virtual void AddCustomPages(const AddCustomPagesCallback& add_page_callback) { add_page_callback; }

private:
    const Application& m_referenceApplication;
    std::optional<Application> m_application;
};
