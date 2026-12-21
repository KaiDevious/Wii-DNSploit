#include <gccore.h>
#include <wiiuse/wpad.h>
#include <fat.h>
#include <stdio.h>
#include <stdlib.h>

static void *framebuffer;

static void video_start(void) {
    VIDEO_Init();
    GXRModeObj *mode = VIDEO_GetPreferredMode(NULL);
    framebuffer = MEM_K0_TO_K1(SYS_AllocateFramebuffer(mode));
    console_init(framebuffer, 20, 20, mode->fbWidth, mode->xfbHeight,
                 mode->fbWidth * VI_DISPLAY_PIX_SZ);
    VIDEO_Configure(mode);
    VIDEO_SetNextFramebuffer(framebuffer);
    VIDEO_SetBlack(FALSE);
    VIDEO_Flush();
    VIDEO_WaitVSync();
    if (mode->viTVMode & VI_NON_INTERLACE) {
        VIDEO_WaitVSync();
    }
}

int main(void) {
    video_start();
    WPAD_Init();

    printf("\x1b[2;0H");
    printf("Wii DNSploit - Homebrew foundation\n");
    printf("----------------------------------\n");
    printf("Build: development scaffold\n\n");

    bool sd_ready = fatInitDefault();
    printf("SD card: %s\n", sd_ready ? "mounted" : "not available");
    printf("Controller: Wii Remote input enabled\n\n");
    printf("Planned modules:\n");
    printf("  [1] Home Menu / layout switcher\n");
    printf("  [2] DevKit Menu  (A + 1 + 2 + DOWN + B)\n");
    printf("  [3] Kai's Mod Menu (A + 1 + 2 + UP + B)\n");
    printf("  [4] Themes and startup sound\n");
    printf("  [5] SD-first file manager / downloads\n");
    printf("  [6] Browser and emulator integrations\n\n");
    printf("Press HOME on the Wii Remote to exit.\n");

    for (;;) {
        WPAD_ScanPads();
        u32 pressed = WPAD_ButtonsDown(0);
        if (pressed & WPAD_BUTTON_HOME) {
            break;
        }
        VIDEO_WaitVSync();
    }

    if (sd_ready) {
        fatUnmount("sd");
    }
    return 0;
}
