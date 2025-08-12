#include "Vincent.h"
#include "Globals.h"

#pragma comment(lib, "d3dcompiler.lib")

wchar_t *convertCharArrayToLPCWSTR(const char* charArray) {
    wchar_t* wString=new wchar_t[4096];
    MultiByteToWideChar(CP_ACP, 0, charArray, -1, wString, 4096);
    return wString;
}

bool CompileShader(char* filePath, char* entryPoint, char* shaderModel, ID3DBlob** buffer) {
	DWORD shaderFlags = D3DCOMPILE_ENABLE_STRICTNESS;

#if defined(DEBUG) || defined(_DEBUG)
	shaderFlags |= D3DCOMPILE_DEBUG;
#endif

	ID3DBlob* errorBuffer = 0;
	HRESULT result;
	LPCWSTR strFilePath = convertCharArrayToLPCWSTR(filePath);

	result = D3DCompileFromFile(strFilePath, 0, 0, entryPoint, shaderModel, 0, 0, buffer, &errorBuffer);

	if (FAILED(result)) {
		if (errorBuffer != 0) {
			OutputDebugStringA((char*)errorBuffer->GetBufferPointer());
			errorBuffer->Release();
		}
		return false;
	}

	if (errorBuffer != 0) errorBuffer->Release();

	return true;
}

Vincent::Vincent() : solidColourVS(0), solidColourPS(0), inputLayout(0), vertexBuffer(0) {
	// Constructor
}

Vincent::~Vincent() {
	// Destructor
}

bool Vincent::LoadContent() {
	ID3DBlob* vsBuffer = 0;
	char fileName[30] = "BasicColour.fx";
	char vsEntryPoint[9] = "VS_Main";
	char vsTarget[8] = "vs_4_0";
	char psEntryPoint[9] = "PS_Main";
	char psTarget[8] = "ps_4_0";

	bool compileResult = CompileShader(fileName, vsEntryPoint, vsTarget, &vsBuffer);

	if (compileResult == false) {
		MessageBox(0, L"Error loading vertex shader", L"Compile error", MB_OK);
		return false;
	}

	HRESULT result;
	result = device->CreateVertexShader(vsBuffer->GetBufferPointer(), vsBuffer->GetBufferSize(), 0, &solidColourVS);
	if (FAILED(result)) {
		if (vsBuffer) {
			vsBuffer->Release();
		}
		return false;
	}

	D3D11_INPUT_ELEMENT_DESC solidColourLayout[] = {
		{"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0}
	};

	unsigned int totalLayoutElements = ARRAYSIZE(solidColourLayout);
	result = device->CreateInputLayout(solidColourLayout, totalLayoutElements, vsBuffer->GetBufferPointer(), vsBuffer->GetBufferSize(), &inputLayout);
	vsBuffer->Release();

	if (FAILED(result)) {
		return false;
	}

	ID3DBlob* psBuffer = 0;

	compileResult = CompileShader(fileName, psEntryPoint, psTarget, &psBuffer);

	if (compileResult == false) {
		MessageBox(0, L"Error loading pixel shader", L"Compile error", MB_OK);
		return false;
	}

	result = device->CreatePixelShader(psBuffer->GetBufferPointer(), psBuffer->GetBufferSize(), 0, &solidColourPS);
	psBuffer->Release();

	if (FAILED(result)) {
		return false;
	}

	VertexPos vertices[] = {
		Float3(0.5f, 0.5f, 0.5f),
		Float3(0.5f, -0.5f, 0.5f),
		Float3(-0.5f, -0.5f, 0.5f)
	};

	D3D11_BUFFER_DESC vertexDesc;
	ZeroMemory(&vertexDesc, sizeof(vertexDesc));
	vertexDesc.Usage = D3D11_USAGE_DEFAULT;
	vertexDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	vertexDesc.ByteWidth = sizeof(VertexPos) * 3;

	D3D11_SUBRESOURCE_DATA resourceData;
	ZeroMemory(&resourceData, sizeof(resourceData));
	resourceData.pSysMem = vertices;
	result = device->CreateBuffer(&vertexDesc, &resourceData, &vertexBuffer);

	if (FAILED(result)) return false;

	/* init kb+m input */

	HRESULT hr = DirectInput8Create(hInstance, DIRECTINPUT_VERSION, IID_IDirectInput8, (void**)&inputHandle, 0);
	if FAILED(hr) { MessageBox(hwnd, L"Direct Input Create Failed;", L"ERROR", MB_OK); } 

	hr = inputHandle->CreateDevice(GUID_SysKeyboard, &keyboardHandle, 0);
	if FAILED(hr) { MessageBox(hwnd, L"Create Device Failed", L"ERROR", MB_OK); }

	hr = keyboardHandle->SetDataFormat(&c_dfDIKeyboard);
	if FAILED(hr) { MessageBox(hwnd, L"Set Data Format Failed", L"ERROR", MB_OK); }

	hr = keyboardHandle->SetCooperativeLevel(hwnd, DISCL_FOREGROUND | DISCL_NONEXCLUSIVE);
	if FAILED(hr) { MessageBox(hwnd, L"Set Cooperative Level Failed", L"ERROR", MB_OK); }

	hr = keyboardHandle->Acquire();
	if FAILED(hr) { MessageBox(hwnd, L"Keyboard Handle Acquisition Failed", L"ERROR", MB_OK); }

	return true;
}

void Vincent::UnloadContent() {
	if (solidColourVS) solidColourVS->Release();
	if (solidColourPS) solidColourPS->Release();
	if (inputLayout) inputLayout->Release();
	if (vertexBuffer) vertexBuffer->Release();

	solidColourVS = 0;
	solidColourPS = 0;
	inputLayout = 0;
	vertexBuffer = 0;
}

void Vincent::Update(float deltaTime) {
}

void Vincent::Render() {
	if (context == 0) {
		return;
	}

	float clearColour[4] = { 0.3f, 0.3f, 0.3f, 1.0f };
	context->ClearRenderTargetView(backBufferTarget, clearColour);

	unsigned int stride = sizeof(VertexPos);
	unsigned int offset = 0;

	context->IASetInputLayout(inputLayout);
	context->IASetVertexBuffers(0, 1, &vertexBuffer, &stride, &offset);
	context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	context->VSSetShader(solidColourVS, 0, 0);
	context->PSSetShader(solidColourPS, 0, 0);
	context->Draw(3, 0);

	swapChain->Present(0, 0);
}
