#include <iostream>
#include <windows.h>

int scrWidth;
int scrHeight;
int interval = 20;
LRESULT CALLBACK Melt(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg)
	{
	case WM_CREATE:
	{
		HDC dekstop = GetDC(HWND_DESKTOP);
		HDC window = GetDC(hwnd);

		BitBlt(window, 0, 0, scrWidth, scrHeight, dekstop, 0, 0, SRCCOPY);
		ReleaseDC(hwnd, window);
		ReleaseDC(HWND_DESKTOP, dekstop);

		SetTimer(hwnd, 0, interval, 0);
		ShowWindow(hwnd, SW_SHOW);

		break;
	}
	case WM_PAINT:
	{
		ValidateRect(hwnd, 0);
		break;
	}
	case WM_TIMER:
	{
		HDC wndw = GetDC(hwnd);

		int x = (rand() % scrWidth) - (200 / 2);
		int y = (rand() % 15);

		int width = rand() % 200;
		BitBlt(wndw, x, y, width, scrHeight, wndw, x, 0, SRCCOPY);

		ReleaseDC(hwnd, wndw);
		break;
	}
	case WM_DESTROY:
	{
		KillTimer(hwnd, 0);
		PostQuitMessage(0);
		break;
	}
	return 0;
	}
	return DefWindowProc(hwnd,msg,wParam,lParam);
}

int APIENTRY main(HINSTANCE hint, HINSTANCE prev, LPSTR cmd, int showCmd)
{
	scrWidth = GetSystemMetrics(SM_CXSCREEN);
	scrHeight = GetSystemMetrics(SM_CXSCREEN);

	WNDCLASS wndClass = { 0,Melt,0,0,hint,0,LoadCursorW(0,IDC_ARROW),0,0,L"ScreenMelting" };
	if (RegisterClass(&wndClass))
	{
		HWND hwnd = CreateWindowExA(WS_EX_TOPMOST, "ScreenMelting", 0, WS_POPUP, 0, 0, scrWidth, scrHeight, HWND_DESKTOP, 0, hint, 0);
		if (hwnd)
		{
			srand(GetTickCount());
			MSG msg = { 0 };
			while (msg.message != WM_QUIT)
			{
				if (PeekMessage(&msg, 0, 0, 0, PM_REMOVE)) {
					TranslateMessage(&msg);
					DispatchMessage(&msg);
				}
			}
		}
	}
}