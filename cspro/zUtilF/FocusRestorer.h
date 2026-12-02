#pragma once


// --------------------------------------------------------------------------
// FocusRestorer, a RAII class, keeps track of the window that currently
// has focus and restores the focus to that window when it goes out of scope.
// --------------------------------------------------------------------------

class FocusRestorer
{
public:
    FocusRestorer();
    FocusRestorer(const FocusRestorer&) = delete;
    FocusRestorer(FocusRestorer&& rhs) noexcept;
    ~FocusRestorer();

    // If called, focus is only restored if the specified
    // window is the one that had focus.
    void IfMatches(const CWnd* wnd);

private:
    CWnd* m_wndToFocus;
};



// --------------------------------------------------------------------------
// inline implementations
// --------------------------------------------------------------------------

inline FocusRestorer::FocusRestorer()
    :   m_wndToFocus(CWnd::GetFocus())
{
}


inline FocusRestorer::FocusRestorer(FocusRestorer&& rhs) noexcept
    : m_wndToFocus(rhs.m_wndToFocus)
{
    rhs.m_wndToFocus = nullptr;
}


inline FocusRestorer::~FocusRestorer()
{
    if( ::IsWindow(m_wndToFocus->GetSafeHwnd()) )
        m_wndToFocus->SetFocus();
}


inline void FocusRestorer::IfMatches(const CWnd* const wnd)
{
    if( m_wndToFocus != wnd )
        m_wndToFocus = nullptr;
}
