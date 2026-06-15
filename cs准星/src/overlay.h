#include<windows.h>
#include<iostream>
#include<string>

#define WNDType WS_POPUP
// #define WNDType WS_OVERLAPPEDWINDOW | WS_VISIBLE
#define WNDFeature WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE
// #define WNDFeature WS_EX_TOPMOST | WS_EX_TRANSPARENT
#define DEFAULT_HEIGHT 9
#define DEFAULT_WIDTH 9

void registerWND(HINSTANCE hInstance);
HWND CreateWindowsInstance(HINSTANCE hInstance, int height, int width);
BITMAPINFO GetBMI(int height, int width);
void DrawCrosshair(void* pvBits, int height, int width);
LRESULT CALLBACK GetWindowProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
void CombineMap(HWND hWnd, HDC hdcScreen, int height, int width, HDC hdcMem);