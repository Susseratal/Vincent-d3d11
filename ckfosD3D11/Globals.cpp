#include "Globals.h"

HCURSOR cursors[4];

void SetCursorAtIndex(int index, HCURSOR newCursor) {
	cursors[index] = newCursor;
};

void SetMouseCursor(MouseCursor newCursor) {
	SetCursor(cursors[newCursor]);
};
