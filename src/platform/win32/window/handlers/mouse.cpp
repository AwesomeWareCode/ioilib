#include "../window.hpp"
#include "ioilib/utils/print.hpp"

void Win32Window::handleMouseMove(WPARAM param1, LPARAM param2) {
    mMousePos.x = GET_X_LPARAM(param2);
    mMousePos.y = GET_Y_LPARAM(param2);
}

void Win32Window::handleMouseButton(int msg, WPARAM param1, LPARAM param2) {
    // keep getting mouse events while a button is held, even once the cursor
    // leaves the window, so drags work like they do elsewhere.
    switch (msg) {
    case WM_LBUTTONDOWN:
    case WM_MBUTTONDOWN:
    case WM_RBUTTONDOWN:
        SetCapture(mHWND);
        break;
    default:
        if (!(param1 & (MK_LBUTTON | MK_MBUTTON | MK_RBUTTON))) {
            ReleaseCapture();
        }
        break;
    }
    handleMouseMove(param1, param2);

    switch (msg) {
    case WM_LBUTTONDOWN: 
        mouseButtonMap[(int)MouseButton::Left] =
            BITWISE_BUTTON_PRESSED | BITWISE_BUTTON_DOWN;
    break;
    case WM_MBUTTONDOWN:
        mouseButtonMap[(int)MouseButton::Middle] =
            BITWISE_BUTTON_PRESSED | BITWISE_BUTTON_DOWN;
    break;
    case WM_RBUTTONDOWN:
        mouseButtonMap[(int)MouseButton::Right] =
            BITWISE_BUTTON_PRESSED | BITWISE_BUTTON_DOWN;
    break;
    case WM_LBUTTONUP:
        mouseButtonMap[(int)MouseButton::Left] = BITWISE_BUTTON_RELEASED;
    break;
    case WM_MBUTTONUP:
        mouseButtonMap[(int)MouseButton::Middle] = BITWISE_BUTTON_RELEASED;
    break;
    case WM_RBUTTONUP:
        mouseButtonMap[(int)MouseButton::Right] = BITWISE_BUTTON_RELEASED;
    break;
    }
}

// use raw input to get the mouse delta
void Win32Window::handleRawInput(WPARAM param1, LPARAM param2) {
    HRAWINPUT ri = reinterpret_cast<HRAWINPUT>(param2);
    UINT size = 0;

    if (GetRawInputData(ri, RID_INPUT, NULL, &size, sizeof(RAWINPUTHEADER)) == (UINT)-1) {
        this->panicWinError(__FILE__, __LINE__);
    };

    int64_t mx, my;

    if ((INT)size > this->mRawInputSize) {
        if (this->mRawInput != nullptr) {
            free(this->mRawInput);
        }
        this->mRawInput = (RAWINPUT*)malloc(size);
        this->mRawInputSize = size;
    }

    if (GetRawInputData(ri, RID_INPUT, this->mRawInput, &size, sizeof(RAWINPUTHEADER)) == (UINT)-1) {
        this->panicWinError(__FILE__, __LINE__);
    };

    auto input = this->mRawInput;

    switch (input->header.dwType) {
    case (int)RIM_TYPEMOUSE: {
        auto mouse = input->data.mouse;

        auto flags = mouse.usFlags;
        int64_t dx, dy = 0;

        if (!(flags & MOUSE_MOVE_ABSOLUTE)) {
            Vec2 virtualPos(0, 0);
            long virtualWidth, virtualHeight = 0;

            if (flags & MOUSE_VIRTUAL_DESKTOP) {
                virtualPos.x += GetSystemMetrics(SM_XVIRTUALSCREEN);
                virtualPos.y += GetSystemMetrics(SM_YVIRTUALSCREEN);
                virtualWidth = GetSystemMetrics(SM_CXVIRTUALSCREEN);
                virtualHeight = GetSystemMetrics(SM_CYVIRTUALSCREEN);
            }
            else {
                virtualWidth = GetSystemMetrics(SM_CXSCREEN);
                virtualHeight = GetSystemMetrics(SM_CYSCREEN);
            }

            dx = ((mouse.lLastX * virtualWidth) / 65536) + virtualPos.x;
            dy = ((mouse.lLastY * virtualHeight) / 65536) + virtualPos.y;
            mMouseDelta.x = mMousePos.x - dx;
            mMouseDelta.x = mMousePos.y - dy;
        }
        else {
            mMouseDelta.x = mouse.lLastX;
            mMouseDelta.x = mouse.lLastY;
        }
    } break;
    default:
        break;
    }

}