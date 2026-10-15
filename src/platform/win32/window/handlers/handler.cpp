#include "../window.hpp"
#include "ioilib/utils/print.hpp"

long long Win32Window::winProc(HWND__* handle, unsigned int msg,
    WPARAM param1, LPARAM param2) {
    auto window = (Win32Window*)GetWindowLongPtr(handle, GWLP_USERDATA);

    // a few messages (WM_NCCREATE, WM_GETMINMAXINFO...) come in before
    // WM_CREATE has told us which window this is.
    if (window == nullptr && msg != WM_CREATE) {
        return DefWindowProc(handle, msg, param1, param2);
    }

    switch (msg) {
    case WM_CREATE: {
        // collected here..
        auto parent = (Win32Window*)((LPCREATESTRUCT)param2)->lpCreateParams;
        // .. and then stored for later lookup
        SetWindowLongPtr(handle, GWLP_USERDATA, (LONG_PTR)parent);
        return 0;
    } break;
    case WM_MOVE: {
        return 0;
    } break;
    case WM_MOUSEMOVE: {
        window->handleMouseMove(param1, param2);
    } break;
    // Windows automatically sets the cursor back to something else and we have to set it again if we want to have a persisting cursor.
    // Bill Gates. Please. Give me the your cocaine stash. I need to know why you're like this. 
    case WM_SETCURSOR: {
        if (LOWORD(param2) == HTCLIENT) {
            SetCursor(window->mCursor);
            return TRUE;
        };
    } break;
    case WM_SIZE: {
        int width = LOWORD(param2);
        int height = HIWORD(param2);
        if (width != 0 && height != 0) {
            window->mWidth = width;
            window->mHeight = height;
        }
        return 0;
    };
    case WM_CLOSE: {
        // window->mShouldClose = true;
        DestroyWindow(handle);
        return 0;
    } break;
    case WM_DESTROY:
        PostQuitMessage(0);
    case WM_QUIT:
        window->mRunning = false;
        return 0;
    break;
    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
    case WM_MBUTTONDOWN:
    case WM_LBUTTONUP:
    case WM_RBUTTONUP:
    case WM_MBUTTONUP:
    {
        window->handleMouseButton(msg, param1, param2);
    } break;
    case WM_SYSKEYDOWN:
    case WM_KEYDOWN:
    case WM_SYSKEYUP:
    case WM_KEYUP: {
        window->handleKeyEvent(msg, param1, param2);
        return 0;
    } break;
    default:
        break;
    }
    return DefWindowProc(handle, msg, param1, param2);
}