#pragma execution_character_set("utf-8")
#pragma warning(disable: 26495)
#pragma warning(disable: 26812)
#pragma warning(disable: 28251)

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <string>
#include <vector>
#include <cstdarg>
#include <cwchar>
#include <ctime>
#include <cstdlib>
#include <gdiplus.h>

#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "gdiplus.lib")

#define IDC_TIME_H 1001
#define IDC_TIME_M 1002
#define IDC_TIME_S 1003
#define IDC_MSG 1004
#define IDC_ADD 1005
#define IDC_DEL 1006
#define IDC_LIST 1008
#define IDC_NOW 1009
#define IDC_BTN_ALARM 1010
#define IDC_BTN_TIMER 1011
#define IDC_INT_M 1012
#define IDC_INT_S 1013
#define IDC_SOUND 1014
#define IDC_FLOAT 1015

#define IDC_FTIME 2001
#define IDC_FCLOSE 2002
#define IDC_FNOW 2003

#define IDC_POP_TXT 3001
#define IDC_POP_TIME 3002
#define IDC_POP_CANCEL 3003

#define IDC_L_H 4001
#define IDC_L_C1 4002
#define IDC_L_M 4003
#define IDC_L_C2 4004
#define IDC_L_S 4005
#define IDC_L_IV 4006
#define IDC_L_IVM 4007
#define IDC_L_IVS 4008
#define IDC_L_SND 4009
#define IDC_L_SNDS 4010
#define IDC_VERSION 5001

#define WM_USER_CANCEL_POPUP (WM_USER + 100)

#define ID_FLOAT_HOT_TIMER 2
#define FLOAT_BTN_PAD 18

#define FLOAT_W 260
#define FLOAT_H 150

enum Mode { MODE_ALARM, MODE_TIMER };
enum RemindType { ALARM, INTERVAL };

struct Reminder {
    unsigned long long id = 0;
    RemindType type = ALARM;
    int h = 0;
    int m = 0;
    int s = 0;
    int intervalMins = 0;
    int intervalSecs = 0;
    int soundDurationSec = 20;
    time_t nextTrigger = 0;
    std::wstring msg = L"";
    bool triggered = false;
};

struct PopupInfo {
    HWND hWnd = nullptr;
    HWND hTimerLbl = nullptr;
    int totalSeconds = 0;
    int remainSeconds = 0;
    bool isActive = false;
    std::wstring msg = L"";
};

HWND hMain = nullptr;
HWND hNow = nullptr;
HWND hBtnAlarm = nullptr;
HWND hBtnTimer = nullptr;
HWND hList = nullptr;

HWND hTimeH = nullptr;
HWND hTimeM = nullptr;
HWND hTimeS = nullptr;

HWND hIntM = nullptr;
HWND hIntS = nullptr;
HWND hSound = nullptr;
HWND hMsg = nullptr;

HWND hAdd = nullptr;
HWND hDel = nullptr;
HWND hFloat = nullptr;

HWND hL_H = nullptr;
HWND hL_C1 = nullptr;
HWND hL_M = nullptr;
HWND hL_C2 = nullptr;
HWND hL_S = nullptr;

HWND hL_IV = nullptr;
HWND hL_IVM = nullptr;
HWND hL_IVS = nullptr;
HWND hL_SND = nullptr;
HWND hL_SNDS = nullptr;

HWND hFloatWnd = nullptr;

bool g_isFloat = false;
bool g_floatBtnHot = false;
bool g_floatBtnOver = false;

Mode g_mode = MODE_TIMER;

std::vector<Reminder> g_reminders;
UINT_PTR g_timerMain = 0;

unsigned long long g_nextReminderId = 1;
unsigned long long g_pendingRestartId = 0;

const COLORREF COL_KEY = RGB(255, 0, 255);

PopupInfo g_popup;

HFONT g_hFontMainTime = nullptr;
HFONT g_hFontMainSmall = nullptr;

HFONT g_hFontPopTxt = nullptr;
HFONT g_hFontPopTimer = nullptr;
HFONT g_hFontPopBtn = nullptr;

ULONG_PTR g_gdiplusToken = 0;

std::wstring S(int id) {
    switch (id) {
    case 1:  return L"\u65f6";
    case 2:  return L"\u5206";
    case 3:  return L"\u79d2";
    case 4:  return L"\u95f4\u9694";
    case 5:  return L"\u54cd\u94c3";
    case 6:  return L"\u5185\u5bb9";
    case 7:  return L"\u6dfb\u52a0";
    case 8:  return L"\u5220\u9664";
    case 9:  return L"\u65e0\u5f85\u63d0\u9192";
    case 10: return L"\u5b9a\u65f6\u95f9\u949f";
    case 11: return L"\u5faa\u73af\u5012\u8ba1\u65f6";
    case 12: return L"\u60ac\u6d6e";
    case 13: return L"\u5173\u95ed\u60ac\u6d6e";
    case 14: return L"\u53d6\u6d88\u63d0\u9192";
    case 15: return L"\u63d0\u9192\u65f6\u95f4\u5230\uff01";
    case 16: return L"\u540e\u81ea\u52a8\u5173\u95ed";
    case 17: return L"\u65f6\u95f4\u683c\u5f0f\u4e0d\u6b63\u786e\uff01";
    case 18: return L"\u8bf7\u8f93\u5165\u5185\u5bb9\uff01";
    case 19: return L"\u8bf7\u9009\u4e2d\u4e00\u9879\uff01";
    case 20: return L"\u63d0\u793a";
    case 21: return L"\u9519\u8bef";
    case 22: return L"\u770b\u5916\u976220\u79d2\u4fdd\u62a4\u89c6\u529b";
    case 23: return L"V1.0.0";
    case 24: return L"\u65f6\u95f4 - \u5185\u5bb9 - \u72b6\u6001";
    case 25: return L"\u5df2\u89e6\u53d1";
    case 26: return L"\u5269\u4f59";
    case 27: return L"\u521b\u5efa\u6d6e\u7a97\u5931\u8d25\uff01";
    case 28: return L"\u6ce8\u518c\u4e3b\u7a97\u53e3\u5931\u8d25\uff01";
    case 29: return L"\u6ce8\u518c\u6d6e\u7a97\u5931\u8d25\uff01";
    case 30: return L"\u6ce8\u518c\u5f39\u7a97\u5931\u8d25\uff01";
    case 31: return L"\u521b\u5efa\u4e3b\u7a97\u53e3\u5931\u8d25\uff01";
    case 32: return L"GDI+ start failed";
    }
    return L"";
}

std::wstring F(const wchar_t* fmt, ...) {
    wchar_t buf[1024];

    va_list args;
    va_start(args, fmt);
    vswprintf_s(buf, 1024, fmt, args);
    va_end(args);

    return std::wstring(buf);
}

std::wstring NowString() {
    time_t now = time(nullptr);
    struct tm t;
    localtime_s(&t, &now);

    return F(L"%02d:%02d:%02d", t.tm_hour, t.tm_min, t.tm_sec);
}

int GetMinDiff() {
    time_t now = time(nullptr);
    int minD = 999999;

    for (auto& r : g_reminders) {
        if (!r.triggered) {
            int d = (int)(r.nextTrigger - now);
            if (d < 0) d = 0;
            if (d < minD) minD = d;
        }
    }

    return (minD == 999999) ? -1 : minD;
}

std::wstring DiffString(int d) {
    if (d == -1) return S(9);
    if (d < 0) d = 0;

    return F(L"%02d:%02d:%02d", d / 3600, (d % 3600) / 60, d % 60);
}

void SafeDeleteFont(HFONT& hFont) {
    if (hFont) {
        DeleteObject(hFont);
        hFont = nullptr;
    }
}

void CreateGlobalFonts() {
    if (!g_hFontMainTime) {
        g_hFontMainTime = CreateFontW(
            36, 0, 0, 0, FW_BOLD,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS,
            L"Consolas"
        );
    }

    if (!g_hFontMainSmall) {
        g_hFontMainSmall = CreateFontW(
            14, 0, 0, 0, FW_NORMAL,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS,
            L"Arial"
        );
    }

    if (!g_hFontPopTxt) {
        g_hFontPopTxt = CreateFontW(
            32, 0, 0, 0, FW_BOLD,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS,
            L"Microsoft YaHei"
        );
    }

    if (!g_hFontPopTimer) {
        g_hFontPopTimer = CreateFontW(
            24, 0, 0, 0, FW_BOLD,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS,
            L"Consolas"
        );
    }

    if (!g_hFontPopBtn) {
        g_hFontPopBtn = CreateFontW(
            18, 0, 0, 0, FW_BOLD,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS,
            L"Microsoft YaHei"
        );
    }
}

void DeleteGlobalFonts() {
    SafeDeleteFont(g_hFontMainTime);
    SafeDeleteFont(g_hFontMainSmall);

    SafeDeleteFont(g_hFontPopTxt);
    SafeDeleteFont(g_hFontPopTimer);
    SafeDeleteFont(g_hFontPopBtn);
}

void UpdateTime() {
    if (hNow) {
        SetWindowTextW(hNow, NowString().c_str());
    }
}

void RefreshList() {
    if (!hList) return;

    int oldSel = ListView_GetNextItem(hList, -1, LVNI_SELECTED);

    ListView_DeleteAllItems(hList);

    time_t now = time(nullptr);

    for (int i = 0; i < (int)g_reminders.size(); ++i) {
        Reminder& r = g_reminders[i];

        std::wstring type = (r.type == ALARM) ? S(10) : S(11);
        std::wstring txt = L"[" + type + L"] " + r.msg;

        if (r.triggered) {
            txt += L" [" + S(25) + L"]";
        }
        else {
            int d = (int)(r.nextTrigger - now);
            if (d < 0) d = 0;

            txt += L" [" + S(26) + L" " +
                F(L"%02d:%02d:%02d", d / 3600, (d % 3600) / 60, d % 60) +
                L"]";
        }

        LVITEMW lvi = { 0 };
        lvi.mask = LVIF_TEXT;
        lvi.iItem = i;
        lvi.iSubItem = 0;

        std::wstring itemText = txt;
        lvi.pszText = &itemText[0];

        SendMessageW(hList, LVM_INSERTITEMW, 0, (LPARAM)&lvi);

        if (i == oldSel) {
            ListView_SetItemState(
                hList,
                i,
                LVIS_SELECTED | LVIS_FOCUSED,
                LVIS_SELECTED | LVIS_FOCUSED
            );
        }
    }
}

void GetFloatCloseRect(RECT& rc) {
    rc.left = 90;
    rc.top = 112;
    rc.right = 170;
    rc.bottom = 140;
}

void GetFloatHotRect(RECT& rc) {
    GetFloatCloseRect(rc);

    rc.left -= FLOAT_BTN_PAD;
    rc.top -= FLOAT_BTN_PAD;
    rc.right += FLOAT_BTN_PAD;
    rc.bottom += FLOAT_BTN_PAD;
}

bool CursorInFloatRect(HWND hWnd, const RECT& rcClientRect) {
    if (!hWnd || !IsWindow(hWnd)) return false;

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);

    return PtInRect(&rcClientRect, pt) != 0;
}

void RenderFloatWindow() {
    if (!g_isFloat || !hFloatWnd || !IsWindow(hFloatWnd)) return;

    Gdiplus::Bitmap bmp(FLOAT_W, FLOAT_H, PixelFormat32bppARGB);

    Gdiplus::Graphics graphics(&bmp);
    if (graphics.GetLastStatus() != Gdiplus::Ok) return;

    graphics.Clear(Gdiplus::Color(0, 0, 0, 0));
    graphics.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
    graphics.SetCompositingQuality(Gdiplus::CompositingQualityHighQuality);
    graphics.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
    graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);

    Gdiplus::StringFormat sf;
    sf.SetAlignment(Gdiplus::StringAlignmentCenter);
    sf.SetLineAlignment(Gdiplus::StringAlignmentCenter);

    Gdiplus::SolidBrush cyanBrush(Gdiplus::Color(255, 0, 255, 255));

    std::wstring timeText = NowString();
    Gdiplus::Font timeFont(L"Consolas", 30, Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
    graphics.DrawString(
        timeText.c_str(),
        -1,
        &timeFont,
        Gdiplus::RectF(0, 4, FLOAT_W, 46),
        &sf,
        &cyanBrush
    );

    std::wstring timerText = DiffString(GetMinDiff());
    Gdiplus::Font timerFont(L"Consolas", 26, Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
    graphics.DrawString(
        timerText.c_str(),
        -1,
        &timerFont,
        Gdiplus::RectF(0, 50, FLOAT_W, 54),
        &sf,
        &cyanBrush
    );

    if (g_floatBtnHot) {
        RECT btnRect;
        GetFloatCloseRect(btnRect);

        Gdiplus::RectF gbtnRect(
            (Gdiplus::REAL)btnRect.left,
            (Gdiplus::REAL)btnRect.top,
            (Gdiplus::REAL)(btnRect.right - btnRect.left),
            (Gdiplus::REAL)(btnRect.bottom - btnRect.top)
        );

        BYTE bg = g_floatBtnOver ? 214 : 232;

        Gdiplus::SolidBrush btnBrush(
            Gdiplus::Color(255, bg, bg, bg)
        );

        Gdiplus::Pen btnPen(
            Gdiplus::Color(255, 150, 150, 150),
            1.0f
        );

        graphics.FillRectangle(&btnBrush, gbtnRect);
        graphics.DrawRectangle(&btnPen, gbtnRect);

        Gdiplus::Font btnFont(L"Microsoft YaHei", 11, Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::SolidBrush textBrush(Gdiplus::Color(255, 45, 45, 45));

        graphics.DrawString(
            S(13).c_str(),
            -1,
            &btnFont,
            gbtnRect,
            &sf,
            &textBrush
        );
    }

    HBITMAP hBitmap = nullptr;
    if (bmp.GetHBITMAP(Gdiplus::Color(0, 0, 0, 0), &hBitmap) != Gdiplus::Ok || !hBitmap) {
        return;
    }

    HDC hdcScreen = GetDC(nullptr);
    HDC hdcMem = CreateCompatibleDC(hdcScreen);

    HGDIOBJ oldBitmap = SelectObject(hdcMem, hBitmap);

    RECT rcWindow;
    GetWindowRect(hFloatWnd, &rcWindow);

    POINT ptDst = { rcWindow.left, rcWindow.top };
    SIZE sizeDst = { FLOAT_W, FLOAT_H };
    POINT ptSrc = { 0, 0 };

    BLENDFUNCTION blend = { 0 };
    blend.BlendOp = AC_SRC_OVER;
    blend.BlendFlags = 0;
    blend.SourceConstantAlpha = 255;
    blend.AlphaFormat = AC_SRC_ALPHA;

    UpdateLayeredWindow(
        hFloatWnd,
        hdcScreen,
        &ptDst,
        &sizeDst,
        hdcMem,
        &ptSrc,
        0,
        &blend,
        ULW_ALPHA
    );

    SelectObject(hdcMem, oldBitmap);
    DeleteObject(hBitmap);
    DeleteDC(hdcMem);
    ReleaseDC(nullptr, hdcScreen);
}

void UpdateFloatHotState() {
    if (!g_isFloat || !hFloatWnd || !IsWindow(hFloatWnd)) return;

    RECT hotRect;
    GetFloatHotRect(hotRect);

    bool nowHot = CursorInFloatRect(hFloatWnd, hotRect);
    bool nowOver = false;

    if (nowHot) {
        RECT btnRect;
        GetFloatCloseRect(btnRect);
        nowOver = CursorInFloatRect(hFloatWnd, btnRect);
    }

    if (nowHot != g_floatBtnHot || nowOver != g_floatBtnOver) {
        g_floatBtnHot = nowHot;
        g_floatBtnOver = nowOver;
        RenderFloatWindow();
    }
}

void UpdateFloat() {
    if (g_isFloat && hFloatWnd && IsWindow(hFloatWnd)) {
        RenderFloatWindow();
    }
}

void CloseFloat() {
    if (!g_isFloat) return;

    g_isFloat = false;
    g_floatBtnHot = false;
    g_floatBtnOver = false;

    if (hFloatWnd && IsWindow(hFloatWnd)) {
        KillTimer(hFloatWnd, ID_FLOAT_HOT_TIMER);
        DestroyWindow(hFloatWnd);
    }

    hFloatWnd = nullptr;

    if (hMain && IsWindow(hMain)) {
        ShowWindow(hMain, SW_SHOW);
        SetForegroundWindow(hMain);
    }
}

void ShowFloat() {
    if (g_isFloat) return;

    hFloatWnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        L"FloatWndClass",
        L"",
        WS_POPUP,
        100,
        100,
        FLOAT_W,
        FLOAT_H,
        nullptr,
        nullptr,
        GetModuleHandle(nullptr),
        nullptr
    );

    if (!hFloatWnd) {
        MessageBoxW(
            hMain,
            S(27).c_str(),
            S(21).c_str(),
            MB_OK | MB_ICONERROR
        );
        return;
    }

    g_isFloat = true;
    g_floatBtnHot = false;
    g_floatBtnOver = false;

    int sw = GetSystemMetrics(SM_CXSCREEN);

    SetWindowPos(
        hFloatWnd,
        HWND_TOPMOST,
        (sw - FLOAT_W) / 2,
        50,
        FLOAT_W,
        FLOAT_H,
        SWP_NOACTIVATE
    );

    SetTimer(hFloatWnd, ID_FLOAT_HOT_TIMER, 80, nullptr);

    ShowWindow(hMain, SW_HIDE);

    RenderFloatWindow();
    ShowWindow(hFloatWnd, SW_SHOWNOACTIVATE);
    UpdateFloatHotState();
}

void UpdateLayout() {
    bool a = (g_mode == MODE_ALARM);

    ShowWindow(hL_H, a ? SW_SHOW : SW_HIDE);
    ShowWindow(hTimeH, a ? SW_SHOW : SW_HIDE);

    ShowWindow(hL_C1, a ? SW_SHOW : SW_HIDE);
    ShowWindow(hL_M, a ? SW_SHOW : SW_HIDE);
    ShowWindow(hTimeM, a ? SW_SHOW : SW_HIDE);

    ShowWindow(hL_C2, a ? SW_SHOW : SW_HIDE);
    ShowWindow(hL_S, a ? SW_SHOW : SW_HIDE);
    ShowWindow(hTimeS, a ? SW_SHOW : SW_HIDE);

    ShowWindow(hL_IV, !a ? SW_SHOW : SW_HIDE);
    ShowWindow(hIntM, !a ? SW_SHOW : SW_HIDE);
    ShowWindow(hL_IVM, !a ? SW_SHOW : SW_HIDE);
    ShowWindow(hL_IVS, !a ? SW_SHOW : SW_HIDE);
    ShowWindow(hIntS, !a ? SW_SHOW : SW_HIDE);

    ShowWindow(hL_SND, !a ? SW_SHOW : SW_HIDE);
    ShowWindow(hSound, !a ? SW_SHOW : SW_HIDE);
    ShowWindow(hL_SNDS, !a ? SW_SHOW : SW_HIDE);
}

void OnAdd() {
    wchar_t buf[256];
    GetWindowTextW(hMsg, buf, 256);

    std::wstring msg = buf;

    if (msg.empty()) {
        MessageBoxW(
            hMain,
            S(18).c_str(),
            S(20).c_str(),
            MB_OK
        );
        return;
    }

    Reminder r;
    r.id = g_nextReminderId++;
    r.msg = msg;

    time_t now = time(nullptr);
    struct tm t;
    localtime_s(&t, &now);

    if (g_mode == MODE_ALARM) {
        r.type = ALARM;

        wchar_t hb[10], mb[10], sb[10];

        GetWindowTextW(hTimeH, hb, 10);
        r.h = _wtoi(hb);

        GetWindowTextW(hTimeM, mb, 10);
        r.m = _wtoi(mb);

        GetWindowTextW(hTimeS, sb, 10);
        r.s = _wtoi(sb);

        if (r.h < 0 || r.h > 23 ||
            r.m < 0 || r.m > 59 ||
            r.s < 0 || r.s > 59) {
            MessageBoxW(
                hMain,
                S(17).c_str(),
                S(21).c_str(),
                MB_OK
            );
            return;
        }

        struct tm target = t;
        target.tm_hour = r.h;
        target.tm_min = r.m;
        target.tm_sec = r.s;

        r.nextTrigger = mktime(&target);

        if (r.nextTrigger <= now) {
            r.nextTrigger += 86400;
        }
    }
    else {
        r.type = INTERVAL;

        wchar_t ib[10], is[10], sb[10];

        GetWindowTextW(hIntM, ib, 10);
        r.intervalMins = _wtoi(ib);

        GetWindowTextW(hIntS, is, 10);
        r.intervalSecs = _wtoi(is);

        GetWindowTextW(hSound, sb, 10);
        r.soundDurationSec = _wtoi(sb);

        int totalSecs = r.intervalMins * 60 + r.intervalSecs;

        if (totalSecs <= 0 || r.soundDurationSec <= 0) {
            MessageBoxW(
                hMain,
                S(17).c_str(),
                S(21).c_str(),
                MB_OK
            );
            return;
        }

        r.nextTrigger = now + totalSecs;
    }

    g_reminders.push_back(r);

    RefreshList();
    SetWindowTextW(hMsg, L"");
}

void OnDel() {
    int i = ListView_GetNextItem(hList, -1, LVNI_SELECTED);

    if (i >= 0 && i < (int)g_reminders.size()) {
        g_reminders.erase(g_reminders.begin() + i);
        RefreshList();
    }
    else {
        MessageBoxW(
            hMain,
            S(19).c_str(),
            S(20).c_str(),
            MB_OK
        );
    }
}

void RestartIntervalById(unsigned long long id) {
    if (id == 0) return;

    time_t now = time(nullptr);

    for (auto& r : g_reminders) {
        if (r.id == id && r.type == INTERVAL) {
            int totalSecs = r.intervalMins * 60 + r.intervalSecs;
            if (totalSecs <= 0) totalSecs = 1;

            r.nextTrigger = now + totalSecs;
            r.triggered = false;
            return;
        }
    }
}

void OnPopupDestroyed(HWND h) {
    if (g_popup.hWnd != h) return;

    unsigned long long restartId = g_pendingRestartId;

    g_popup.hWnd = nullptr;
    g_popup.hTimerLbl = nullptr;
    g_popup.isActive = false;
    g_pendingRestartId = 0;

    RestartIntervalById(restartId);
    RefreshList();
}

bool ShowPopup(const std::wstring& msg, int totalSecs, unsigned long long restartId) {
    if (g_popup.isActive && g_popup.hWnd && IsWindow(g_popup.hWnd)) {
        return false;
    }

    if (g_popup.hWnd && IsWindow(g_popup.hWnd)) {
        DestroyWindow(g_popup.hWnd);
    }

    g_popup.hWnd = nullptr;
    g_popup.hTimerLbl = nullptr;
    g_popup.isActive = false;
    g_popup.msg = msg;
    g_pendingRestartId = restartId;

    int sw = GetSystemMetrics(SM_CXSCREEN);
    int sh = GetSystemMetrics(SM_CYSCREEN);

    g_popup.hWnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        L"PopClass",
        S(15).c_str(),
        WS_POPUP | WS_VISIBLE | WS_CAPTION | WS_SYSMENU,
        (sw - 400) / 2,
        (sh - 240) / 2,
        400,
        240,
        nullptr,
        nullptr,
        GetModuleHandle(nullptr),
        nullptr
    );

    if (!g_popup.hWnd) {
        g_pendingRestartId = 0;
        return false;
    }

    HWND txt = CreateWindowW(
        L"STATIC",
        msg.c_str(),
        WS_CHILD | WS_VISIBLE | SS_CENTER | SS_CENTERIMAGE,
        10,
        20,
        380,
        80,
        g_popup.hWnd,
        (HMENU)IDC_POP_TXT,
        nullptr,
        nullptr
    );

    if (txt) {
        SendMessageW(txt, WM_SETFONT, (WPARAM)g_hFontPopTxt, TRUE);
    }

    g_popup.hTimerLbl = CreateWindowW(
        L"STATIC",
        L"",
        WS_CHILD | WS_VISIBLE | SS_CENTER | SS_CENTERIMAGE,
        10,
        110,
        380,
        40,
        g_popup.hWnd,
        (HMENU)IDC_POP_TIME,
        nullptr,
        nullptr
    );

    if (g_popup.hTimerLbl) {
        SendMessageW(
            g_popup.hTimerLbl,
            WM_SETFONT,
            (WPARAM)g_hFontPopTimer,
            TRUE
        );
    }

    HWND btn = CreateWindowW(
        L"BUTTON",
        S(14).c_str(),
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        140,
        170,
        120,
        40,
        g_popup.hWnd,
        (HMENU)IDC_POP_CANCEL,
        nullptr,
        nullptr
    );

    if (btn) {
        SendMessageW(btn, WM_SETFONT, (WPARAM)g_hFontPopBtn, TRUE);
    }

    MessageBeep(MB_ICONEXCLAMATION);

    g_popup.totalSeconds = totalSecs > 0 ? totalSecs : 20;
    g_popup.remainSeconds = g_popup.totalSeconds;
    g_popup.isActive = true;

    if (g_popup.hTimerLbl) {
        SetWindowTextW(
            g_popup.hTimerLbl,
            F(L"%d %s", g_popup.remainSeconds, S(16).c_str()).c_str()
        );
    }

    return true;
}

bool CheckRem() {
    if (g_popup.isActive && g_popup.hWnd && IsWindow(g_popup.hWnd)) {
        return false;
    }

    time_t now = time(nullptr);

    for (auto& r : g_reminders) {
        if (!r.triggered && now >= r.nextTrigger) {
            r.triggered = true;

            unsigned long long restartId = 0;
            if (r.type == INTERVAL) {
                restartId = r.id;
            }

            bool shown = ShowPopup(r.msg, r.soundDurationSec, restartId);

            if (!shown) {
                r.triggered = false;
                r.nextTrigger = now + 1;
            }

            return true;
        }
    }

    return false;
}

LRESULT CALLBACK PopupProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_COMMAND: {
        if (LOWORD(w) == IDC_POP_CANCEL) {
            PostMessageW(hMain, WM_USER_CANCEL_POPUP, 0, 0);
            return 0;
        }
        break;
    }

    case WM_CLOSE: {
        PostMessageW(hMain, WM_USER_CANCEL_POPUP, 0, 0);
        return 0;
    }

    case WM_DESTROY: {
        OnPopupDestroyed(h);
        return 0;
    }

    default:
        break;
    }

    return DefWindowProcW(h, m, w, l);
}

LRESULT CALLBACK FloatProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_PAINT: {
        PAINTSTRUCT ps;
        BeginPaint(h, &ps);
        EndPaint(h, &ps);
        return 0;
    }

    case WM_TIMER: {
        if (w == ID_FLOAT_HOT_TIMER) {
            UpdateFloatHotState();
        }
        return 0;
    }

    case WM_ERASEBKGND: {
        return 1;
    }

    case WM_NCHITTEST: {
        POINT pt;
        pt.x = GET_X_LPARAM(l);
        pt.y = GET_Y_LPARAM(l);
        ScreenToClient(h, &pt);

        RECT btnRect;
        GetFloatCloseRect(btnRect);

        if (PtInRect(&btnRect, pt)) {
            return HTCLIENT;
        }

        return HTCAPTION;
    }

    case WM_LBUTTONDOWN: {
        POINT pt;
        pt.x = GET_X_LPARAM(l);
        pt.y = GET_Y_LPARAM(l);

        RECT btnRect;
        GetFloatCloseRect(btnRect);

        if (PtInRect(&btnRect, pt)) {
            CloseFloat();
        }

        return 0;
    }

    default:
        break;
    }

    return DefWindowProcW(h, m, w, l);
}

LRESULT CALLBACK MainProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_CREATE: {
        CreateGlobalFonts();

        INITCOMMONCONTROLSEX icx = { sizeof(icx), ICC_LISTVIEW_CLASSES };
        InitCommonControlsEx(&icx);

        hNow = CreateWindowW(
            L"STATIC",
            L"00:00:00",
            WS_CHILD | WS_VISIBLE | SS_CENTER | SS_CENTERIMAGE,
            20,
            20,
            200,
            50,
            h,
            (HMENU)IDC_NOW,
            nullptr,
            nullptr
        );

        if (hNow) {
            SendMessageW(hNow, WM_SETFONT, (WPARAM)g_hFontMainTime, TRUE);
        }

        hBtnAlarm = CreateWindowW(
            L"BUTTON",
            S(10).c_str(),
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            240,
            20,
            120,
            50,
            h,
            (HMENU)IDC_BTN_ALARM,
            nullptr,
            nullptr
        );

        hBtnTimer = CreateWindowW(
            L"BUTTON",
            S(11).c_str(),
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            370,
            20,
            120,
            50,
            h,
            (HMENU)IDC_BTN_TIMER,
            nullptr,
            nullptr
        );

        HWND hVersion = CreateWindowW(
            L"STATIC",
            S(23).c_str(),
            WS_CHILD | WS_VISIBLE | SS_RIGHT,
            500,
            25,
            80,
            20,
            h,
            (HMENU)IDC_VERSION,
            nullptr,
            nullptr
        );

        if (hVersion) {
            SendMessageW(hVersion, WM_SETFONT, (WPARAM)g_hFontMainSmall, TRUE);
        }

        hList = CreateWindowExW(
            WS_EX_CLIENTEDGE,
            WC_LISTVIEWW,
            L"",
            WS_CHILD | WS_VISIBLE |
            LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
            20,
            80,
            540,
            180,
            h,
            (HMENU)IDC_LIST,
            nullptr,
            nullptr
        );

        if (!hList) {
            return -1;
        }

        ListView_SetExtendedListViewStyle(
            hList,
            LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES
        );

        std::wstring colTitle = S(24);

        LVCOLUMNW lvc = { 0 };
        lvc.mask = LVCF_WIDTH | LVCF_TEXT;
        lvc.cx = 520;
        lvc.pszText = &colTitle[0];

        SendMessageW(hList, LVM_INSERTCOLUMNW, 0, (LPARAM)&lvc);

        hL_H = CreateWindowW(
            L"STATIC", S(1).c_str(), WS_CHILD | WS_VISIBLE,
            20, 280, 20, 25, h, (HMENU)IDC_L_H, nullptr, nullptr
        );

        hTimeH = CreateWindowW(
            L"EDIT", L"12",
            WS_CHILD | WS_VISIBLE | WS_BORDER | ES_NUMBER,
            40, 280, 30, 25, h, (HMENU)IDC_TIME_H, nullptr, nullptr
        );

        hL_C1 = CreateWindowW(
            L"STATIC", L":", WS_CHILD | WS_VISIBLE | SS_CENTER,
            70, 280, 10, 25, h, (HMENU)IDC_L_C1, nullptr, nullptr
        );

        hL_M = CreateWindowW(
            L"STATIC", S(2).c_str(), WS_CHILD | WS_VISIBLE,
            80, 280, 20, 25, h, (HMENU)IDC_L_M, nullptr, nullptr
        );

        hTimeM = CreateWindowW(
            L"EDIT", L"00",
            WS_CHILD | WS_VISIBLE | WS_BORDER | ES_NUMBER,
            100, 280, 30, 25, h, (HMENU)IDC_TIME_M, nullptr, nullptr
        );

        hL_C2 = CreateWindowW(
            L"STATIC", L":", WS_CHILD | WS_VISIBLE | SS_CENTER,
            130, 280, 10, 25, h, (HMENU)IDC_L_C2, nullptr, nullptr
        );

        hL_S = CreateWindowW(
            L"STATIC", S(3).c_str(), WS_CHILD | WS_VISIBLE,
            140, 280, 20, 25, h, (HMENU)IDC_L_S, nullptr, nullptr
        );

        hTimeS = CreateWindowW(
            L"EDIT", L"00",
            WS_CHILD | WS_VISIBLE | WS_BORDER | ES_NUMBER,
            160, 280, 30, 25, h, (HMENU)IDC_TIME_S, nullptr, nullptr
        );

        hL_IV = CreateWindowW(
            L"STATIC", S(4).c_str(), WS_CHILD | WS_VISIBLE,
            20, 280, 40, 25, h, (HMENU)IDC_L_IV, nullptr, nullptr
        );

        hIntM = CreateWindowW(
            L"EDIT", L"20",
            WS_CHILD | WS_VISIBLE | WS_BORDER | ES_NUMBER,
            60, 280, 40, 25, h, (HMENU)IDC_INT_M, nullptr, nullptr
        );

        hL_IVM = CreateWindowW(
            L"STATIC", S(2).c_str(), WS_CHILD | WS_VISIBLE,
            100, 280, 20, 25, h, (HMENU)IDC_L_IVM, nullptr, nullptr
        );

        hL_IVS = CreateWindowW(
            L"STATIC", S(3).c_str(), WS_CHILD | WS_VISIBLE,
            120, 280, 20, 25, h, (HMENU)IDC_L_IVS, nullptr, nullptr
        );

        hIntS = CreateWindowW(
            L"EDIT", L"00",
            WS_CHILD | WS_VISIBLE | WS_BORDER | ES_NUMBER,
            140, 280, 40, 25, h, (HMENU)IDC_INT_S, nullptr, nullptr
        );

        hL_SND = CreateWindowW(
            L"STATIC", S(5).c_str(), WS_CHILD | WS_VISIBLE,
            200, 280, 40, 25, h, (HMENU)IDC_L_SND, nullptr, nullptr
        );

        hSound = CreateWindowW(
            L"EDIT", L"20",
            WS_CHILD | WS_VISIBLE | WS_BORDER | ES_NUMBER,
            240, 280, 40, 25, h, (HMENU)IDC_SOUND, nullptr, nullptr
        );

        hL_SNDS = CreateWindowW(
            L"STATIC", S(3).c_str(), WS_CHILD | WS_VISIBLE,
            280, 280, 20, 25, h, (HMENU)IDC_L_SNDS, nullptr, nullptr
        );

        CreateWindowW(
            L"STATIC", S(6).c_str(), WS_CHILD | WS_VISIBLE,
            20, 320, 40, 25, h, nullptr, nullptr, nullptr
        );

        hMsg = CreateWindowW(
            L"EDIT", S(22).c_str(),
            WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
            60, 320, 380, 25, h, (HMENU)IDC_MSG, nullptr, nullptr
        );

        hAdd = CreateWindowW(
            L"BUTTON", S(7).c_str(),
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            20, 360, 100, 30, h, (HMENU)IDC_ADD, nullptr, nullptr
        );

        hDel = CreateWindowW(
            L"BUTTON", S(8).c_str(),
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            130, 360, 100, 30, h, (HMENU)IDC_DEL, nullptr, nullptr
        );

        hFloat = CreateWindowW(
            L"BUTTON", S(12).c_str(),
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            460, 360, 100, 30, h, (HMENU)IDC_FLOAT, nullptr, nullptr
        );

        UpdateLayout();
        UpdateTime();
        RefreshList();

        g_timerMain = SetTimer(h, 1, 1000, nullptr);

        break;
    }

    case WM_COMMAND: {
        int id = LOWORD(w);

        if (id == IDC_ADD) {
            OnAdd();
        }
        else if (id == IDC_DEL) {
            OnDel();
        }
        else if (id == IDC_FLOAT) {
            ShowFloat();
        }
        else if (id == IDC_BTN_ALARM) {
            g_mode = MODE_ALARM;
            UpdateLayout();
            SetWindowTextW(hMsg, L"");
        }
        else if (id == IDC_BTN_TIMER) {
            g_mode = MODE_TIMER;
            UpdateLayout();
            SetWindowTextW(hMsg, S(22).c_str());
        }

        break;
    }

    case WM_USER_CANCEL_POPUP: {
        if (g_popup.hWnd && IsWindow(g_popup.hWnd)) {
            DestroyWindow(g_popup.hWnd);
        }
        break;
    }

    case WM_TIMER: {
        if (w == 1) {
            bool justTriggered = CheckRem();

            UpdateTime();

            if (!justTriggered) {
                RefreshList();
            }

            if (g_isFloat) {
                UpdateFloat();
            }

            if (!justTriggered &&
                g_popup.isActive &&
                g_popup.hWnd &&
                IsWindow(g_popup.hWnd)) {
                --g_popup.remainSeconds;

                if (g_popup.remainSeconds <= 0) {
                    DestroyWindow(g_popup.hWnd);
                }
                else if (g_popup.hTimerLbl) {
                    SetWindowTextW(
                        g_popup.hTimerLbl,
                        F(L"%d %s", g_popup.remainSeconds, S(16).c_str()).c_str()
                    );
                }
            }
        }

        break;
    }

    case WM_DESTROY: {
        if (g_timerMain) {
            KillTimer(h, g_timerMain);
        }

        if (g_popup.hWnd && IsWindow(g_popup.hWnd)) {
            DestroyWindow(g_popup.hWnd);
        }

        g_floatBtnHot = false;
        g_floatBtnOver = false;

        if (hFloatWnd && IsWindow(hFloatWnd)) {
            KillTimer(hFloatWnd, ID_FLOAT_HOT_TIMER);
            DestroyWindow(hFloatWnd);
        }

        hFloatWnd = nullptr;

        DeleteGlobalFonts();

        PostQuitMessage(0);
        return 0;
    }

    default:
        break;
    }

    return DefWindowProcW(h, m, w, l);
}

int WINAPI WinMain(
    _In_ HINSTANCE hi,
    _In_opt_ HINSTANCE hp,
    _In_ LPSTR cl,
    _In_ int cs
) {
    SetProcessDPIAware();

    Gdiplus::GdiplusStartupInput gdiplusStartupInput;

    if (Gdiplus::GdiplusStartup(
        &g_gdiplusToken,
        &gdiplusStartupInput,
        nullptr
    ) != Gdiplus::Ok) {
        MessageBoxW(
            nullptr,
            S(32).c_str(),
            S(21).c_str(),
            MB_OK | MB_ICONERROR
        );
        return 1;
    }

    WNDCLASSEXW wc = {
        sizeof(wc),
        CS_HREDRAW | CS_VREDRAW,
        MainProc,
        0,
        0,
        hi,
        LoadIcon(nullptr, IDI_APPLICATION),
        LoadCursor(nullptr, IDC_ARROW),
        (HBRUSH)(COLOR_WINDOW + 1),
        nullptr,
        L"MainClass",
        LoadIcon(nullptr, IDI_APPLICATION)
    };

    if (!RegisterClassExW(&wc)) {
        MessageBoxW(
            nullptr,
            S(28).c_str(),
            S(21).c_str(),
            MB_OK | MB_ICONERROR
        );
        Gdiplus::GdiplusShutdown(g_gdiplusToken);
        return 1;
    }

    WNDCLASSEXW wcf = {
        sizeof(wcf),
        CS_HREDRAW | CS_VREDRAW,
        FloatProc,
        0,
        0,
        hi,
        LoadIcon(nullptr, IDI_APPLICATION),
        LoadCursor(nullptr, IDC_ARROW),
        (HBRUSH)GetStockObject(BLACK_BRUSH),
        nullptr,
        L"FloatWndClass",
        LoadIcon(nullptr, IDI_APPLICATION)
    };

    if (!RegisterClassExW(&wcf)) {
        MessageBoxW(
            nullptr,
            S(29).c_str(),
            S(21).c_str(),
            MB_OK | MB_ICONERROR
        );
        Gdiplus::GdiplusShutdown(g_gdiplusToken);
        return 1;
    }

    WNDCLASSEXW wcp = {
        sizeof(wcp),
        CS_HREDRAW | CS_VREDRAW,
        PopupProc,
        0,
        0,
        hi,
        LoadIcon(nullptr, IDI_APPLICATION),
        LoadCursor(nullptr, IDC_ARROW),
        (HBRUSH)(COLOR_WINDOW + 1),
        nullptr,
        L"PopClass",
        LoadIcon(nullptr, IDI_APPLICATION)
    };

    if (!RegisterClassExW(&wcp)) {
        MessageBoxW(
            nullptr,
            S(30).c_str(),
            S(21).c_str(),
            MB_OK | MB_ICONERROR
        );
        Gdiplus::GdiplusShutdown(g_gdiplusToken);
        return 1;
    }

    hMain = CreateWindowExW(
        0,
        L"MainClass",
        L"\u684c\u9762\u63d0\u9192 & \u95f9\u949f",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        600,
        450,
        nullptr,
        nullptr,
        hi,
        nullptr
    );

    if (!hMain) {
        MessageBoxW(
            nullptr,
            S(31).c_str(),
            S(21).c_str(),
            MB_OK | MB_ICONERROR
        );
        Gdiplus::GdiplusShutdown(g_gdiplusToken);
        return 1;
    }

    ShowWindow(hMain, cs);
    UpdateWindow(hMain);

    MSG msg;

    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    Gdiplus::GdiplusShutdown(g_gdiplusToken);

    return (int)msg.wParam;
}
