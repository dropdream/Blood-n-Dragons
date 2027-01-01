/* Minimal window for Windows: shows a buffer of 0x00RRGGBB pixels and delivers keys. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define KEY_CAP 64
static HWND g_wnd;
static int g_closed, g_w, g_h, g_head, g_tail;
static int g_keys[KEY_CAP];
static unsigned char g_held[256]; /* bit 0: down; bit 1: pressed since the last query */
static uint32_t *g_px; /* copy of the last frame, to repaint whenever Windows asks */

static void push(int k) {
    int next = (g_tail + 1) % KEY_CAP;
    if (next != g_head) { g_keys[g_tail] = k; g_tail = next; }
}

static void blit(HDC dc) {
    RECT r;
    GetClientRect(g_wnd, &r);
    /* Integer scale, so every pixel stays sharp. */
    int s = min((int)r.right / g_w, (int)r.bottom / g_h);
    if (s < 1) s = 1;
    int dw = g_w * s, dh = g_h * s, x = (r.right - dw) / 2, y = (r.bottom - dh) / 2;
    /* Black margins without erasing the picture first, so it does not flicker. */
    PatBlt(dc, 0, 0, r.right, y, BLACKNESS);
    PatBlt(dc, 0, y + dh, r.right, r.bottom - y - dh, BLACKNESS);
    PatBlt(dc, 0, y, x, dh, BLACKNESS);
    PatBlt(dc, x + dw, y, r.right - x - dw, dh, BLACKNESS);
    BITMAPINFO bi = {0};
    bi.bmiHeader.biSize = sizeof bi.bmiHeader;
    bi.bmiHeader.biWidth = g_w;
    bi.bmiHeader.biHeight = -g_h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    SetStretchBltMode(dc, COLORONCOLOR);
    StretchDIBits(dc, x, y, dw, dh, 0, 0, g_w, g_h, g_px, &bi, DIB_RGB_COLORS, SRCCOPY);
}

static LRESULT CALLBACK proc(HWND w, UINT m, WPARAM wp, LPARAM lp) {
    switch (m) {
    case WM_ERASEBKGND: return 1;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(w, &ps);
        if (g_px) blit(dc);
        EndPaint(w, &ps);
        return 0;
    }
    case WM_CLOSE: g_closed = 1; return 0;
    case WM_KEYDOWN:
        /* Accept, back and delete do not repeat while the key is held. */
        if ((lp & (1 << 30)) && (wp == VK_RETURN || wp == VK_ESCAPE || wp == VK_DELETE)) return 0;
        push((int)wp);
        if (wp < 256) g_held[wp] = 3;
        return 0;
    case WM_KEYUP: if (wp < 256) g_held[wp] &= 2; return 0;
    case WM_KILLFOCUS: memset(g_held, 0, sizeof g_held); return 0;
    case WM_CHAR: push(0x10000 + (int)wp); return 0;
    }
    return DefWindowProcW(w, m, wp, lp);
}

/* Window size in multiples of the picture, or borderless full screen. */
void bnd_mode(int32_t scale, int32_t full) {
    MONITORINFO mi = {sizeof mi};
    GetMonitorInfoW(MonitorFromWindow(g_wnd, MONITOR_DEFAULTTONEAREST), &mi);
    RECT r = mi.rcMonitor;
    DWORD style = WS_POPUP;
    if (!full) {
        RECT area = mi.rcWork;
        style = WS_OVERLAPPEDWINDOW;
        /* If it does not fit on the screen, use the largest size that does. */
        for (;; scale--) {
            SetRect(&r, 0, 0, g_w * scale, g_h * scale);
            AdjustWindowRect(&r, style, FALSE);
            if (scale <= 1 || (r.right - r.left <= area.right - area.left && r.bottom - r.top <= area.bottom - area.top)) break;
        }
        int w = r.right - r.left, h = r.bottom - r.top;
        int x = area.left + (area.right - area.left - w) / 2, y = area.top + (area.bottom - area.top - h) / 2;
        SetRect(&r, x, y, x + w, y + h);
    }
    SetWindowLongPtrW(g_wnd, GWL_STYLE, style | WS_VISIBLE);
    SetWindowPos(g_wnd, NULL, r.left, r.top, r.right - r.left, r.bottom - r.top, SWP_NOZORDER | SWP_FRAMECHANGED);
    InvalidateRect(g_wnd, NULL, TRUE);
}

int32_t bnd_open(int32_t w, int32_t h, int32_t scale, int32_t full) {
    WNDCLASSW c = {0};
    DWORD self;
    if (GetConsoleProcessList(&self, 1) == 1) FreeConsole(); /* opened with a double click: no console needed */
    SetProcessDPIAware(); /* without this, Windows stretches the picture and blurs it */
    c.lpfnWndProc = proc;
    c.hInstance = GetModuleHandleW(NULL);
    c.lpszClassName = L"BloodNDragons";
    c.hCursor = LoadCursorW(NULL, (LPCWSTR)IDC_ARROW);
    c.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    if (!RegisterClassW(&c)) return 0;
    g_w = w; g_h = h;
    g_px = calloc((size_t)w * (size_t)h, sizeof *g_px);
    if (!g_px) return 0;
    g_wnd = CreateWindowExW(0, c.lpszClassName, L"Blood&Dragons", WS_OVERLAPPEDWINDOW,
                            CW_USEDEFAULT, CW_USEDEFAULT, w, h, NULL, NULL, c.hInstance, NULL);
    if (!g_wnd) return 0;
    bnd_mode(scale, full);
    ShowWindow(g_wnd, SW_SHOW);
    SetForegroundWindow(g_wnd);
    return 1;
}

void bnd_present(const uint32_t *px, size_t n) {
    if (n < (size_t)g_w * (size_t)g_h) return;
    memcpy(g_px, px, (size_t)g_w * (size_t)g_h * sizeof *g_px);
    HDC dc = GetDC(g_wnd);
    blit(dc);
    ReleaseDC(g_wnd, dc);
}

/* Virtual key code; 0x10000 plus the character when typing text; 0 if there is none, -1 if the window was closed. */
int32_t bnd_poll(void) {
    MSG m;
    while (PeekMessageW(&m, NULL, 0, 0, PM_REMOVE)) { TranslateMessage(&m); DispatchMessageW(&m); }
    if (g_closed) return -1;
    if (g_head == g_tail) return 0;
    int k = g_keys[g_head];
    g_head = (g_head + 1) % KEY_CAP;
    return k;
}

/* 1 if the key is down, or was pressed and released since the last query. */
int32_t bnd_held(int32_t key) {
    if (key < 0 || key > 255) return 0;
    int on = g_held[key] != 0;
    g_held[key] &= 1;
    return on;
}

void bnd_sleep(int32_t ms) { Sleep((DWORD)ms); }
