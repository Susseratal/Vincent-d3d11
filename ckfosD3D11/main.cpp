// #include <iostream>
#include <Windows.h>
#include <memory>
#include <winres.h>
#include "Globals.h"
#include "resource.h"
#include "Vincent.h"

const int winWidth = 1920;
const int winHeight = 1080;

LRESULT CALLBACK WindowCallbackProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
	PAINTSTRUCT paintStruct;
	HDC hDC;
	switch (message) {
		case WM_PAINT:
			hDC = BeginPaint(hwnd, &paintStruct); // set the window's background colour
			EndPaint(hwnd, &paintStruct); // the rest of our rendering is handled by d3d11 so nothing more need go here
			break;

		case WM_DESTROY:
			PostQuitMessage(0);
			break;

		default:
				return DefWindowProc(hwnd, message, wParam, lParam);
		}
		return 0;
	}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE prevInstance, LPWSTR cmdLine, int cmdShow) {
	UNREFERENCED_PARAMETER(prevInstance);
	UNREFERENCED_PARAMETER(cmdLine);

	const wchar_t CLASS_NAME[] = L"ckfosWindowClass";

	HMODULE moduleHandle = GetModuleHandleA("ckfosD3D11.exe");
	SetCursorAtIndex(0, LoadCursor(moduleHandle, MAKEINTRESOURCE(102))); // pointer
	SetCursorAtIndex(1, LoadCursor(moduleHandle, MAKEINTRESOURCE(104))); // open grab
	SetCursorAtIndex(2, LoadCursor(moduleHandle, MAKEINTRESOURCE(105))); // closed grab
	SetCursorAtIndex(3, LoadCursor(moduleHandle, MAKEINTRESOURCE(106))); // fuck you

	WNDCLASSEX wndClass = { 0 };
	wndClass.cbSize = sizeof(WNDCLASSEX);
	wndClass.style = CS_HREDRAW | CS_VREDRAW;
	wndClass.lpfnWndProc = WindowCallbackProc; // function pointer
	wndClass.hInstance = hInstance;
	wndClass.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wndClass.lpszMenuName = NULL;
	wndClass.lpszClassName = CLASS_NAME;
	
	// wndClass.hCursor = LoadCursor(NULL, IDC_ARROW); // change for a custom cursor
	// wndClass.hCursor = cursors[activeCursorIndex]; 

	SetMouseCursor(MC_POINTER);

	if (!RegisterClassEx(&wndClass)) {
		return -1;
	}

	RECT rc = { 0, 0, winWidth, winHeight };
	AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);


	HWND hwnd = CreateWindowEx(0, CLASS_NAME, L"Epic new open world rpg im making", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, rc.right - rc.left, rc.bottom - rc.top, NULL, NULL, hInstance, NULL);
	if (!hwnd) {
		return -1;
	}

	ShowWindow(hwnd, cmdShow);

	Renderer* renderer = new Vincent();

	bool result = renderer->Initialise(hInstance, hwnd);

	if (result == false) {
		return -1;
	}

	MSG msg = { 0 };
	while (msg.message != WM_QUIT) {
		if (PeekMessage(&msg, 0, 0, 0, PM_REMOVE)) { // peek retrieves a message for the game window
			TranslateMessage(&msg); // translate from virtual key(?) to character
			DispatchMessage(&msg); // pass the message to windows procedure callback

		}

		renderer->Update(0.0f); // update
		renderer->Render(); // draw

	}

	renderer->Shutdown();

	return static_cast<int>(msg.wParam);
}
