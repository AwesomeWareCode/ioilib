#include "../window.hpp"

void Win32Window::handleKeyEvent(int msg, WPARAM param1, LPARAM param2) {
	if (!mKeyStateMap.contains(param1)) {
		mKeyStateMap.insert_or_assign(param1, 0);
	};
	WPARAM key = mKeyStateMap.at(param1);
	switch (msg) {
	case WM_KEYDOWN:
	case WM_SYSKEYDOWN:
		key |= BITWISE_BUTTON_DOWN;
		key |= BITWISE_BUTTON_PRESSED;
		break;
	case WM_KEYUP:
	case WM_SYSKEYUP:
		key |= BITWISE_BUTTON_RELEASED;
		break;
	}
	mKeyStateMap.insert_or_assign(param1, key);
}