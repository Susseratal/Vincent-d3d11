#include "Renderer.h"

Renderer::Renderer() : driverType(D3D_DRIVER_TYPE_NULL), featureLevel(D3D_FEATURE_LEVEL_11_0), device(0), context(0), swapChain(0), backBufferTarget(0) {
	// asdf
}

Renderer::~Renderer() {
	Shutdown();
}

bool Renderer::LoadContent() {
	// override with specifics here
	return true;
}

void Renderer::UnloadContent() {
	// override with specifics here
}

void Renderer::Shutdown() {
	UnloadContent();

	if (backBufferTarget) backBufferTarget->Release();
	if (swapChain) swapChain->Release();
	if (context) context->Release();
	if (device) device->Release();
	device = 0;
	context = 0;
	swapChain = 0;
	backBufferTarget = 0;
}

bool Renderer::Initialise(HINSTANCE new_hInstance, HWND new_hwnd) {
	hInstance = new_hInstance;
	hwnd = new_hwnd;

	RECT dimensions;
	GetClientRect(new_hwnd, &dimensions);

	unsigned int width = dimensions.right - dimensions.left;
	unsigned int height = dimensions.bottom - dimensions.top;

	D3D_DRIVER_TYPE driverTypes[] = {
		D3D_DRIVER_TYPE_HARDWARE, D3D_DRIVER_TYPE_WARP, D3D_DRIVER_TYPE_SOFTWARE
	};

	unsigned int totalDriverTypes = ARRAYSIZE(driverTypes);

	D3D_FEATURE_LEVEL featureLevels[] = {
		D3D_FEATURE_LEVEL_11_0,
		D3D_FEATURE_LEVEL_10_1,
		D3D_FEATURE_LEVEL_10_0
	};

	unsigned int totalFeatureLevels = ARRAYSIZE(featureLevels);

	DXGI_SWAP_CHAIN_DESC swapChainDescription;
	ZeroMemory(&swapChainDescription, sizeof(swapChainDescription));
	swapChainDescription.BufferCount = 1; // increase to multi-buffer graphics?
	swapChainDescription.BufferDesc.Width = width;
	swapChainDescription.BufferDesc.Height = height;
	swapChainDescription.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	swapChainDescription.BufferDesc.RefreshRate.Numerator = 60;
	swapChainDescription.BufferDesc.RefreshRate.Denominator = 1;
	swapChainDescription.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	swapChainDescription.OutputWindow = hwnd;
	swapChainDescription.Windowed = true;
	swapChainDescription.SampleDesc.Count = 1;
	swapChainDescription.SampleDesc.Quality = 0;

	unsigned int creationFlags = 0;

	#ifdef _DEBUG
		creationFlags |= D3D11_CREATE_DEVICE_DEBUG;
	#endif

	HRESULT result;
	unsigned int driver = 0;
	for (driver = 0; driver < totalDriverTypes; ++driver) {
		result = D3D11CreateDeviceAndSwapChain(0, driverTypes[driver], 0, creationFlags, featureLevels, totalFeatureLevels, 
			D3D11_SDK_VERSION, &swapChainDescription, &swapChain, &device, &featureLevel, &context);

		if (SUCCEEDED(result)) {
			driverType = driverTypes[driver];
			break;
		}
	}

	if (FAILED(result)) {
		std::cout << "Failed to create the Direct3D device\n";
		return false;
	}

	ID3D11Texture2D* backBufferTexture;
	result = swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (LPVOID*)&backBufferTexture);

	if (FAILED(result)) {
		std::cout << "Failed to get the swap chain back buffer\n";
		return false;
	}

	result = device->CreateRenderTargetView(backBufferTexture, 0, &backBufferTarget);
	if (backBufferTexture) {
		backBufferTexture->Release();
	}

	if (FAILED(result)) {
		std::cout << "Failed to create the render target view\n";
		return false;
	}

	context->OMSetRenderTargets(1, &backBufferTarget, 0);

	// Creating the viewport

	D3D11_VIEWPORT viewport;
	viewport.Width = static_cast<float>(width);
	viewport.Height = static_cast<float>(height);
	viewport.MinDepth = 0.0f;
	viewport.MaxDepth = 1.0f;
	viewport.TopLeftX = 0.0f;
	viewport.TopLeftY = 0.0f;

	context->RSSetViewports(1, &viewport);

	return LoadContent();
}
