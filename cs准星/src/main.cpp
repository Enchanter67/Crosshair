#include "overlay.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow){
    // AllocConsole();freopen("CONOUT$", "w", stdout);

    HANDLE hMutex = CreateMutexA(nullptr, FALSE, "Global\\MyCrosshair_Mutex");//创建windows互斥锁
    if(GetLastError() == ERROR_ALREADY_EXISTS){
        MessageBoxA(NULL, "no permission to create two instance", "MyCrosshair", MB_OK);
        return 0;
    }
  
    int height = DEFAULT_HEIGHT, width = DEFAULT_WIDTH;

    registerWND(hInstance); //注册窗口类
    HWND hWnd = CreateWindowsInstance(hInstance, height, width); //创建窗口实例
    HDC hdcScreen = GetDC(nullptr); //获取屏幕参数
    HDC hdcMem = CreateCompatibleDC(hdcScreen); //获取画布（内存DC）
    void* pvBits = nullptr;
    BITMAPINFO bmi = GetBMI(height, width);
    HBITMAP hBitmap = CreateDIBSection(hdcScreen, &bmi, DIB_RGB_COLORS, &pvBits, nullptr, 0);
    
    HBITMAP hOld = (HBITMAP)SelectObject(hdcMem, hBitmap);

    DrawCrosshair(pvBits, height, width);//画位图

    CombineMap(hWnd, hdcScreen, height, width, hdcMem);//将位图渲染到画布上
    ShowWindow(hWnd, SW_SHOW);
   
    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    DeleteObject(hBitmap);
    DeleteDC(hdcMem);
    ReleaseDC(nullptr, hdcScreen);
    CloseHandle(hMutex);

    return 0;
}