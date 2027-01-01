/* Ventana mínima para Windows: muestra un búfer de píxeles 0x00RRGGBB y entrega teclas. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stddef.h>
#include <stdint.h>

#define KEY_CAP 64
static HWND g_wnd;
static int g_closed, g_w, g_h, g_head, g_tail;
static int g_keys[KEY_CAP];
static const uint32_t *g_px; /* solo válido durante bnd_present */

static void blit(HDC dc) {
    RECT r;
    GetClientRect(g_wnd, &r);
    /* Escala entera para que cada punto quede nítido. */
    int s = min((int)r.right / g_w, (int)r.bottom / g_h);
    if (s < 1) s = 1;
    int dw = g_w * s, dh = g_h * s, x = (r.right - dw) / 2, y = (r.bottom - dh) / 2;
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
    case WM_CLOSE: g_closed = 1; return 0;
    case WM_KEYDOWN: {
        int next = (g_tail + 1) % KEY_CAP;
        if (next != g_head) { g_keys[g_tail] = (int)wp; g_tail = next; }
        return 0;
    }
    }
    return DefWindowProcW(w, m, wp, lp);
}

int32_t bnd_open(int32_t w, int32_t h, int32_t scale) {
    WNDCLASSW c = {0};
    c.lpfnWndProc = proc;
    c.hInstance = GetModuleHandleW(NULL);
    c.lpszClassName = L"BloodNDragons";
    c.hCursor = LoadCursorW(NULL, (LPCWSTR)IDC_ARROW);
    c.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    if (!RegisterClassW(&c)) return 0;
    g_w = w; g_h = h;
    RECT r = {0, 0, w * scale, h * scale};
    AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);
    g_wnd = CreateWindowExW(0, c.lpszClassName, L"Blood-n-Dragons", WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                            CW_USEDEFAULT, CW_USEDEFAULT, r.right - r.left, r.bottom - r.top,
                            NULL, NULL, c.hInstance, NULL);
    return g_wnd != NULL;
}

void bnd_present(const uint32_t *px, size_t n) {
    if (n < (size_t)g_w * (size_t)g_h) return;
    HDC dc = GetDC(g_wnd);
    g_px = px;
    blit(dc);
    g_px = NULL;
    ReleaseDC(g_wnd, dc);
}

/* Código virtual de la tecla, 0 si no hay ninguna, -1 si se cerró la ventana. */
int32_t bnd_poll(void) {
    MSG m;
    while (PeekMessageW(&m, NULL, 0, 0, PM_REMOVE)) { TranslateMessage(&m); DispatchMessageW(&m); }
    if (g_closed) return -1;
    if (g_head == g_tail) return 0;
    int k = g_keys[g_head];
    g_head = (g_head + 1) % KEY_CAP;
    return k;
}

void bnd_sleep(int32_t ms) { Sleep((DWORD)ms); }
