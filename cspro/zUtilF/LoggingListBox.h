#pragma once

#include <zUtilF/zUtilF.h>
#include <mutex>


// --------------------------------------------------------------------------
// LoggingListBox
//
// LoggingListBox is a CListBox subclass designed to show the results of
// logging activity. The Clear and AddText methods can be called from any
// thread.
// --------------------------------------------------------------------------

class CLASS_DECL_ZUTILF LoggingListBox : public CListBox
{
public:
    LoggingListBox();
    virtual ~LoggingListBox() = default;

    BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID) override;

    void Clear(bool clear_asynchronously);

    void AddText(SharableString text);

    template<typename... Args>
    void AddText(const char* formatter, Args const&... args);

protected:
    virtual void AddAdditionalContextMenuItems(CMenu& popup_menu);

protected:
    DECLARE_MESSAGE_MAP()

    void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct) override;
    void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) override;

    void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
    BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
    void OnTimer(UINT_PTR nIDEvent);

    void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
    void OnContextMenu(CWnd* pWnd, CPoint pos);

    LRESULT OnLoggingListBoxUpdate(WPARAM wParam, LPARAM lParam);

    void OnCopySelectedLinesToClipboard();
    void OnUpdateCopySelectedLinesToClipboard(CCmdUI* pCmdUI);

    void OnClearLines();
    void OnUpdateClearLines(CCmdUI* pCmdUI);

    void OnSelectAllLines();
    void OnUpdateSelectAllLines(CCmdUI* pCmdUI);

    void OnSaveLines();
    void OnUpdateSaveLines(CCmdUI* pCmdUI);

private:
    // the mutex must be locked by the calling method; the pointer returned is non-null
    const std::wstring* GetWideLine(size_t index, bool line_is_for_displaying);

    void ProcessAddText(int current_lines);

private:
    LOGFONT m_logfont;
    CFont m_font;
    std::tuple<size_t, LONG> m_maxLineLengthAndHorizontalExtent;

    int m_scrollLinesDelta;
    int m_pendingMouseWheelActions;
    bool m_userScrolledManually;

    struct Line
    {
        SharableString utf8_line;
        std::unique_ptr<std::wstring> wide_line;
        std::unique_ptr<std::wstring> wide_line_for_display;
    };

    std::vector<Line> m_lines;
    std::mutex m_linesMutex;
    bool m_addTextMessagePending;
};



// --------------------------------------------------------------------------
// inline implementations
// --------------------------------------------------------------------------

template<typename... Args>
void LoggingListBox::AddText(const char* const formatter, Args const&... args)
{
    AddText(FormatText(formatter, args...));
}
