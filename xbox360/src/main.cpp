// NineSols360 Xbox 360 bring-up diagnostic.
// This remains a display/input smoke test, NOT a playable Nine Sols port.
#include <cstdint>

#include "xsdk/gpu.h"
#include "xsdk/kernel.h"
#include "xsdk/log.h"
#include "xsdk/present.h"
#include "xsdk/splash.h"

namespace {
constexpr uint32_t kBufferCount = 2;
constexpr uint32_t kSwapInterval = 1;
constexpr uint32_t kBeginTimeoutMs = 5000;
constexpr uint32_t kSplashMs = 1500;

uint32_t color_from_controller(const INPUT_GAMEPAD &pad) {
    const uint32_t dim = 255u - pad.left_trigger;
    const uint32_t red = (static_cast<uint32_t>(static_cast<int32_t>(pad.thumb_lx) + 32768) >> 8);
    const uint32_t green = (static_cast<uint32_t>(static_cast<int32_t>(pad.thumb_ry) + 32768) >> 8);
    const uint32_t blue = pad.right_trigger;
    return 0xFF000000u | ((red * dim / 255u) << 16) | ((green * dim / 255u) << 8) |
           (blue * dim / 255u);
}
}  // namespace

int main() {
    xsdk_log_write("NineSols360 diagnostic: move sticks/triggers to change screen color; press Back to exit");
    const NTSTATUS splash = xsdk_splash_show(kSplashMs);
    if (!NT_SUCCESS(splash))
        xsdk_log_write("xsdk_splash_show failed: 0x%08X", static_cast<unsigned>(splash));

    NTSTATUS status = xsdk_gpu_open();
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("xsdk_gpu_open failed: 0x%08X", static_cast<unsigned>(status));
        return 1;
    }

    uint32_t width = 0;
    uint32_t height = 0;
    status = xsdk_present_open(XSDK_DISPLAY_720P, kBufferCount, kSwapInterval, &width, &height);
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("xsdk_present_open failed: 0x%08X", static_cast<unsigned>(status));
        const NTSTATUS close_status = xsdk_gpu_close();
        if (!NT_SUCCESS(close_status))
            xsdk_log_write("xsdk_gpu_close failed: 0x%08X", static_cast<unsigned>(close_status));
        return 2;
    }
    xsdk_log_write("Display opened: %u x %u; title stays active until Back or Guide/Home",
                   static_cast<unsigned>(width), static_cast<unsigned>(height));

    bool input_error_logged = false;
    for (;;) {
        INPUT_STATE input = {};
        const uint32_t input_status = XamInputGetState(0, 0, &input);
        if (input_status != ERROR_SUCCESS) {
            if (!input_error_logged)
                xsdk_log_write("XamInputGetState returned 0x%08X; waiting for controller input",
                               static_cast<unsigned>(input_status));
            input_error_logged = true;
            input = {};
        } else {
            input_error_logged = false;
        }

        if ((input.gamepad.buttons & INPUT_GAMEPAD_BACK) != 0)
            break;

        uint32_t address = 0;
        status = xsdk_present_begin(&address, kBeginTimeoutMs);
        if (!NT_SUCCESS(status)) {
            xsdk_log_write("xsdk_present_begin failed: 0x%08X; leaving diagnostic title",
                           static_cast<unsigned>(status));
            break;
        }
        xsdk_gpu_resolve(address, width, height, color_from_controller(input.gamepad));
        xsdk_present_end();
    }

    xsdk_present_close();
    status = xsdk_gpu_close();
    if (!NT_SUCCESS(status))
        xsdk_log_write("xsdk_gpu_close failed: 0x%08X", static_cast<unsigned>(status));
    xsdk_log_write("Diagnostic title exited cleanly");
    return 0;
}
