#include <windows.h>

namespace
{
    constexpr int WINDOW_WIDTH = 460;
    constexpr int WINDOW_HEIGHT = 160;
    constexpr COLORREF TRANSPARENT_COLOR = RGB(1, 2, 3);

    HFONT g_timeFont = nullptr;
    HFONT g_dateFont = nullptr;
    HBRUSH g_backgroundBrush = nullptr;

    void CreateFonts()
    {
        g_timeFont = CreateFontW(
            -82, 0, 0, 0, FW_LIGHT,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_TT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY,
            DEFAULT_PITCH | FF_SWISS,
            L"Segoe UI"
        );

        // Tahoma is a clean sans-serif font with good Cyrillic support.
        g_dateFont = CreateFontW(
            -22, 0, 0, 0, FW_NORMAL,
            FALSE, FALSE, FALSE,
            RUSSIAN_CHARSET,
            OUT_TT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY,
            DEFAULT_PITCH | FF_SWISS,
            L"Tahoma"
        );

        g_backgroundBrush = CreateSolidBrush(TRANSPARENT_COLOR);
    }

    void DestroyResources()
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

        if (g_backgroundBrush)
        {
            DeleteObject(g_backgroundBrush);
            g_backgroundBrush = nullptr;
        }
    }

    void DrawClock(HWND hwnd, HDC dc)
    {
        RECT clientRect{};
        GetClientRect(hwnd, &clientRect);
        FillRect(dc, &clientRect, g_backgroundBrush);

        SYSTEMTIME now{};
        GetLocalTime(&now);

        WCHAR timeText[16]{};
        WCHAR dateText[128]{};

        wsprintfW(timeText, L"%02u:%02u", now.wHour, now.wMinute);

        if (!GetDateFormatEx(
                LOCALE_NAME_USER_DEFAULT,
                0,
                &now,
                L"dddd, d MMMM yyyy",
                dateText,
                static_cast<int>(sizeof(dateText) / sizeof(dateText[0])),
                nullptr))
        {
            lstrcpyW(dateText, L"Дата недоступна");
        }
        else if (dateText[0] != L'\0')
        {
            // Make the weekday start with a capital letter.
            CharUpperBuffW(dateText, 1);
        }

        SetBkMode(dc, TRANSPARENT);
        HGDIOBJ oldFont = SelectObject(dc, g_timeFont);
        SetTextColor(dc, RGB(245, 247, 255));

        RECT timeRect{0, 0, WINDOW_WIDTH, 105};
        DrawTextW(
            dc,
            timeText,
            -1,
            &timeRect,
            DT_CENTER | DT_VCENTER | DT_SINGLELINE
        );

        SelectObject(dc, g_dateFont);
        SetTextColor(dc, RGB(220, 225, 235));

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
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;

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

    case WM_RBUTTONUP:
    {
        HMENU menu = CreatePopupMenu();
        if (!menu)
            return 0;

        AppendMenuW(menu, MF_STRING, 1, L"Выход");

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

        if (selected == 1)
            DestroyWindow(hwnd);

        return 0;
    }

    case WM_DESTROY:
        KillTimer(hwnd, 1);
        DestroyResources();
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(hwnd, message, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int showCommand)
{
    WNDCLASSW windowClass{};
    windowClass.lpfnWndProc = WindowProc;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = L"ChronosWindow";
    windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);

    if (!RegisterClassW(&windowClass))
        return 1;

    HWND hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOOLWINDOW,
        windowClass.lpszClassName,
        L"Chronos",
        WS_POPUP,
        100,
        100,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        nullptr,
        nullptr,
        instance,
        nullptr
    );

    if (!hwnd)
        return 1;

    SetLayeredWindowAttributes(
        hwnd,
        TRANSPARENT_COLOR,
        0,
        LWA_COLORKEY
    );

    ShowWindow(hwnd, showCommand);
    UpdateWindow(hwnd);

    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    return static_cast<int>(message.wParam);
}
