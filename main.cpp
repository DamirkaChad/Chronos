#include <windows.h>
#include <commdlg.h>

namespace
{
    constexpr int WINDOW_WIDTH = 460;
    constexpr int WINDOW_HEIGHT = 160;
    constexpr COLORREF TRANSPARENT_COLOR = RGB(1, 2, 3);

    constexpr UINT IDM_SETTINGS = 1;
    constexpr UINT IDM_EXIT = 2;

    constexpr int IDC_LANG_COMBO = 100;
    constexpr int IDC_TIME_FONT = 101;
    constexpr int IDC_TIME_SIZE = 102;
    constexpr int IDC_TIME_COLOR_BTN = 103;
    constexpr int IDC_DATE_FONT = 104;
    constexpr int IDC_DATE_SIZE = 105;
    constexpr int IDC_DATE_COLOR_BTN = 106;
    constexpr int IDC_BTN_APPLY = 107;
    constexpr int IDC_BTN_CLOSE = 108;
    constexpr int IDC_BTN_RESET = 109;

    constexpr int LANG_COUNT = 6;

    struct LangStrings
    {
        const WCHAR* code;
        const WCHAR* locale;
        const WCHAR* displayName;
        const WCHAR* menuSettings;
        const WCHAR* menuExit;
        const WCHAR* winTitle;
        const WCHAR* lblLang;
        const WCHAR* lblTimeFont;
        const WCHAR* lblTimeSize;
        const WCHAR* lblTimeColor;
        const WCHAR* lblDateFont;
        const WCHAR* lblDateSize;
        const WCHAR* lblDateColor;
        const WCHAR* btnPickColor;
        const WCHAR* btnReset;
        const WCHAR* btnApply;
        const WCHAR* btnClose;
    };

    constexpr LangStrings LANGUAGES[LANG_COUNT] = {
        {
            L"en", L"en-US", L"English",
            L"Settings...", L"Exit", L"Chronos Settings",
            L"Language:", L"Time font:", L"Time size:", L"Time color:",
            L"Date font:", L"Date size:", L"Date color:",
            L"Choose...", L"Reset", L"Apply", L"Close"
        },
        {
            L"ru", L"ru-RU", L"Русский",
            L"Настройки...", L"Выход", L"Настройки Chronos",
            L"Язык:", L"Шрифт времени:", L"Размер времени:", L"Цвет времени:",
            L"Шрифт даты:", L"Размер даты:", L"Цвет даты:",
            L"Выбрать...", L"Сброс", L"Применить", L"Закрыть"
        },
        {
            L"es", L"es-ES", L"Español",
            L"Ajustes...", L"Salir", L"Ajustes de Chronos",
            L"Idioma:", L"Fuente hora:", L"Tamaño hora:", L"Color hora:",
            L"Fuente fecha:", L"Tamaño fecha:", L"Color fecha:",
            L"Elegir...", L"Restablecer", L"Aplicar", L"Cerrar"
        },
        {
            L"fr", L"fr-FR", L"Français",
            L"Paramètres...", L"Quitter", L"Paramètres Chronos",
            L"Langue :", L"Police heure :", L"Taille heure :", L"Couleur heure :",
            L"Police date :", L"Taille date :", L"Couleur date :",
            L"Choisir...", L"Réinitialiser", L"Appliquer", L"Fermer"
        },
        {
            L"de", L"de-DE", L"Deutsch",
            L"Einstellungen...", L"Beenden", L"Chronos Einstellungen",
            L"Sprache:", L"Zeitschriftart:", L"Zeitgröße:", L"Zeitfarbe:",
            L"Datumsschrift:", L"Datumsgröße:", L"Datumsfarbe:",
            L"Wählen...", L"Zurücksetzen", L"Anwenden", L"Schließen"
        },
        {
            L"zh", L"zh-CN", L"中文",
            L"设置...", L"退出", L"Chronos 设置",
            L"语言:", L"时间字体:", L"时间大小:", L"时间颜色:",
            L"日期字体:", L"日期大小:", L"日期颜色:",
            L"选择...", L"重置", L"应用", L"关闭"
        }
    };


    struct Config
    {
        int langIndex = 0;
        int posX = 100;
        int posY = 100;
        WCHAR timeFont[64] = L"Segoe UI";
        int timeSize = 82;
        COLORREF timeColor = RGB(245, 247, 255);
        WCHAR dateFont[64] = L"Tahoma";
        int dateSize = 22;
        COLORREF dateColor = RGB(220, 225, 235);
    };

    Config g_cfg{};
    WCHAR g_iniPath[MAX_PATH]{};
    COLORREF g_customColors[16]{};

    COLORREF g_tempTimeColor = RGB(245, 247, 255);
    COLORREF g_tempDateColor = RGB(220, 225, 235);
    HBRUSH g_timePreviewBrush = nullptr;
    HBRUSH g_datePreviewBrush = nullptr;

    HWND g_mainHwnd = nullptr;
    HWND g_settingsHwnd = nullptr;

    HFONT g_timeFont = nullptr;
    HFONT g_dateFont = nullptr;
    HFONT g_uiFont = nullptr;
    HBRUSH g_backgroundBrush = nullptr;
    WORD g_lastMinute = 99;

    const LangStrings& Tr()
    {
        int idx = g_cfg.langIndex;
        if (idx < 0 || idx >= LANG_COUNT) idx = 0;
        return LANGUAGES[idx];
    }

    int FindLangIndex(const WCHAR* code)
    {
        for (int i = 0; i < LANG_COUNT; ++i)
        {
            if (lstrcmpiW(LANGUAGES[i].code, code) == 0)
                return i;
        }
        return -1;
    }

    COLORREF ParseRgbString(const WCHAR* str, COLORREF fallback)
    {
        int vals[3]{};
        int idx = 0;
        int cur = 0;
        bool hasDigit = false;

        for (const WCHAR* p = str; ; ++p)
        {
            if (*p >= L'0' && *p <= L'9')
            {
                cur = cur * 10 + (*p - L'0');
                if (cur > 255) cur = 255;
                hasDigit = true;
            }
            else if (*p == L',' || *p == L'\0')
            {
                if (!hasDigit || idx >= 3)
                    return fallback;
                vals[idx++] = cur;
                cur = 0;
                hasDigit = false;
                if (*p == L'\0')
                    break;
            }
            else if (*p != L' ')
            {
                return fallback;
            }
        }
        return (idx == 3) ? RGB(vals[0], vals[1], vals[2]) : fallback;
    }

    void FormatRgbString(COLORREF color, WCHAR* buf)
    {
        wsprintfW(buf, L"%u, %u, %u", GetRValue(color), GetGValue(color), GetBValue(color));
    }

    void InitIniPath()
    {
        GetModuleFileNameW(nullptr, g_iniPath, MAX_PATH);
        WCHAR* lastSlash = nullptr;
        for (WCHAR* p = g_iniPath; *p; ++p)
        {
            if (*p == L'\\' || *p == L'/')
                lastSlash = p;
        }
        if (lastSlash)
            lstrcpyW(lastSlash + 1, L"config.ini");
        else
            lstrcpyW(g_iniPath, L"config.ini");
    }

    void LoadConfig()
    {
                WCHAR langBuf[16]{};
        GetPrivateProfileStringW(L"General", L"Language", L"en", langBuf, 16, g_iniPath);
        int found = FindLangIndex(langBuf);
        g_cfg.langIndex = (found >= 0) ? found : 0;


        g_cfg.posX = GetPrivateProfileIntW(L"Window", L"X", 100, g_iniPath);
        g_cfg.posY = GetPrivateProfileIntW(L"Window", L"Y", 100, g_iniPath);

        GetPrivateProfileStringW(L"Time", L"Font", L"Segoe UI", g_cfg.timeFont, 64, g_iniPath);
        g_cfg.timeSize = GetPrivateProfileIntW(L"Time", L"Size", 82, g_iniPath);
        if (g_cfg.timeSize < 10) g_cfg.timeSize = 10;
        if (g_cfg.timeSize > 150) g_cfg.timeSize = 150;

        WCHAR colorBuf[32]{};
        GetPrivateProfileStringW(L"Time", L"Color", L"245, 247, 255", colorBuf, 32, g_iniPath);
        g_cfg.timeColor = ParseRgbString(colorBuf, RGB(245, 247, 255));

        GetPrivateProfileStringW(L"Date", L"Font", L"Tahoma", g_cfg.dateFont, 64, g_iniPath);
        g_cfg.dateSize = GetPrivateProfileIntW(L"Date", L"Size", 22, g_iniPath);
        if (g_cfg.dateSize < 8) g_cfg.dateSize = 8;
        if (g_cfg.dateSize > 80) g_cfg.dateSize = 80;

        GetPrivateProfileStringW(L"Date", L"Color", L"220, 225, 235", colorBuf, 32, g_iniPath);
        g_cfg.dateColor = ParseRgbString(colorBuf, RGB(220, 225, 235));
    }

    void SavePosition(HWND hwnd)
    {
        RECT rc{};
        if (GetWindowRect(hwnd, &rc))
        {
            g_cfg.posX = rc.left;
            g_cfg.posY = rc.top;

            WCHAR buf[16]{};
            wsprintfW(buf, L"%d", g_cfg.posX);
            WritePrivateProfileStringW(L"Window", L"X", buf, g_iniPath);

            wsprintfW(buf, L"%d", g_cfg.posY);
            WritePrivateProfileStringW(L"Window", L"Y", buf, g_iniPath);
        }
    }

    void SaveAllConfig()
    {
        WCHAR buf[32]{};

        WritePrivateProfileStringW(L"General", L"Language", Tr().code, g_iniPath);

        WritePrivateProfileStringW(L"Time", L"Font", g_cfg.timeFont, g_iniPath);
        wsprintfW(buf, L"%d", g_cfg.timeSize);
        WritePrivateProfileStringW(L"Time", L"Size", buf, g_iniPath);
        FormatRgbString(g_cfg.timeColor, buf);
        WritePrivateProfileStringW(L"Time", L"Color", buf, g_iniPath);

        WritePrivateProfileStringW(L"Date", L"Font", g_cfg.dateFont, g_iniPath);
        wsprintfW(buf, L"%d", g_cfg.dateSize);
        WritePrivateProfileStringW(L"Date", L"Size", buf, g_iniPath);
        FormatRgbString(g_cfg.dateColor, buf);
        WritePrivateProfileStringW(L"Date", L"Color", buf, g_iniPath);
    }

    void DestroyFonts()
    {
        if (g_timeFont)
        {
            DeleteObject(g_timeFont);
            g_timeFont = nullptr;
        }
        if (g_dateFont)
        {
            DeleteObject(g_dateFont);
            g_dateFont = nullptr;
        }
    }

    void CreateFonts()
    {
        DestroyFonts();

        g_timeFont = CreateFontW(
            -g_cfg.timeSize, 0, 0, 0, FW_LIGHT,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_TT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY,
            DEFAULT_PITCH | FF_SWISS,
            g_cfg.timeFont
        );

        g_dateFont = CreateFontW(
            -g_cfg.dateSize, 0, 0, 0, FW_NORMAL,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_TT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY,
            DEFAULT_PITCH | FF_SWISS,
            g_cfg.dateFont
        );

        if (!g_backgroundBrush)
        {
            g_backgroundBrush = CreateSolidBrush(TRANSPARENT_COLOR);
        }
    }

    void DestroyResources()
    {
        DestroyFonts();
        if (g_backgroundBrush)
        {
            DeleteObject(g_backgroundBrush);
            g_backgroundBrush = nullptr;
        }
        if (g_uiFont)
        {
            DeleteObject(g_uiFont);
            g_uiFont = nullptr;
        }
        if (g_timePreviewBrush)
        {
            DeleteObject(g_timePreviewBrush);
            g_timePreviewBrush = nullptr;
        }
        if (g_datePreviewBrush)
        {
            DeleteObject(g_datePreviewBrush);
            g_datePreviewBrush = nullptr;
        }
    }

    void DrawClock(HWND hwnd, HDC dc)
    {
        RECT clientRect{};
        GetClientRect(hwnd, &clientRect);
        FillRect(dc, &clientRect, g_backgroundBrush);

        SYSTEMTIME now{};
        GetLocalTime(&now);
        g_lastMinute = now.wMinute;

        WCHAR timeText[16]{};
        WCHAR dateText[128]{};

        wsprintfW(timeText, L"%02u:%02u", now.wHour, now.wMinute);

        if (!GetDateFormatEx(
                Tr().locale,
                0,
                &now,
                L"dddd, d MMMM yyyy",
                dateText,
                static_cast<int>(sizeof(dateText) / sizeof(dateText[0])),
                nullptr))
        {
            lstrcpyW(dateText, L"---");
        }
        else if (dateText[0] != L'\0')
        {
            CharUpperBuffW(dateText, 1);
        }

        SetBkMode(dc, TRANSPARENT);
        HGDIOBJ oldFont = SelectObject(dc, g_timeFont);
        SetTextColor(dc, g_cfg.timeColor);

        RECT timeRect{0, 0, WINDOW_WIDTH, 105};
        DrawTextW(
            dc,
            timeText,
            -1,
            &timeRect,
            DT_CENTER | DT_VCENTER | DT_SINGLELINE
        );

        SelectObject(dc, g_dateFont);
        SetTextColor(dc, g_cfg.dateColor);

        RECT dateRect{0, 105, WINDOW_WIDTH, WINDOW_HEIGHT};
        DrawTextW(
            dc,
            dateText,
            -1,
            &dateRect,
            DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS
        );

        SelectObject(dc, oldFont);
    }

    struct FontEnumContext
    {
        HWND combo1;
        HWND combo2;
    };

    int CALLBACK EnumFontFamExProc(const LOGFONTW* lpelfe, const TEXTMETRICW*, DWORD, LPARAM lParam)
    {
        if (lpelfe->lfFaceName[0] == L'@')
            return 1;

        auto* ctx = reinterpret_cast<FontEnumContext*>(lParam);
        if (SendMessageW(ctx->combo1, CB_FINDSTRINGEXACT, static_cast<WPARAM>(-1), reinterpret_cast<LPARAM>(lpelfe->lfFaceName)) == CB_ERR)
        {
            SendMessageW(ctx->combo1, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(lpelfe->lfFaceName));
            SendMessageW(ctx->combo2, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(lpelfe->lfFaceName));
        }
        return 1;
    }

    void PopulateSystemFonts(HWND combo1, HWND combo2)
    {
        HDC hdc = GetDC(nullptr);
        LOGFONTW lf{};
        lf.lfCharSet = DEFAULT_CHARSET;
        FontEnumContext ctx{combo1, combo2};
        EnumFontFamiliesExW(hdc, &lf, EnumFontFamExProc, reinterpret_cast<LPARAM>(&ctx), 0);
        ReleaseDC(nullptr, hdc);

        LRESULT idx1 = SendMessageW(combo1, CB_SELECTSTRING, static_cast<WPARAM>(-1), reinterpret_cast<LPARAM>(g_cfg.timeFont));
        if (idx1 == CB_ERR) SendMessageW(combo1, CB_SETCURSEL, 0, 0);

        LRESULT idx2 = SendMessageW(combo2, CB_SELECTSTRING, static_cast<WPARAM>(-1), reinterpret_cast<LPARAM>(g_cfg.dateFont));
        if (idx2 == CB_ERR) SendMessageW(combo2, CB_SETCURSEL, 0, 0);
    }

    void UpdatePreviewBrushes()
    {
        if (g_timePreviewBrush) DeleteObject(g_timePreviewBrush);
        if (g_datePreviewBrush) DeleteObject(g_datePreviewBrush);
        g_timePreviewBrush = CreateSolidBrush(g_tempTimeColor);
        g_datePreviewBrush = CreateSolidBrush(g_tempDateColor);
    }

    bool PickColorDialog(HWND owner, COLORREF& color)
    {
        CHOOSECOLORW cc{};
        cc.lStructSize = sizeof(cc);
        cc.hwndOwner = owner;
        cc.rgbResult = color;
        cc.lpCustColors = g_customColors;
        cc.Flags = CC_FULLOPEN | CC_RGBINIT;

        if (ChooseColorW(&cc))
        {
            color = cc.rgbResult;
            return true;
        }
        return false;
    }

        LRESULT CALLBACK SettingsProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
    {
        switch (message)
        {
        case WM_CREATE:
        {
            HINSTANCE inst = ((LPCREATESTRUCTW)lParam)->hInstance;
            g_tempTimeColor = g_cfg.timeColor;
            g_tempDateColor = g_cfg.dateColor;
            UpdatePreviewBrushes();

            if (!g_uiFont)
            {
                g_uiFont = CreateFontW(
                    -14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                    DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                    CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI"
                );
            }

            const LangStrings& t = Tr();

            auto makeLabel = [&](const WCHAR* text, int y)
            {
                HWND lbl = CreateWindowW(L"STATIC", text, WS_CHILD | WS_VISIBLE,
                                         14, y + 3, 130, 20, hwnd, nullptr, inst, nullptr);
                SendMessageW(lbl, WM_SETFONT, (WPARAM)g_uiFont, TRUE);
            };

            makeLabel(t.lblLang, 14);
            HWND cbLang = CreateWindowW(L"COMBOBOX", nullptr,
                                        WS_CHILD | WS_VISIBLE | WS_TABSTOP | CBS_DROPDOWNLIST | WS_VSCROLL,
                                        150, 12, 175, 160, hwnd, (HMENU)(INT_PTR)IDC_LANG_COMBO, inst, nullptr);
            SendMessageW(cbLang, WM_SETFONT, (WPARAM)g_uiFont, TRUE);
            for (int i = 0; i < LANG_COUNT; ++i)
            {
                SendMessageW(cbLang, CB_ADDSTRING, 0, (LPARAM)LANGUAGES[i].displayName);
            }
            SendMessageW(cbLang, CB_SETCURSEL, (WPARAM)g_cfg.langIndex, 0);

            makeLabel(t.lblTimeFont, 50);
            HWND cbTimeFont = CreateWindowW(L"COMBOBOX", nullptr,
                                            WS_CHILD | WS_VISIBLE | WS_TABSTOP | CBS_DROPDOWNLIST | CBS_SORT | WS_VSCROLL,
                                            150, 48, 175, 220, hwnd, (HMENU)(INT_PTR)IDC_TIME_FONT, inst, nullptr);
            SendMessageW(cbTimeFont, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

            WCHAR buf[32]{};
            wsprintfW(buf, L"%d", g_cfg.timeSize);
            makeLabel(t.lblTimeSize, 82);
            HWND edtTimeSize = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", buf,
                                               WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_NUMBER,
                                               150, 80, 175, 22, hwnd, (HMENU)(INT_PTR)IDC_TIME_SIZE, inst, nullptr);
            SendMessageW(edtTimeSize, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

            makeLabel(t.lblTimeColor, 112);
            HWND btnTimeColor = CreateWindowW(L"BUTTON", t.btnPickColor,
                                              WS_CHILD | WS_VISIBLE | WS_TABSTOP,
                                              184, 110, 141, 24, hwnd, (HMENU)(INT_PTR)IDC_TIME_COLOR_BTN, inst, nullptr);
            SendMessageW(btnTimeColor, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

            makeLabel(t.lblDateFont, 150);
            HWND cbDateFont = CreateWindowW(L"COMBOBOX", nullptr,
                                            WS_CHILD | WS_VISIBLE | WS_TABSTOP | CBS_DROPDOWNLIST | CBS_SORT | WS_VSCROLL,
                                            150, 148, 175, 220, hwnd, (HMENU)(INT_PTR)IDC_DATE_FONT, inst, nullptr);
            SendMessageW(cbDateFont, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

            wsprintfW(buf, L"%d", g_cfg.dateSize);
            makeLabel(t.lblDateSize, 182);
            HWND edtDateSize = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", buf,
                                               WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_NUMBER,
                                               150, 180, 175, 22, hwnd, (HMENU)(INT_PTR)IDC_DATE_SIZE, inst, nullptr);
            SendMessageW(edtDateSize, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

            makeLabel(t.lblDateColor, 212);
            HWND btnDateColor = CreateWindowW(L"BUTTON", t.btnPickColor,
                                              WS_CHILD | WS_VISIBLE | WS_TABSTOP,
                                              184, 210, 141, 24, hwnd, (HMENU)(INT_PTR)IDC_DATE_COLOR_BTN, inst, nullptr);
            SendMessageW(btnDateColor, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

            PopulateSystemFonts(cbTimeFont, cbDateFont);

            HWND btnReset = CreateWindowW(L"BUTTON", t.btnReset,
                                          WS_CHILD | WS_VISIBLE | WS_TABSTOP,
                                          14, 252, 95, 26, hwnd, (HMENU)(INT_PTR)IDC_BTN_RESET, inst, nullptr);
            HWND btnApply = CreateWindowW(L"BUTTON", t.btnApply,
                                          WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON,
                                          125, 252, 95, 26, hwnd, (HMENU)(INT_PTR)IDC_BTN_APPLY, inst, nullptr);
            HWND btnClose = CreateWindowW(L"BUTTON", t.btnClose,
                                          WS_CHILD | WS_VISIBLE | WS_TABSTOP,
                                          230, 252, 95, 26, hwnd, (HMENU)(INT_PTR)IDC_BTN_CLOSE, inst, nullptr);

            SendMessageW(btnReset, WM_SETFONT, (WPARAM)g_uiFont, TRUE);
            SendMessageW(btnApply, WM_SETFONT, (WPARAM)g_uiFont, TRUE);
            SendMessageW(btnClose, WM_SETFONT, (WPARAM)g_uiFont, TRUE);
            return 0;
        }

        case WM_PAINT:
        {
            PAINTSTRUCT ps{};
            HDC dc = BeginPaint(hwnd, &ps);

            RECT rcTime{150, 111, 176, 133};
            FillRect(dc, &rcTime, g_timePreviewBrush);
            FrameRect(dc, &rcTime, (HBRUSH)GetStockObject(GRAY_BRUSH));

            RECT rcDate{150, 211, 176, 233};
            FillRect(dc, &rcDate, g_datePreviewBrush);
            FrameRect(dc, &rcDate, (HBRUSH)GetStockObject(GRAY_BRUSH));

            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_COMMAND:
        {
            const int id = LOWORD(wParam);
            if (id == IDC_TIME_COLOR_BTN)
            {
                if (PickColorDialog(hwnd, g_tempTimeColor))
                {
                    UpdatePreviewBrushes();
                    InvalidateRect(hwnd, nullptr, FALSE);
                }
            }
            else if (id == IDC_DATE_COLOR_BTN)
            {
                if (PickColorDialog(hwnd, g_tempDateColor))
                {
                    UpdatePreviewBrushes();
                    InvalidateRect(hwnd, nullptr, FALSE);
                }
            }
                       else if (id == IDC_BTN_RESET)
            {
                g_cfg.langIndex = 0;
                lstrcpyW(g_cfg.timeFont, L"Segoe UI");

                lstrcpyW(g_cfg.timeFont, L"Segoe UI");
                g_cfg.timeSize = 82;
                g_cfg.timeColor = RGB(245, 247, 255);

                lstrcpyW(g_cfg.dateFont, L"Tahoma");
                g_cfg.dateSize = 22;
                g_cfg.dateColor = RGB(220, 225, 235);

                g_cfg.posX = 100;
                g_cfg.posY = 100;

                g_tempTimeColor = g_cfg.timeColor;
                g_tempDateColor = g_cfg.dateColor;
                UpdatePreviewBrushes();

                DeleteFileW(g_iniPath);
                SaveAllConfig();
                CreateFonts();

                if (g_mainHwnd)
                {
                    SetWindowPos(g_mainHwnd, nullptr, 100, 100, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
                    SavePosition(g_mainHwnd);
                    InvalidateRect(g_mainHwnd, nullptr, FALSE);
                }
                DestroyWindow(hwnd);
            }
            else if (id == IDC_BTN_APPLY)
            {
                int prevLang = g_cfg.langIndex;
                LRESULT selLang = SendDlgItemMessageW(hwnd, IDC_LANG_COMBO, CB_GETCURSEL, 0, 0);
                if (selLang >= 0 && selLang < LANG_COUNT)
                {
                    g_cfg.langIndex = (int)selLang;
                }

                LRESULT selTimeFont = SendDlgItemMessageW(hwnd, IDC_TIME_FONT, CB_GETCURSEL, 0, 0);
                if (selTimeFont != CB_ERR)
                {
                    SendDlgItemMessageW(hwnd, IDC_TIME_FONT, CB_GETLBTEXT, (WPARAM)selTimeFont, (LPARAM)g_cfg.timeFont);
                }

                BOOL ok = FALSE;
                int tSize = (int)GetDlgItemInt(hwnd, IDC_TIME_SIZE, &ok, FALSE);
                if (ok && tSize >= 10 && tSize <= 150) g_cfg.timeSize = tSize;

                LRESULT selDateFont = SendDlgItemMessageW(hwnd, IDC_DATE_FONT, CB_GETCURSEL, 0, 0);
                if (selDateFont != CB_ERR)
                {
                    SendDlgItemMessageW(hwnd, IDC_DATE_FONT, CB_GETLBTEXT, (WPARAM)selDateFont, (LPARAM)g_cfg.dateFont);
                }

                int dSize = (int)GetDlgItemInt(hwnd, IDC_DATE_SIZE, &ok, FALSE);
                if (ok && dSize >= 8 && dSize <= 80) g_cfg.dateSize = dSize;

                g_cfg.timeColor = g_tempTimeColor;
                g_cfg.dateColor = g_tempDateColor;

                SaveAllConfig();
                CreateFonts();
                if (g_mainHwnd)
                {
                    InvalidateRect(g_mainHwnd, nullptr, FALSE);
                }

                if (prevLang != g_cfg.langIndex)
                {
                    DestroyWindow(hwnd);
                }
            }
            else if (id == IDC_BTN_CLOSE)
            {
                DestroyWindow(hwnd);
            }
            return 0;
        }

        case WM_DESTROY:
            g_settingsHwnd = nullptr;
            return 0;
        }

        return DefWindowProcW(hwnd, message, wParam, lParam);
    }

    
    void OpenSettingsWindow(HWND parent)

    {
        if (g_settingsHwnd && IsWindow(g_settingsHwnd))
        {
            SetForegroundWindow(g_settingsHwnd);
            return;
        }

        HINSTANCE inst = (HINSTANCE)GetWindowLongPtrW(parent, GWLP_HINSTANCE);

        WNDCLASSW wc{};
        wc.lpfnWndProc = SettingsProc;
        wc.hInstance = inst;
        wc.lpszClassName = L"ChronosSettingsWindow";
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        RegisterClassW(&wc);

        RECT rc{};
        GetWindowRect(parent, &rc);

        g_settingsHwnd = CreateWindowExW(
            WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
            wc.lpszClassName,
            Tr().winTitle,
            WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
            rc.left + 50,
            rc.top + 10,
            352,
            325,
            parent,
            nullptr,
            inst,
            nullptr
        );

        if (g_settingsHwnd)
        {
            ShowWindow(g_settingsHwnd, SW_SHOW);
            UpdateWindow(g_settingsHwnd);
        }
    }
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
        CreateFonts();
        SetTimer(hwnd, 1, 1000, nullptr);
        return 0;

    case WM_TIMER:
    {
        SYSTEMTIME now{};
        GetLocalTime(&now);
        if (now.wMinute != g_lastMinute)
        {
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        return 0;
    }

    case WM_ERASEBKGND:
        return 1;

    case WM_PAINT:
    {
        PAINTSTRUCT ps{};
        HDC dc = BeginPaint(hwnd, &ps);
        DrawClock(hwnd, dc);
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_LBUTTONDOWN:
        ReleaseCapture();
        SendMessageW(hwnd, WM_NCLBUTTONDOWN, HTCAPTION, 0);
        return 0;

    case WM_EXITSIZEMOVE:
        SavePosition(hwnd);
        return 0;

    case WM_RBUTTONUP:
    {
        HMENU menu = CreatePopupMenu();
        if (!menu)
            return 0;

        const LangStrings& t = Tr();
        AppendMenuW(menu, MF_STRING, IDM_SETTINGS, t.menuSettings);
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(menu, MF_STRING, IDM_EXIT, t.menuExit);

        POINT point{};
        GetCursorPos(&point);
        SetForegroundWindow(hwnd);

        const UINT selected = TrackPopupMenu(
            menu,
            TPM_RETURNCMD | TPM_RIGHTBUTTON,
            point.x,
            point.y,
            0,
            hwnd,
            nullptr
        );

        DestroyMenu(menu);

        if (selected == IDM_SETTINGS)
            OpenSettingsWindow(hwnd);
        else if (selected == IDM_EXIT)
            DestroyWindow(hwnd);

        return 0;
    }

    case WM_DESTROY:
        SavePosition(hwnd);
        KillTimer(hwnd, 1);
        DestroyResources();
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(hwnd, message, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int showCommand)
{
    InitIniPath();
    LoadConfig();

    WNDCLASSW windowClass{};
    windowClass.lpfnWndProc = WindowProc;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = L"ChronosWindow";
    windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);

    if (!RegisterClassW(&windowClass))
        return 1;

    g_mainHwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOOLWINDOW,
        windowClass.lpszClassName,
        L"Chronos",
        WS_POPUP,
        g_cfg.posX,
        g_cfg.posY,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        nullptr,
        nullptr,
        instance,
        nullptr
    );

    if (!g_mainHwnd)
        return 1;

    SetLayeredWindowAttributes(
        g_mainHwnd,
        TRANSPARENT_COLOR,
        0,
        LWA_COLORKEY
    );

    ShowWindow(g_mainHwnd, showCommand);
    UpdateWindow(g_mainHwnd);

    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0)
    {
        if (g_settingsHwnd && IsDialogMessageW(g_settingsHwnd, &message))
            continue;

        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    return (int)message.wParam;
}
