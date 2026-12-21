#include "storage_inspect.h"

#include <gccore.h>
#include <stdio.h>
#include <string.h>
#include <ogc/disc_io.h>
#include <ogc/usbstorage.h>
#include <sdcard/wiisd_io.h>

#define MBR_TABLE_OFFSET 446
#define MBR_ENTRY_SIZE 16
#define MBR_SIGNATURE_OFFSET 510
#define MBR_SIGNATURE_0 0x55
#define MBR_SIGNATURE_1 0xAA

static unsigned int read_le32(const u8 *p) {
    return (unsigned int)p[0] |
           ((unsigned int)p[1] << 8) |
           ((unsigned int)p[2] << 16) |
           ((unsigned int)p[3] << 24);
}

static void inspect_sector0(bool detected, bool read_ok, const u8 *sector,
                            StorageInspection *out) {
    unsigned int i;
    memset(out, 0, sizeof(*out));
    out->detected = detected;

    if (!detected) {
        snprintf(out->summary, sizeof(out->summary), "Device not detected.");
        return;
    }
    if (!read_ok) {
        snprintf(out->summary, sizeof(out->summary),
                 "Device detected, but sector 0 could not be read.");
        return;
    }

    out->mbr_signature = sector[MBR_SIGNATURE_OFFSET] == MBR_SIGNATURE_0 &&
                         sector[MBR_SIGNATURE_OFFSET + 1] == MBR_SIGNATURE_1;
    if (!out->mbr_signature) {
        snprintf(out->summary, sizeof(out->summary),
                 "Sector 0 has no valid MBR signature. Layout not classified.");
        return;
    }

    for (i = 0; i < 4; ++i) {
        const u8 *entry = sector + MBR_TABLE_OFFSET + i * MBR_ENTRY_SIZE;
        unsigned int type = entry[4];
        unsigned int start = read_le32(entry + 8);
        unsigned int count = read_le32(entry + 12);

        if (type == 0 || count == 0)
            continue;

        if (type == 0xEE) {
            out->gpt_protective = true;
            continue;
        }
        if (type == 0x05 || type == 0x0F || type == 0x85) {
            out->unsupported_extended = true;
            continue;
        }
        if (start == 0 || start > 0xFFFFFFFFu - count) {
            out->unsupported_extended = true;
            continue;
        }

        if (out->partition_count == 0) {
            out->first_partition_type = type;
            out->first_partition_start = start;
            out->first_partition_sectors = count;
        }
        out->partition_count++;
    }

    if (out->gpt_protective) {
        snprintf(out->summary, sizeof(out->summary),
                 "GPT protective MBR found. GPT layout is not parsed; formatter must refuse this device.");
    } else if (out->unsupported_extended) {
        snprintf(out->summary, sizeof(out->summary),
                 "Extended or invalid partition layout found. Inspection is incomplete; formatter must refuse this device.");
    } else if (out->partition_count == 0) {
        snprintf(out->summary, sizeof(out->summary),
                 "Valid MBR signature, but no primary partitions found. Possible superfloppy or unpartitioned media; not classified.");
    } else {
        snprintf(out->summary, sizeof(out->summary),
                 "%u primary partition(s). First: type 0x%02X, start LBA %u, length %u sectors. Read-only metadata only.",
                 out->partition_count, out->first_partition_type,
                 out->first_partition_start, out->first_partition_sectors);
    }
}

void storage_inspect_sd(bool already_mounted, StorageInspection *out) {
    u8 sector[512] ATTRIBUTE_ALIGN(32);
    bool detected = already_mounted;
    bool read_ok = false;

    if (detected && __io_wiisd.readSectors)
        read_ok = __io_wiisd.readSectors(0, 1, sector);

    inspect_sector0(detected, read_ok, sector, out);
}

void storage_inspect_usb(StorageInspection *out) {
    u8 sector[512] ATTRIBUTE_ALIGN(32);
    bool started = false;
    bool detected = false;
    bool read_ok = false;

    if (__io_usbstorage.startup)
        started = __io_usbstorage.startup();
    if (started && __io_usbstorage.isInserted)
        detected = __io_usbstorage.isInserted();
    if (detected && __io_usbstorage.readSectors)
        read_ok = __io_usbstorage.readSectors(0, 1, sector);

    inspect_sector0(detected, read_ok, sector, out);

    if (started && __io_usbstorage.shutdown)
        __io_usbstorage.shutdown();
}
