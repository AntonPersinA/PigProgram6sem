
// MFCApplication1View.h: интерфейс класса CMFCApplication1View
//

#pragma once
#include "CDialogBin.h"

class CMFCApplication1View : public CView
{
protected:
    CMFCApplication1View() noexcept;
    DECLARE_DYNCREATE(CMFCApplication1View)

    // Атрибуты
public:
    CMFCApplication1Doc* GetDocument() const;

    // Операции
public:

    // Переопределение
public:
    virtual void OnDraw(CDC* pDC);
    void DrawPValueHistogram(CDC* pDC);
    void DrawBinomialHistogram(CDC* pDC);
    void DrawPowerNCurve(CDC* pDC);
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:

    // Реализация
public:
    virtual ~CMFCApplication1View();
#ifdef _DEBUG
    virtual void AssertValid() const;
    virtual void Dump(CDumpContext& dc) const;
#endif

protected:

    // Созданные функции схемы сообщений
protected:
    afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
    DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // версия отладки в MFCApplication1View.cpp
inline CMFCApplication1Doc* CMFCApplication1View::GetDocument() const
{
    return reinterpret_cast<CMFCApplication1Doc*>(m_pDocument);
}
#endif