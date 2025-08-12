#pragma once

#define DIRECTINPUT_VERSION 0x0800

/* DISREGARD: I HAVE JUST LEARNED ABOUT PRAGMA MESSAGE
#define VAR 0
#ifndef VAR
#pragma message(__FILE__": VAR unset")
#endif
*/

#include <iostream>
#include <d3d11.h>
#include <d2d1.h>
#include <d3dcommon.h>
#include <InitGuid.h>
#include <dinput.h>
#include <DirectXMath.h>
#include <DirectXCollision.h>
#include <DirectXPackedVector.h>
#include <d3dcompiler.h>
#include <windows.h>

class Renderer {
public:
	Renderer();
	virtual ~Renderer();

	bool Initialise(HINSTANCE newhInstance, HWND newhwnd);
	void Shutdown();

	virtual bool LoadContent();
	virtual void UnloadContent();

	virtual void Update(float deltaTime) = 0;
	virtual void Render() = 0;

protected:
	HINSTANCE hInstance;
	HWND hwnd;

	D3D_DRIVER_TYPE driverType;
	D3D_FEATURE_LEVEL featureLevel;

	ID3D11Device* device;
	ID3D11DeviceContext* context;
	IDXGISwapChain* swapChain;
	ID3D11RenderTargetView* backBufferTarget;
};

