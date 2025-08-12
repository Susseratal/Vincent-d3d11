#pragma once
#include "Renderer.h"

class Vincent : public Renderer {
public: // public methods
	Vincent();
	virtual ~Vincent();

	bool LoadContent();
	void UnloadContent();

	void Update(float deltaTime);
	void Render();

public: // public variables
	LPDIRECTINPUT8 inputHandle;
	LPDIRECTINPUTDEVICE8 keyboardHandle;

private: // private variables
	ID3D11VertexShader* solidColourVS;
	ID3D11PixelShader* solidColourPS;

	ID3D11InputLayout* inputLayout;
	ID3D11Buffer* vertexBuffer;
};

