#include <gccore.h>
#include <wiiuse/wpad.h>
#include <fat.h>
#include <stdio.h>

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
    if (mode->viTVMode & VI_NON_INTERLACE) VIDEO_WaitVSync();
}

static void show_home(void) {
    printf("\x1b[2;0H");
    printf("Wii DNSploit - Homebrew foundation\n");
    printf("----------------------------------\n");
    printf("Development scaffold - not a finished menu.\n\n");
    printf("Planned modules:\n");
    printf("  Main Menu / menu switcher\n");
    printf("  DevKit Menu: A + 1 + 2 + DOWN + B\n");
    printf("  Kai's Mod Menu: A + 1 + 2 + UP + B\n");
    printf("  Themes / startup sound / SD downloads\n");
    printf("  Browser / emulators / diagnostics\n\n");
    printf("Hold the requested chord to preview a menu screen.\n");
    printf("Press HOME to exit.\n");
}

int main(void) {
    video_start();
    WPAD_Init();

    bool sd_ready = fatInitDefault();
    show_home();
    printf("\nSD card: %s\n", sd_ready ? "mounted" : "not available");

    const u32 common = WPAD_BUTTON_A | WPAD_BUTTON_B |
                       WPAD_BUTTON_ONE | WPAD_BUTTON_TWO;
    const u32 devkit_chord = common | WPAD_BUTTON_DOWN;
    const u32 kai_chord = common | WPAD_BUTTON_UP;
    bool chord_latched = false;

    for (;;) {
        WPAD_ScanPads();
        u32 held = WPAD_ButtonsHeld(0);
        u32 pressed = WPAD_ButtonsDown(0);

        if (pressed & WPAD_BUTTON_HOME) break;

        if ((held & devkit_chord) == devkit_chord) {
            if (!chord_latched) {
                chord_latched = true;
                printf("\x1b[2;0H");
                printf("Wii DNSploit - DevKit Menu preview\n");
                printf("-----------------------------------\n");
                printf("Shortcut recognized.\n\n");
                printf("Planned diagnostics:\n");
                printf("  System / build information\n");
                printf("  SD and network status\n");
                printf("  Logs and test tools\n");
                printf("  Safe configuration / recovery\n\n");
                printf("This is a preview, not a real DevKit environment.\n");
                printf("Release buttons to return. HOME exits.\n");
            }
        } else if ((held & kai_chord) == kai_chord) {
            if (!chord_latched) {
                chord_latched = true;
                printf("\x1b[2;0H");
                printf("Kai's Mod Menu - preview\n");
                printf("-------------------------\n");
                printf("Shortcut recognized.\n\n");
                printf("Planned mod manager:\n");
                printf("  Per-game mod profiles\n");
                printf("  Enable / disable plugins\n");
                printf("  Compatibility information\n");
                printf("  Restore original settings\n\n");
                printf("This is a preview, not a working mod loader.\n");
                printf("Release buttons to return. HOME exits.\n");
            }
        } else if (chord_latched) {
            chord_latched = false;
            show_home();
            printf("\nSD card: %s\n", sd_ready ? "mounted" : "not available");
        }
        VIDEO_WaitVSync();
    }

    if (sd_ready) fatUnmount("sd");
    return 0;
}
