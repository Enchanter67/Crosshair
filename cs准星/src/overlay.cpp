#include "overlay.h"

const wchar_t CLASS_NAME[] = L"myCrosshair";

void registerWND(HINSTANCE hInstance){
    WNDCLASSEXW wc = {sizeof(wc)};
    wc.lpfnWndProc = GetWindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    RegisterClassExW(&wc);
}

HWND CreateWindowsInstance(HINSTANCE hInstance, int height, int width){

    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);
    int posX = (int)(screenW * 0.5) - width * 0.5;  // 屏幕宽度的 50%
    int posY = (int)(screenH * 0.5) - height * 0.5; 
    int winW = width;
    int winH = height;

    HWND hWnd = CreateWindowExW(
        WNDFeature,
        CLASS_NAME,
        L"标题test",
        WNDType, //窗口样式 弹出式窗口
        posX, posY,
        winW, winH,
        nullptr, nullptr, hInstance, nullptr
    );

    return hWnd;
}

BITMAPINFO GetBMI(int height, int width){
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
    bmi.bmiHeader.biWidth       = width;
    bmi.bmiHeader.biHeight      = height;
    bmi.bmiHeader.biPlanes      = 1;
    bmi.bmiHeader.biBitCount    = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    return bmi;
}

void DrawCrosshair(void* pvBits, int height, int width){
    BYTE* pixels = (BYTE*)pvBits;
    for (int y = height / 3; y < height / 3 * 2; ++y) {
        for (int x = 0; x < width / 3; ++x) {
            int idx = (y * width + x) * 4;
            pixels[idx + 0] = 0;    // B
            pixels[idx + 1] = 255;    // G
            pixels[idx + 2] = 0;  // R
            pixels[idx + 3] = 255;  // A 
        }
    }
    for (int y = 0; y < height / 3; ++y) {
        for (int x = width / 3; x < width / 3 * 2; ++x) {
            int idx = (y * width + x) * 4;
            pixels[idx + 0] = 0;    // B
            pixels[idx + 1] = 255;    // G
            pixels[idx + 2] = 0;  // R
            pixels[idx + 3] = 255;  // A 
        }
    }
    for (int y = height / 3; y < height / 3 * 2; ++y) {
        for (int x = width / 3 * 2; x < width; ++x) {
            int idx = (y * width + x) * 4;
            pixels[idx + 0] = 0;    // B
            pixels[idx + 1] = 255;    // G
            pixels[idx + 2] = 0;  // R
            pixels[idx + 3] = 255;  // A 
        }
    }
    for (int y = height / 3 * 2; y < height; ++y) {
        for (int x = width / 3; x < width / 3 * 2; ++x) {
            int idx = (y * width + x) * 4;
            pixels[idx + 0] = 0;    // B
            pixels[idx + 1] = 255;    // G
            pixels[idx + 2] = 0;  // R
            pixels[idx + 3] = 255;  // A 
        }
    }
}

void CombineMap(HWND hWnd, HDC hdcScreen, int height, int width, HDC hdcMem){
    BLENDFUNCTION blend = {};
    blend.BlendOp = AC_SRC_OVER;
    blend.BlendFlags = 0;
    blend.SourceConstantAlpha = 255;
    blend.AlphaFormat = AC_SRC_ALPHA;

    POINT ptSrc = {0, 0};
    SIZE size = {width, height};

    UpdateLayeredWindow(hWnd, hdcScreen, nullptr, &size, hdcMem, &ptSrc, 0, &blend, ULW_ALPHA);
}

LRESULT CALLBACK GetWindowProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}