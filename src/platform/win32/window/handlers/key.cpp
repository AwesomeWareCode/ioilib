#include "../window.hpp"
#include "ioilib/utils/print.hpp"

void Win32Window::handleKeyEvent(int msg, WPARAM param1, LPARAM param2) {
	// We have do some extra mapping first to distinquish left/right shift, etc.
	UINT scancode = (param2 & 0x00ff0000) >> 16;
	int extended = (param2 & 0x01000000) != 0;
	param1 = MapVirtualKey(scancode, MAPVK_VSC_TO_VK_EX);

	if (!keyStateMap.contains(param1)) {
		keyStateMap.insert_or_assign(param1, 0);
	};
	WPARAM key = keyStateMap.at(param1);
	switch (msg) {
	case WM_KEYDOWN:
	case WM_SYSKEYDOWN:
		key |= BITWISE_BUTTON_DOWN;
		// auto-repeat isn't a new press.
		if (!(param2 & (1 << 30))) {
			key |= BITWISE_BUTTON_PRESSED;
		}
		break;
	case WM_KEYUP:
	case WM_SYSKEYUP:
		key = BITWISE_BUTTON_RELEASED;
		break;
	}
	keyStateMap.insert_or_assign(param1, key);
}