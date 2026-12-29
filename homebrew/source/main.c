#include <gccore.h>
#include <wiiuse/wpad.h>
#include <fat.h>
#include <sdcard/wiisd_io.h>
#include <stdio.h>
#include <string.h>
#include "storage_inspect.h"
#include "fat32_format.h"

static void *framebuffer;
static bool sd_ready;
static char formatter_report[768];
static Fat32FormatPlan pending_sd_plan;

typedef enum {
    SCREEN_HOME,
    SCREEN_DEVKIT,
    SCREEN_KAI,
    SCREEN_DETAIL
} Screen;

typedef enum {
    DETAIL_NONE,
    DETAIL_FORMAT_PREVIEW,
    DETAIL_FORMAT_CONFIRM
} DetailAction;

static Screen screen = SCREEN_HOME;
static DetailAction detail_action = DETAIL_NONE;
static int selection = 0;
static int detail_return_selection = 0;
static Screen detail_return_screen = SCREEN_HOME;
static const char *detail_title = "";
static const char *detail_text = "";

static const char *home_items[] = {
    "System diagnostics",
    "SD card status",
    "Theme preview",
    "About Wii DNSploit",
    "DNSA FAT32 Formatter (SD / USB)"
};
static const int home_count = sizeof(home_items) / sizeof(home_items[0]);

static const char *devkit_items[] = {
    "System information",
    "Storage status",
    "Network status",
    "Back"
};
static const int devkit_count = sizeof(devkit_items) / sizeof(devkit_items[0]);

static const char *kai_items[] = {
    "Mod profiles",
    "Plugin manager",
    "Restore settings",
    "Back"
};
static const int kai_count = sizeof(kai_items) / sizeof(kai_items[0]);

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

static void clear_screen(void) {
    printf("\x1b[2J\x1b[H");
}

static void show_detail(const char *title, const char *text) {
    detail_return_screen = screen;
    detail_return_selection = selection;
    screen = SCREEN_DETAIL;
    detail_action = DETAIL_NONE;
    detail_title = title;
    detail_text = text;
    clear_screen();
    printf("Wii DNSploit - %s\n", detail_title);
    printf("----------------------------------\n\n");
    printf("%s\n\n", detail_text);
    printf("Press B to return. HOME exits.\n");
}

static void show_format_preview(void) {
    char inspection[256];
    detail_return_screen = screen;
    detail_return_selection = selection;
    screen = SCREEN_DETAIL;

    if (fat32_inspect_sd(&pending_sd_plan, inspection, sizeof(inspection))) {
        snprintf(formatter_report, sizeof(formatter_report),
            "%s\n\nWARNING: FORMATTING ERASES ALL FILES ON THIS SD PARTITION.\n"
            "The formatter preserves the existing one-partition MBR layout.\n"
            "The FAT32 engine is implemented, but destructive writes are LOCKED until read-only SD detection and target selection are hardware-tested.\n"
            "USB formatting is disabled until safe device identification is available.\n\n"
            "Press A to continue to the final erase confirmation. Press B to cancel.",
            inspection);
        detail_action = DETAIL_FORMAT_PREVIEW;
    } else {
        snprintf(formatter_report, sizeof(formatter_report),
            "SD formatting is unavailable.\n\n%s\n\n"
            "Only one ordinary MBR primary partition is supported. GPT, multiple partitions, "
            "extended partitions, and unclear device bounds are refused.\n"
            "USB formatting remains disabled pending safe device identification.",
            inspection);
        detail_action = DETAIL_NONE;
    }

    detail_title = "DNSA FAT32 Formatter - SD";
    detail_text = formatter_report;
    clear_screen();
    printf("Wii DNSploit - %s\n", detail_title);
    printf("----------------------------------\n\n%s\n", detail_text);
}

static void show_format_confirmation(void) {
    snprintf(formatter_report, sizeof(formatter_report),
        "FINAL DESTRUCTIVE CONFIRMATION\n\n"
        "TARGET: Wii SD card\n"
        "PARTITION: %lu MiB, starting at LBA %lu\n"
        "FILESYSTEM: FAT32 (32 KiB clusters)\n"
        "PARTITION TABLE: existing single MBR partition\n\n"
        "EVERY FILE ON THIS PARTITION WILL BE LOST.\n"
        "Do not remove the card or power off during formatting.\n\n"
        "Press Wii Remote 1 to ERASE AND FORMAT.\n"
        "Press B to cancel.",
        (unsigned long)(pending_sd_plan.partition_sectors / 2048u),
        (unsigned long)pending_sd_plan.partition_start);
    detail_action = DETAIL_FORMAT_CONFIRM;
    detail_title = "DNSA - FINAL CONFIRMATION";
    detail_text = formatter_report;
    clear_screen();
    printf("Wii DNSploit - %s\n", detail_title);
    printf("----------------------------------\n\n%s\n", detail_text);
}

static void execute_sd_format(void) {
    char result[256];
    detail_action = DETAIL_NONE;
    clear_screen();
    printf("Wii DNSploit - DNSA FAT32 Formatter\n");
    printf("----------------------------------\n\n");
    printf("Formatting the selected SD partition...\n");
    printf("Do not power off or remove the card.\n");
    VIDEO_WaitVSync();

    if (fat32_format_sd(&pending_sd_plan, result, sizeof(result))) {
        sd_ready = fatMountSimple("sd", &__io_wiisd);
        snprintf(formatter_report, sizeof(formatter_report),
                 "SUCCESS\n\n%s\n\nThe SD card passed the formatter's FAT32 remount check.",
                 result);
    } else {
        snprintf(formatter_report, sizeof(formatter_report),
                 "FORMAT DID NOT COMPLETE\n\n%s\n\n"
                 "Do not remove the card until the Wii has stopped accessing it. "
                 "A failed format may leave the filesystem unusable.",
                 result);
        sd_ready = false;
    }
    detail_title = "DNSA Format Result";
    detail_text = formatter_report;
    clear_screen();
    printf("Wii DNSploit - %s\n", detail_title);
    printf("----------------------------------\n\n%s\n\n", detail_text);
    printf("Press B to return. HOME exits.\n");
}

static void draw_menu(const char *title, const char **items, int count) {
    clear_screen();
    printf("Wii DNSploit - %s\n", title);
    printf("----------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%s %s\n", i == selection ? ">" : " ", items[i]);
    }
    printf("\nA: Select   UP/DOWN: Move   B: Back\n");
    printf("HOME: Exit\n");
}

static void draw_current(void) {
    switch (screen) {
        case SCREEN_HOME:
            draw_menu("Main Menu", home_items, home_count);
            printf("\nDevKit shortcut: A + 1 + 2 + DOWN + B\n");
            printf("Kai's Mod Menu: A + 1 + 2 + UP + B\n");
            printf("SD card: %s\n", sd_ready ? "mounted" : "not mounted");
            break;
        case SCREEN_DEVKIT:
            draw_menu("DevKit Menu", devkit_items, devkit_count);
            printf("\nDiagnostics interface preview.\n");
            break;
        case SCREEN_KAI:
            draw_menu("Kai's Mod Menu", kai_items, kai_count);
            printf("\nMod management interface preview.\n");
            break;
        case SCREEN_DETAIL:
            clear_screen();
            printf("Wii DNSploit - %s\n", detail_title);
            printf("----------------------------------\n\n%s\n\n", detail_text);
            printf("Press B to return. HOME exits.\n");
            break;
    }
}

static void enter_selection(void) {
    if (screen == SCREEN_HOME) {
        switch (selection) {
            case 0:
                show_detail("System diagnostics",
                    "Wii DNSploit homebrew foundation is running.\n"
                    "Controller input: active.\n"
                    "This build does not modify system titles or NAND.");
                break;
            case 1:
                show_detail("SD card status",
                    sd_ready ? "The SD card mounted successfully." :
                               "No FAT filesystem is currently mounted.\n"
                               "The DNSA formatter can inspect supported MBR layouts.");
                break;
            case 2:
                show_detail("Theme preview",
                    "Theme switching is planned but not implemented yet.\n"
                    "The current build uses the standard text interface.");
                break;
            case 3:
                show_detail("About",
                    "Wii DNSploit - homebrew foundation.\n"
                    "This is an early development build, not an exploit installer.");
                break;
            case 4:
                show_format_preview();
                break;
        }
    } else if (screen == SCREEN_DEVKIT) {
        switch (selection) {
            case 0:
                show_detail("System information",
                    "System diagnostics are a placeholder in this build.\n"
                    "No firmware or hardware modifications are performed.");
                break;
            case 1:
                show_detail("Storage status",
                    sd_ready ? "SD: mounted." : "SD: not mounted.");
                break;
            case 2:
                show_detail("Network status",
                    "Network diagnostics are not implemented yet.\n"
                    "No network requests are made by this menu.");
                break;
            case 3:
                screen = SCREEN_HOME;
                selection = 0;
                draw_current();
                break;
        }
    } else if (screen == SCREEN_KAI) {
        switch (selection) {
            case 0:
                show_detail("Mod profiles",
                    "Per-game mod profiles are planned.\n"
                    "No mods are loaded or applied by this build.");
                break;
            case 1:
                show_detail("Plugin manager",
                    "Plugin loading is not implemented.\n"
                    "This build does not execute downloaded files.");
                break;
            case 2:
                show_detail("Restore settings",
                    "No settings have been changed by this build.\n"
                    "A recovery workflow will be added before any write features.");
                break;
            case 3:
                screen = SCREEN_HOME;
                selection = 0;
                draw_current();
                break;
        }
    }
}

int main(void) {
    video_start();
    WPAD_Init();
    sd_ready = fatMountSimple("sd", &__io_wiisd);
    draw_current();

    const u32 common = WPAD_BUTTON_A | WPAD_BUTTON_B |
                       WPAD_BUTTON_1 | WPAD_BUTTON_2;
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
                screen = SCREEN_DEVKIT;
                selection = 0;
                draw_current();
            }
        } else if ((held & kai_chord) == kai_chord) {
            if (!chord_latched) {
                chord_latched = true;
                screen = SCREEN_KAI;
                selection = 0;
                draw_current();
            }
        } else if (chord_latched) {
            chord_latched = false;
        }

        if (!chord_latched && screen != SCREEN_DETAIL) {
            int count = screen == SCREEN_HOME ? home_count :
                        screen == SCREEN_DEVKIT ? devkit_count : kai_count;
            if (pressed & WPAD_BUTTON_UP) {
                selection = (selection + count - 1) % count;
                draw_current();
            } else if (pressed & WPAD_BUTTON_DOWN) {
                selection = (selection + 1) % count;
                draw_current();
            } else if (pressed & WPAD_BUTTON_A) {
                enter_selection();
            } else if ((pressed & WPAD_BUTTON_B) && screen != SCREEN_HOME) {
                screen = SCREEN_HOME;
                selection = 0;
                draw_current();
            }
        } else if (screen == SCREEN_DETAIL) {
            if (pressed & WPAD_BUTTON_B) {
                screen = detail_return_screen;
                selection = detail_return_selection;
                detail_action = DETAIL_NONE;
                draw_current();
            } else if (detail_action == DETAIL_FORMAT_PREVIEW &&
                       (pressed & WPAD_BUTTON_A)) {
                show_format_confirmation();
            } else if (detail_action == DETAIL_FORMAT_CONFIRM &&
                       (pressed & WPAD_BUTTON_1)) {
                execute_sd_format();
            }
        }

        VIDEO_WaitVSync();
    }

    if (sd_ready) fatUnmount("sd");
    return 0;
}
