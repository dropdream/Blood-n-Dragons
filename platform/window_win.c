/* Minimal window for Windows: shows a buffer of 0x00RRGGBB pixels and delivers keys and the mouse. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <windowsx.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define KEY_CAP 64
static HWND g_wnd;
static int g_w, g_h, g_head, g_tail;
static int g_keys[KEY_CAP];
static unsigned char g_held[256]; /* bit 0: down; bit 1: pressed since the last query */
static int g_hand, g_hidden; /* cursor: a hand over what can be clicked; hidden while only the keyboard is used */
static POINT g_last = {-1, -1};
static uint32_t *g_px; /* copy of the last frame, to repaint whenever Windows asks */

static void push(int k) {
    int next = (g_tail + 1) % KEY_CAP;
    if (next != g_head) { g_keys[g_tail] = k; g_tail = next; }
}

/* Integer scale, so every pixel stays sharp. Leaves the client area in `r`. */
static int fit(RECT *r) {
    GetClientRect(g_wnd, r);
    int s = min((int)r->right / g_w, (int)r->bottom / g_h);
    return s < 1 ? 1 : s;
}

/* Mouse event in a single number: 0x1000000 + kind, column and row of the picture. 511 is outside.
   Kinds: 0 move, 1 left down, 2 left up, 3 right, 4 wheel up, 5 wheel down. */
static void mouse(int kind, int px, int py) {
    RECT r;
    int s = fit(&r);
    int x = px - ((int)r.right - g_w * s) / 2, y = py - ((int)r.bottom - g_h * s) / 2;
    int a = x < 0 || x >= g_w * s ? 511 : x / s, b = y < 0 || y >= g_h * s ? 511 : y / s;
    int code = 0x1000000 | kind << 18 | a << 9 | b;
    /* Consecutive moves keep only the last one. */
    if (kind == 0 && g_head != g_tail) {
        int last = (g_tail + KEY_CAP - 1) % KEY_CAP;
        if (g_keys[last] >= 0x1000000 && (g_keys[last] >> 18 & 7) == 0) { g_keys[last] = code; return; }
    }
    push(code);
}

static void blit(HDC dc) {
    RECT r;
    int s = fit(&r);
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
    case WM_CLOSE: push(-1); return 0; /* the game decides: there may be something to save */
    case WM_KEYDOWN:
        /* Accept, back and delete do not repeat while the key is held. */
        if ((lp & (1 << 30)) && (wp == VK_RETURN || wp == VK_ESCAPE || wp == VK_DELETE)) return 0;
        push((int)wp);
        if (!g_hidden) { g_hidden = 1; SetCursor(NULL); }
        if (wp < 256) g_held[wp] = 3;
        return 0;
    case WM_KEYUP: if (wp < 256) g_held[wp] &= 2; return 0;
    case WM_KILLFOCUS: memset(g_held, 0, sizeof g_held); return 0;
    case WM_MOUSEMOVE:
        /* Windows also sends this when nothing moved. */
        if (GET_X_LPARAM(lp) == g_last.x && GET_Y_LPARAM(lp) == g_last.y) return 0;
        g_last.x = GET_X_LPARAM(lp); g_last.y = GET_Y_LPARAM(lp);
        g_hidden = 0;
        mouse(0, g_last.x, g_last.y);
        return 0;
    case WM_LBUTTONDOWN: SetCapture(w); mouse(1, GET_X_LPARAM(lp), GET_Y_LPARAM(lp)); return 0;
    case WM_LBUTTONUP: ReleaseCapture(); mouse(2, GET_X_LPARAM(lp), GET_Y_LPARAM(lp)); return 0;
    case WM_RBUTTONDOWN: mouse(3, GET_X_LPARAM(lp), GET_Y_LPARAM(lp)); return 0;
    case WM_MOUSEWHEEL: {
        /* Fine wheels and touchpads send fractions of a notch. */
        static int sum;
        POINT p = {GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
        ScreenToClient(w, &p);
        sum += GET_WHEEL_DELTA_WPARAM(wp);
        for (; sum >= WHEEL_DELTA; sum -= WHEEL_DELTA) mouse(4, p.x, p.y);
        for (; sum <= -WHEEL_DELTA; sum += WHEEL_DELTA) mouse(5, p.x, p.y);
        return 0;
    }
    case WM_SETCURSOR:
        if (LOWORD(lp) != HTCLIENT) break;
        SetCursor(g_hidden ? NULL : LoadCursorW(NULL, (LPCWSTR)(g_hand ? IDC_HAND : IDC_ARROW)));
        return TRUE;
    case WM_CHAR: push(0x10000 + (int)wp); return 0;
    }
    return DefWindowProcW(w, m, wp, lp);
}

/* Largest scale of a `w` by `h` picture whose window fits on the monitor. */
static int largest(const MONITORINFO *mi, int w, int h) {
    int s = 1;
    for (;; s++) {
        RECT r = {0, 0, w * (s + 1), h * (s + 1)};
        AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);
        if (r.right - r.left > mi->rcWork.right - mi->rcWork.left || r.bottom - r.top > mi->rcWork.bottom - mi->rcWork.top) return s;
    }
}

/* The same, before or after opening the window. */
int32_t bnd_limit(int32_t w, int32_t h) {
    MONITORINFO mi = {sizeof mi};
    SetProcessDPIAware(); /* without this, Windows stretches the picture and blurs it */
    GetMonitorInfoW(MonitorFromWindow(g_wnd, MONITOR_DEFAULTTOPRIMARY), &mi);
    return largest(&mi, w, h);
}

/* 1 while the cursor is over something that can be clicked. */
void bnd_hand(int32_t on) {
    g_hand = on;
    if (!g_hidden) SetCursor(LoadCursorW(NULL, (LPCWSTR)(on ? IDC_HAND : IDC_ARROW)));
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
        scale = max(1, min(scale, largest(&mi, g_w, g_h)));
        SetRect(&r, 0, 0, g_w * scale, g_h * scale);
        AdjustWindowRect(&r, style, FALSE);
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

/* Virtual key code; 0x10000 plus the character when typing text; from 0x1000000, the mouse; 0 if there is none, -1 if the window is asked to close. */
int32_t bnd_poll(void) {
    MSG m;
    while (PeekMessageW(&m, NULL, 0, 0, PM_REMOVE)) { TranslateMessage(&m); DispatchMessageW(&m); }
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
