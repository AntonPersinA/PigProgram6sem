// MFCApplication1View.cpp: реализация класса CMFCApplication1View
//

#include "pch.h"
#include "framework.h"
#include <iostream>

// SHARED_HANDLERS можно определить в обработчиках фильтров просмотра реализации проекта ATL, эскизов
// и поиска; позволяет совместно использовать код документа в данным проекте.
#ifndef SHARED_HANDLERS
#include "MFCApplication1.h"
#endif

#include "MFCApplication1Doc.h"
#include "MFCApplication1View.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CMFCApplication1View

IMPLEMENT_DYNCREATE(CMFCApplication1View, CView)

BEGIN_MESSAGE_MAP(CMFCApplication1View, CView)
    ON_WM_CONTEXTMENU()
    ON_WM_RBUTTONUP()
END_MESSAGE_MAP()

// Создание или уничтожение CMFCApplication1View

CMFCApplication1View::CMFCApplication1View() noexcept
{
    
}

CMFCApplication1View::~CMFCApplication1View()
{
}

BOOL CMFCApplication1View::PreCreateWindow(CREATESTRUCT& cs)
{
    return CView::PreCreateWindow(cs);
}



void CMFCApplication1View::DrawBinomialHistogram(CDC* pDC)
{
    CMFCApplication1Doc* pDoc = GetDocument();
    ASSERT_VALID(pDoc);
    if (!pDoc)
        return;

    Sample* pSample = pDoc->GetSample();
    const Chi2Histogram* pHist = pDoc->GetHistogram();

    // Создание шрифта
    CFont niceFont;
    LOGFONT lf = { 0 };
    lf.lfHeight = 16;
    lf.lfWeight = FW_NORMAL;
    lf.lfCharSet = DEFAULT_CHARSET;
    lf.lfQuality = CLEARTYPE_QUALITY;
    _tcscpy_s(lf.lfFaceName, _T("Segoe UI"));
    niceFont.CreateFontIndirect(&lf);
    CFont* pOldFont = pDC->SelectObject(&niceFont);

    // Проверка данных
    if (pSample == nullptr || pSample->GetSize() == 0 || pHist->GetNumBins() == 0) {
        pDC->TextOut(10, 10, _T("Сгенерируйте выборку через меню Model"));
        pDC->SelectObject(pOldFont);
        niceFont.DeleteObject();
        return;
    }

    // Данные гистограммы
    const int* empiricalFreq = pHist->GetEmpiricalFreq();
    const double* theoreticalFreq = pHist->GetTheoreticalFreq();
    int numBins = pHist->GetNumBins();
    int sampleSize = pSample->GetSize();

    // Находим диапазон для отображения
    int minIndex = numBins - 1;
    int maxIndex = 0;
    int maxEmpFreq = 0;
    double maxTheorFreq = 0;

    for (int i = 0; i < numBins; ++i) {
        if (empiricalFreq[i] > 0) {
            if (i < minIndex) minIndex = i;
            if (i > maxIndex) maxIndex = i;
        }
        if (empiricalFreq[i] > maxEmpFreq) maxEmpFreq = empiricalFreq[i];
        if (theoreticalFreq[i] > maxTheorFreq) maxTheorFreq = theoreticalFreq[i];
    }

    // Максимальная частота для масштабирования
    double maxFreq = (maxEmpFreq > maxTheorFreq) ? maxEmpFreq : maxTheorFreq;
    if (maxFreq < 1) maxFreq = 1;

    // Параметры рисования
    CRect clientRect;
    GetClientRect(&clientRect);

    int leftMargin = 70;
    int rightMargin = 50;
    int topMargin = 80;
    int bottomMargin = 80;

    int chartWidth = clientRect.Width() - leftMargin - rightMargin;
    int chartHeight = clientRect.Height() - topMargin - bottomMargin;

    if (chartWidth < 50 || chartHeight < 50) {
        pDC->TextOut(10, 10, _T("Окно слишком маленькое"));
        pDC->SelectObject(pOldFont);
        niceFont.DeleteObject();
        return;
    }

    // Рисуем оси
    CPen axisPen(PS_SOLID, 2, RGB(0, 0, 0));
    CPen* pOldPen = pDC->SelectObject(&axisPen);

    pDC->MoveTo(leftMargin, topMargin);
    pDC->LineTo(leftMargin, topMargin + chartHeight);
    pDC->MoveTo(leftMargin, topMargin + chartHeight);
    pDC->LineTo(leftMargin + chartWidth, topMargin + chartHeight);

    // Стрелки
    pDC->MoveTo(leftMargin - 5, topMargin + 5);
    pDC->LineTo(leftMargin, topMargin);
    pDC->LineTo(leftMargin + 5, topMargin + 5);
    pDC->MoveTo(leftMargin + chartWidth - 5, topMargin + chartHeight - 5);
    pDC->LineTo(leftMargin + chartWidth, topMargin + chartHeight);
    pDC->LineTo(leftMargin + chartWidth - 5, topMargin + chartHeight + 5);

    // Подписи осей
    CFont boldFont;
    LOGFONT lfBold = lf;
    lfBold.lfHeight = 14;
    lfBold.lfWeight = FW_BOLD;
    boldFont.CreateFontIndirect(&lfBold);
    CFont* pTempFont = pDC->SelectObject(&boldFont);
    pDC->TextOut(leftMargin + chartWidth / 2 - 40, topMargin + chartHeight + 15, _T("Значения (k)"));
    pDC->TextOut(leftMargin - 55, topMargin + chartHeight / 2 - 10, _T("Частота"));
    pDC->SelectObject(pTempFont);
    boldFont.DeleteObject();
    pDC->SelectObject(&niceFont);

    // Параметры столбцов
    int rangeSize = maxIndex - minIndex + 1;
    double binWidth = (double)chartWidth / rangeSize;

    double theorWidth = binWidth * 0.85;
    double empWidth = binWidth * 0.45;

    double empOffset = 0;      // эмпирический по центру
    double theorOffset = 0;    // теоретический тоже по центру

    double heightScale = (maxFreq == 0) ? 0 : (double)chartHeight / maxFreq;

    // Синие широкие теор столбцы
    CPen theorPen(PS_SOLID, 1, RGB(80, 80, 200));
    CBrush theorBrush(RGB(160, 180, 240));  // светло-синий
    pDC->SelectObject(&theorPen);
    CBrush* pOldBrush = pDC->SelectObject(&theorBrush);

    for (int i = minIndex; i <= maxIndex; ++i) {
        double theorFreq = theoreticalFreq[i];
        if (theorFreq < 0.01) continue;

        int barHeight = (int)(theorFreq * heightScale);
        if (barHeight < 1 && theorFreq > 0) barHeight = 1;

        int pos = i - minIndex;
        int centerX = leftMargin + (int)((pos + 0.5) * binWidth);

        int x = (int)(centerX + theorOffset - theorWidth / 2);
        int y = topMargin + chartHeight - barHeight;
        int width = (int)theorWidth;
        if (width < 1) width = 1;

        pDC->Rectangle(x, y, x + width, topMargin + chartHeight);
    }

    // Эмпирические узкие красные столбцы
    CPen empPen(PS_SOLID, 1, RGB(200, 60, 60));
    CBrush empBrush(RGB(230, 100, 100));  // красноватый
    pDC->SelectObject(&empPen);
    pDC->SelectObject(&empBrush);

    for (int i = minIndex; i <= maxIndex; ++i) {
        int empFreq = empiricalFreq[i];
        if (empFreq == 0) continue;

        int barHeight = (int)(empFreq * heightScale);
        if (barHeight < 1 && empFreq > 0) barHeight = 1;

        int pos = i - minIndex;
        int centerX = leftMargin + (int)((pos + 0.5) * binWidth);

        // по центру, но уже
        int x = (int)(centerX + empOffset - empWidth / 2);
        int y = topMargin + chartHeight - barHeight;
        int width = (int)empWidth;
        if (width < 1) width = 1;

        pDC->Rectangle(x, y, x + width, topMargin + chartHeight);
    }

    // Подписи оси X
    pDC->SelectObject(&axisPen);
    for (int i = minIndex; i <= maxIndex; ++i) {
        int pos = i - minIndex;
        int centerX = leftMargin + (int)((pos + 0.5) * binWidth);
        CString label;
        label.Format(_T("%d"), i);
        int textWidth = pDC->GetTextExtent(label).cx;
        pDC->TextOut(centerX - textWidth / 2, topMargin + chartHeight + 5, label);
    }

    // Подписи оси Y
    for (int i = 0; i <= 5; ++i) {
        int freq = (int)(maxFreq * i / 5.0);
        int y = topMargin + chartHeight - (int)(freq * heightScale);
        CString label;
        label.Format(_T("%d"), freq);
        pDC->TextOut(leftMargin - 40, y - 6, label);

        CPen dashPen(PS_DOT, 1, RGB(180, 180, 180));
        pDC->SelectObject(&dashPen);
        pDC->MoveTo(leftMargin, y);
        pDC->LineTo(leftMargin + chartWidth, y);
        pDC->SelectObject(&axisPen);
    }

    // Заголовок
    CFont titleFont;
    LOGFONT lfTitle = lf;
    lfTitle.lfHeight = 18;
    lfTitle.lfWeight = FW_BOLD;
    titleFont.CreateFontIndirect(&lfTitle);
    pDC->SelectObject(&titleFont);

    Distribution* pDist = pDoc->GetDistribution();
    CString title;
    title.Format(_T("Гистограмма биномиального распределения (k=%d, p=%.2f, N=%d)"),
        pDist->GetNumTries(), pDist->GetP(), sampleSize);
    pDC->TextOut(leftMargin + chartWidth / 2 - 180, topMargin - 35, title);
    pDC->SelectObject(&niceFont);

    // Легенда
    CFont legendFont;
    LOGFONT lfLegend = lf;
    lfLegend.lfHeight = 12;
    legendFont.CreateFontIndirect(&lfLegend);
    pDC->SelectObject(&legendFont);

    int legendX = leftMargin + chartWidth - 150;
    int legendY = topMargin + 10;

    // Теоретическая легенда
    CBrush legendTheorBrush(RGB(160, 180, 240));
    pDC->SelectObject(&legendTheorBrush);
    pDC->Rectangle(legendX, legendY, legendX + 20, legendY + 15);
    pDC->SetTextColor(RGB(80, 80, 200));
    pDC->TextOut(legendX + 25, legendY, _T("Теоретическая"));

    // Эмпирическая легенда
    CBrush legendEmpBrush(RGB(230, 100, 100));
    pDC->SelectObject(&legendEmpBrush);
    pDC->Rectangle(legendX, legendY + 20, legendX + 20, legendY + 35);
    pDC->SetTextColor(RGB(200, 60, 60));
    pDC->TextOut(legendX + 25, legendY + 20, _T("Эмпирическая"));

    pDC->SetTextColor(RGB(0, 0, 0));

    // Информация о методе генерации
    CFont infoFont;
    LOGFONT lfInfo = lf;
    lfInfo.lfHeight = 12;
    infoFont.CreateFontIndirect(&lfInfo);
    pDC->SelectObject(&infoFont);

    CString methodInfo;
    if (pDoc->GetCurrentMethod() == GenerationMethod::InverseFunction) {
        methodInfo = _T("Метод генерации: Обратной функции");
    }
    else {
        methodInfo = _T("Метод генерации: Бернулли");
    }
    pDC->TextOut(leftMargin, topMargin + chartHeight + 45, methodInfo);

    // Восстанавливаем
    pDC->SelectObject(pOldFont);
    pDC->SelectObject(pOldPen);
    pDC->SelectObject(pOldBrush);

    niceFont.DeleteObject();
    titleFont.DeleteObject();
    infoFont.DeleteObject();
    legendFont.DeleteObject();
}


void CMFCApplication1View::DrawPValueHistogram(CDC* pDC)
{
    CMFCApplication1Doc* pDoc = GetDocument();
    if (!pDoc) return;

    const double* pLevels = pDoc->GetPLevels();
    int size = pDoc->GetPLevelsSize();

    if (!pLevels || size == 0) {
        pDC->TextOut(10, 10, _T("Сгенерируйте p-value через xi_sq -> Regenerate sample"));
        return;
    }

    // Параметры рисования
    CRect clientRect;
    GetClientRect(&clientRect);

    int leftMargin = 70;
    int rightMargin = 40;
    int topMargin = 60;
    int bottomMargin = 80;

    int chartWidth = clientRect.Width() - leftMargin - rightMargin;
    int chartHeight = clientRect.Height() - topMargin - bottomMargin;

    if (chartWidth < 50 || chartHeight < 50) {
        pDC->TextOut(10, 10, _T("Окно слишком маленькое"));
        delete[] pLevels;
        return;
    }

    // Рисуем оси
    CPen axisPen(PS_SOLID, 2, RGB(0, 0, 0));
    CPen* pOldPen = pDC->SelectObject(&axisPen);

    // Ось Y (вероятность от 0 до 1)
    pDC->MoveTo(leftMargin, topMargin);
    pDC->LineTo(leftMargin, topMargin + chartHeight);
    // Ось X (p-value от 0 до 1)
    pDC->MoveTo(leftMargin, topMargin + chartHeight);
    pDC->LineTo(leftMargin + chartWidth, topMargin + chartHeight);

    // Стрелки
    pDC->MoveTo(leftMargin - 5, topMargin + 5);
    pDC->LineTo(leftMargin, topMargin);
    pDC->LineTo(leftMargin + 5, topMargin + 5);

    pDC->MoveTo(leftMargin + chartWidth - 5, topMargin + chartHeight - 5);
    pDC->LineTo(leftMargin + chartWidth, topMargin + chartHeight);
    pDC->LineTo(leftMargin + chartWidth - 5, topMargin + chartHeight + 5);

    // Подписи осей
    CFont font;
    LOGFONT lf = { 0 };
    lf.lfHeight = 14;
    lf.lfWeight = FW_BOLD;
    _tcscpy_s(lf.lfFaceName, _T("Segoe UI"));
    font.CreateFontIndirect(&lf);
    CFont* pOldFont = pDC->SelectObject(&font);

    pDC->TextOut(leftMargin + chartWidth / 2 - 40, topMargin + chartHeight + 15, _T("p-value"));
    pDC->TextOut(leftMargin - 50, topMargin + chartHeight / 2 - 10, _T("F(p-value)"));

    // Рисуем теоретическую линию равномерного распределения (y = x)
    CPen bluePen(PS_SOLID, 2, RGB(0, 0, 255));
    pDC->SelectObject(&bluePen);

    int x0 = leftMargin;
    int y0 = topMargin + chartHeight;
    int x1 = leftMargin + chartWidth;
    int y1 = topMargin;

    pDC->MoveTo(x0, y0);
    pDC->LineTo(x1, y1);

    // Подпись к теоретической линии
    pDC->SelectObject(&font);
    pDC->SetTextColor(RGB(0, 0, 255));
    pDC->TextOut(leftMargin + chartWidth - 80, topMargin + 5, _T("y = x"));
    pDC->SetTextColor(RGB(0, 0, 0));

    // эмпирическая функция распределения (ступенчатая линия)
    CPen redPen(PS_SOLID, 2, RGB(255, 0, 0));
    pDC->SelectObject(&redPen);

    // Масштабирование
    double scaleX = (double)chartWidth;
    double scaleY = (double)chartHeight;

    // Ступенчатая ECDF
    double currentX = 0.0;
    double currentY = 0.0;

    int prevPixelX = leftMargin;
    int prevPixelY = topMargin + chartHeight;

    for (int i = 0; i < size; ++i) {
        double x = pLevels[i];
        double y = (double)(i + 1) / size;

        int pixelX = leftMargin + (int)(x * scaleX);
        int pixelY = topMargin + chartHeight - (int)(y * scaleY);

        // Горизонтальная линия от предыдущей точки до текущего x
        if (pixelX > prevPixelX) {
            pDC->MoveTo(prevPixelX, prevPixelY);
            pDC->LineTo(pixelX, prevPixelY);
        }

        // Вертикальная линия вверх до новой y
        if (pixelY != prevPixelY) {
            pDC->MoveTo(pixelX, prevPixelY);
            pDC->LineTo(pixelX, pixelY);
        }

        prevPixelX = pixelX;
        prevPixelY = pixelY;
    }

    // Завершаем линию до конца графика (x=1, y=1)
    if (prevPixelX < leftMargin + chartWidth) {
        pDC->MoveTo(prevPixelX, prevPixelY);
        pDC->LineTo(leftMargin + chartWidth, prevPixelY);
    }

    // Подписи оси Y (0, 0.25, 0.5, 0.75, 1)
    for (int i = 0; i <= 5; ++i) {
        double prob = i / 5.0;
        int y = topMargin + chartHeight - (int)(prob * chartHeight);
        CString label;
        label.Format(_T("%.1f"), prob);
        pDC->TextOut(leftMargin - 35, y - 6, label);

        CPen dashPen(PS_DOT, 1, RGB(180, 180, 180));
        pDC->SelectObject(&dashPen);
        pDC->MoveTo(leftMargin, y);
        pDC->LineTo(leftMargin + chartWidth, y);
        pDC->SelectObject(&redPen);
    }

    // Подписи оси X (0, 0.25, 0.5, 0.75, 1)
    for (int i = 0; i <= 5; ++i) {
        double pval = i / 5.0;
        int x = leftMargin + (int)(pval * chartWidth);
        CString label;
        label.Format(_T("%.1f"), pval);
        int textWidth = pDC->GetTextExtent(label).cx;
        pDC->TextOut(x - textWidth / 2, topMargin + chartHeight + 5, label);

        CPen dashPen(PS_DOT, 1, RGB(180, 180, 180));
        pDC->SelectObject(&dashPen);
        pDC->MoveTo(x, topMargin);
        pDC->LineTo(x, topMargin + chartHeight);
        pDC->SelectObject(&redPen);
    }

    // Заголовок
    CFont titleFont;
    LOGFONT lfTitle = lf;
    lfTitle.lfHeight = 18;
    titleFont.CreateFontIndirect(&lfTitle);
    pDC->SelectObject(&titleFont);
    pDC->SetTextColor(RGB(0, 0, 0));

    Distribution* pH0 = pDoc->GetNullDistribution();
    CString title;
    title.Format(_T("Эмпирическая функция распределения p-value (H₁: k=%d, p=%.2f, H₀: k=%d, p=%.2f, N=%d)"),
        pDoc->GetAltDistribution()->GetNumTries(), pDoc->GetAltDistribution()->GetP(),
        pH0->GetNumTries(), pH0->GetP(), size);
    pDC->TextOut(leftMargin + chartWidth / 2 - 270, topMargin - 35, title);

    // Легенда
    pDC->SelectObject(&font);

    // Красная линия ECDF
    CPen legendPen(PS_SOLID, 2, RGB(255, 0, 0));
    pDC->SelectObject(&legendPen);
    pDC->MoveTo(leftMargin + chartWidth - 160, topMargin + 10);
    pDC->LineTo(leftMargin + chartWidth - 130, topMargin + 10);
    pDC->SetTextColor(RGB(255, 0, 0));
    pDC->TextOut(leftMargin + chartWidth - 125, topMargin + 3, _T("ECDF (эмпирическая)"));

    // Синяя линия теоретического распределения
    CPen legendPenBlue(PS_SOLID, 2, RGB(0, 0, 255));
    pDC->SelectObject(&legendPenBlue);
    pDC->MoveTo(leftMargin + chartWidth - 160, topMargin + 30);
    pDC->LineTo(leftMargin + chartWidth - 130, topMargin + 30);
    pDC->SetTextColor(RGB(0, 0, 255));
    pDC->TextOut(leftMargin + chartWidth - 125, topMargin + 23, _T("F(x)=x (теоретическая)"));

    pDC->SetTextColor(RGB(0, 0, 0));

    // Восстанавливаем
    pDC->SelectObject(pOldFont);
    pDC->SelectObject(pOldPen);

    font.DeleteObject();
    titleFont.DeleteObject();
}

void CMFCApplication1View::DrawPowerNCurve(CDC* pDC)
{
    CMFCApplication1Doc* pDoc = GetDocument();
    if (!pDoc) return;

    const double* power = pDoc->GetPower();
    int points = pDoc->GetPowerNPoints();
    int nMin = pDoc->GetN_min();
    int nMax = pDoc->GetN_max();
    int nStep = pDoc->GetN_step();
    double alpha = pDoc->GetAlpha();

    if (!power || points == 0) {
        pDC->TextOut(10, 10, _T("Сгенерируйте данные мощности через Power меню"));
        return;
    }

    // Коррекция мощности, если мощность меньше уровня значимости/2
    double* correctedPower = new double[points];
    bool hasCorrection = false;

    for (int i = 0; i < points; ++i) {
        if (power[i] < alpha/2) {
            correctedPower[i] = alpha/2;
            hasCorrection = true;
        }
        else {
            correctedPower[i] = power[i];
        }
    }


    int leftMargin = 70;
    int rightMargin = 40;
    int topMargin = 60;
    int bottomMargin = 80;

    // Если была корректировка, выводим предупреждение
    if (hasCorrection) {
        CFont warningFont;
        LOGFONT lf = { 0 };
        lf.lfHeight = 12;
        lf.lfWeight = FW_BOLD;
        _tcscpy_s(lf.lfFaceName, _T("Segoe UI"));
        warningFont.CreateFontIndirect(&lf);
        CFont* pOldFont = pDC->SelectObject(&warningFont);

        pDC->SetTextColor(RGB(255, 0, 0));
        CString warning;
        warning.Format(_T("ВНИМАНИЕ: Мощность для некоторых точек оказалась меньше alpha/2=%.3f! ")
            _T("График скорректирован (мощность приравнена к alpha/2)."), alpha/2);
        pDC->TextOut(10, topMargin - 60, warning);
        pDC->SetTextColor(RGB(0, 0, 0));
        pDC->SelectObject(pOldFont);
        warningFont.DeleteObject();
    }

    // Параметры рисования
    CRect clientRect;
    GetClientRect(&clientRect);

    int chartWidth = clientRect.Width() - leftMargin - rightMargin;
    int chartHeight = clientRect.Height() - topMargin - bottomMargin;

    if (chartWidth < 50 || chartHeight < 50) {
        pDC->TextOut(10, 10, _T("Окно слишком маленькое"));
        delete[] correctedPower;
        return;
    }

    // Находим максимальную мощность (макс 1)
    double maxPower = 1.0;
    for (int i = 0; i < points; ++i) {
        if (correctedPower[i] > maxPower) maxPower = correctedPower[i];
    }

    // Рисуем оси
    CPen axisPen(PS_SOLID, 2, RGB(0, 0, 0));
    CPen* pOldPen = pDC->SelectObject(&axisPen);

    pDC->MoveTo(leftMargin, topMargin);
    pDC->LineTo(leftMargin, topMargin + chartHeight);
    pDC->MoveTo(leftMargin, topMargin + chartHeight);
    pDC->LineTo(leftMargin + chartWidth, topMargin + chartHeight);

    // Стрелки
    pDC->MoveTo(leftMargin - 5, topMargin + 5);
    pDC->LineTo(leftMargin, topMargin);
    pDC->LineTo(leftMargin + 5, topMargin + 5);
    pDC->MoveTo(leftMargin + chartWidth - 5, topMargin + chartHeight - 5);
    pDC->LineTo(leftMargin + chartWidth, topMargin + chartHeight);
    pDC->LineTo(leftMargin + chartWidth - 5, topMargin + chartHeight + 5);

    // Подписи осей
    CFont font;
    LOGFONT lf = { 0 };
    lf.lfHeight = 14;
    lf.lfWeight = FW_BOLD;
    _tcscpy_s(lf.lfFaceName, _T("Segoe UI"));
    font.CreateFontIndirect(&lf);
    CFont* pOldFont = pDC->SelectObject(&font);

    pDC->TextOut(leftMargin + chartWidth / 2 - 40, topMargin + chartHeight + 15, _T("Размер выборки (n)"));
    pDC->TextOut(leftMargin - 50, topMargin + chartHeight / 2 - 10, _T("Мощность (1-β)"));

    // Рисуем кривую мощности
    CPen redPen(PS_SOLID, 2, RGB(255, 0, 0));
    pDC->SelectObject(&redPen);

    double scaleX = (double)chartWidth / (nMax - nMin);
    double scaleY = (double)chartHeight; // мощность от 0 до 1

    // Вычисляем x для каждой точки
    int* nSizes = new int[points];
    for (int i = 0; i < points; ++i) {
        nSizes[i] = nMin + i * nStep;
    }

    BOOL first = TRUE;
    for (int i = 0; i < points; ++i) {
        int x = leftMargin + (int)((nSizes[i] - nMin) * scaleX);
        int y = topMargin + chartHeight - (int)(correctedPower[i] * scaleY);

        // Ограничиваем y в пределах графика
        if (y < topMargin) y = topMargin;
        if (y > topMargin + chartHeight) y = topMargin + chartHeight;

        if (first) {
            pDC->MoveTo(x, y);
            first = FALSE;
        }
        else {
            pDC->LineTo(x, y);
        }

        // Рисуем точки (отмечаем красным скорректированные значения)
        if (power[i] < alpha/2) {
            // Скорректированные точки рисуем другим цветом/стилем
            CPen orangePen(PS_SOLID, 2, RGB(255, 140, 0));
            CBrush orangeBrush(RGB(255, 140, 0));
            CPen* pTempPen = pDC->SelectObject(&orangePen);
            CBrush* pTempBrush = pDC->SelectObject(&orangeBrush);
            pDC->Ellipse(x - 4, y - 4, x + 4, y + 4);
            pDC->SelectObject(pTempPen);
            pDC->SelectObject(pTempBrush);
        }
        else {
            // Обычные точки
            CBrush dotBrush(RGB(255, 0, 0));
            CBrush* pOldBrush = pDC->SelectObject(&dotBrush);
            pDC->Ellipse(x - 3, y - 3, x + 3, y + 3);
            pDC->SelectObject(pOldBrush);
        }
    }

    // Линия уровня значимости (alpha)
    CPen bluePen(PS_SOLID, 1, RGB(0, 0, 255));
    pDC->SelectObject(&bluePen);
    int alphaY = topMargin + chartHeight - (int)(alpha * scaleY);
    if (alphaY >= topMargin && alphaY <= topMargin + chartHeight) {
        pDC->MoveTo(leftMargin, alphaY);
        pDC->LineTo(leftMargin + chartWidth, alphaY);
    }

    // Подписи оси X (выбираем несколько значений)
    for (int i = 0; i <= 5; ++i) {
        int n = nMin + (nMax - nMin) * i / 5;
        int x = leftMargin + (int)((n - nMin) * scaleX);
        CString label;
        label.Format(_T("%d"), n);
        int textWidth = pDC->GetTextExtent(label).cx;
        pDC->TextOut(x - textWidth / 2, topMargin + chartHeight + 5, label);
    }

    // Подписи оси Y (0, 0.25, 0.5, 0.75, 1)
    for (int i = 0; i <= 5; ++i) {
        double pwr = i / 5.0;
        int y = topMargin + chartHeight - (int)(pwr * scaleY);
        if (y >= topMargin && y <= topMargin + chartHeight) {
            CString label;
            label.Format(_T("%.1f"), pwr);
            pDC->TextOut(leftMargin - 35, y - 6, label);

            CPen dashPen(PS_DOT, 1, RGB(180, 180, 180));
            pDC->SelectObject(&dashPen);
            pDC->MoveTo(leftMargin, y);
            pDC->LineTo(leftMargin + chartWidth, y);
            pDC->SelectObject(&axisPen);
        }
    }

    // Заголовок
    CFont titleFont;
    lf.lfHeight = 18;
    titleFont.CreateFontIndirect(&lf);
    pDC->SelectObject(&titleFont);

    Distribution* pH1 = pDoc->GetAltDistribution();
    Distribution* pH0 = pDoc->GetNullDistribution();
    CString title;
    title.Format(_T("Кривая мощности (H₁: k=%d, p=%.2f, H₀: k=%d, p=%.2f, α=%.2f)"),
        pH1->GetNumTries(), pH1->GetP(),
        pH0->GetNumTries(), pH0->GetP(),
        alpha);
    pDC->TextOut(leftMargin + chartWidth / 2 - 200, topMargin - 35, title);

    // Легенда
    pDC->SelectObject(&font);
    pDC->SetTextColor(RGB(255, 0, 0));
    pDC->TextOut(leftMargin + chartWidth - 130, topMargin + 10, _T("●——— мощность"));
    pDC->SetTextColor(RGB(255, 140, 0));
    pDC->TextOut(leftMargin + chartWidth - 130, topMargin + 30, _T("◆——— скорректированная мощность"));
    pDC->SetTextColor(RGB(0, 0, 255));
    pDC->TextOut(leftMargin + chartWidth - 130, topMargin + 50, _T("——— α (уровень значимости)"));
    pDC->SetTextColor(RGB(0, 0, 0));

    // Информация о параметрах
    CFont infoFont;
    lf.lfHeight = 10;
    infoFont.CreateFontIndirect(&lf);
    pDC->SelectObject(&infoFont);
    CString info;
    info.Format(_T("n от %d до %d, шаг %d"), nMin, nMax, nStep);
    pDC->TextOut(leftMargin, topMargin + chartHeight + 35, info);

    if (hasCorrection) {
        CString correctionInfo;
        correctionInfo.Format(_T("Примечание: мощность не может быть меньше уровня значимости α=%.2f"), alpha);
        pDC->TextOut(leftMargin, topMargin + chartHeight + 50, correctionInfo);
    }

    pDC->SelectObject(pOldFont);
    pDC->SelectObject(pOldPen);

    font.DeleteObject();
    titleFont.DeleteObject();
    infoFont.DeleteObject();

    delete[] nSizes;
    delete[] correctedPower; // Не забываем освободить память
}


void CMFCApplication1View::OnDraw(CDC* pDC)
{
    CMFCApplication1Doc* pDoc = GetDocument();
    if (!pDoc) return;

    switch (pDoc->GetDisplayMode()) {
    case DisplayMode::PValueECDF:
        DrawPValueHistogram(pDC);
        break;
    case DisplayMode::PowerCurve:
        DrawPowerNCurve(pDC);
        break;
    default:
        DrawBinomialHistogram(pDC);
        break;
    }
}

void CMFCApplication1View::OnRButtonUp(UINT /* nFlags */, CPoint point)
{
    ClientToScreen(&point);
    OnContextMenu(this, point);
}

void CMFCApplication1View::OnContextMenu(CWnd* /* pWnd */, CPoint point)
{
#ifndef SHARED_HANDLERS
    theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
#endif
}

// Диагностика CMFCApplication1View
#ifdef _DEBUG
void CMFCApplication1View::AssertValid() const
{
    CView::AssertValid();
}

void CMFCApplication1View::Dump(CDumpContext& dc) const
{
    CView::Dump(dc);
}

CMFCApplication1Doc* CMFCApplication1View::GetDocument() const
{
    ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CMFCApplication1Doc)));
    return (CMFCApplication1Doc*)m_pDocument;
}
#endif //_DEBUG