#pragma once
#include <Windows.h>

struct Float3 {
	float X;
	float Y;
	float Z;
};

struct Float4 {
	float X;
	float Y;
	float Z;
	float A;
};

struct VertexPos {
	Float3 pos;
};

enum MouseCursor { 
	MC_POINTER = 0,
	MC_OPENGRAB,
	MC_CLOSEDGRAB,
	MC_FUCKYOU
};

void SetCursorAtIndex(int index, HCURSOR newCursor);

void SetMouseCursor(MouseCursor newCursor);
