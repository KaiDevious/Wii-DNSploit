#include "fat32_format.h"

#include <gccore.h>
#include <fat.h>
#include <sdcard/wiisd_io.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#define SECTOR_SIZE 512u
#define MBR_PARTITION_OFFSET 446u
#define MBR_ENTRY_SIZE 16u
#define MBR_SIGNATURE_OFFSET 510u
#define FAT32_RESERVED_SECTORS 32u
#define FAT32_FAT_COUNT 2u
#define FAT32_ROOT_CLUSTER 2u
#define FAT32_SECTORS_PER_CLUSTER 64u
#define WRITE_CHUNK_SECTORS 8u

static uint32_t read_le32(const u8 *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static void write_le16(u8 *p, uint16_t value) {
    p[0] = (u8)value;
    p[1] = (u8)(value >> 8);
}

static void write_le32(u8 *p, uint32_t value) {
    p[0] = (u8)value;
    p[1] = (u8)(value >> 8);
    p[2] = (u8)(value >> 16);
    p[3] = (u8)(value >> 24);
}

static bool is_extended_type(u8 type) {
    return type == 0x05 || type == 0x0F || type == 0x85;
}

static bool is_supported_source_type(u8 type) {
    /* Common FAT, FAT32, and exFAT/NTFS MBR types; refuse EFI/Linux/unknown types. */
    return type == 0x06 || type == 0x07 || type == 0x0B ||
           type == 0x0C || type == 0x0E;
}

static bool build_plan(const u8 *mbr, bool end_sector_readable,
                       Fat32FormatPlan *plan, char *message, size_t message_size) {
    unsigned int i;
    unsigned int populated = 0;
    const u8 *selected = NULL;
    uint32_t start, count, fat_sectors = 1, clusters = 0;
    uint32_t previous = 0;
    unsigned int pass;
    unsigned int selected_index = 0;

    if (mbr[510] != 0x55 || mbr[511] != 0xAA) {
        snprintf(message, message_size, "No valid MBR. GPT, superfloppy, or unknown layouts are not supported.");
        return false;
    }

    for (i = 0; i < 4; ++i) {
        const u8 *entry = mbr + MBR_PARTITION_OFFSET + i * MBR_ENTRY_SIZE;
        u8 type = entry[4];
        uint32_t entry_count = read_le32(entry + 12);
        if (type == 0 && entry_count == 0) continue;
        if (type == 0xEE) {
            snprintf(message, message_size, "GPT protective MBR detected. This formatter refuses GPT.");
            return false;
        }
        if (type == 0 || entry_count == 0 || is_extended_type(type) ||
            !is_supported_source_type(type) ||
            (entry[0] != 0x00 && entry[0] != 0x80)) {
            snprintf(message, message_size, "Malformed, unsupported, extended, or invalid boot-flag entry. Refusing to format.");
            return false;
        }
        populated++;
        selected = entry;
        selected_index = i;
    }

    if (populated != 1 || selected == NULL) {
        snprintf(message, message_size, "Expected exactly one primary partition; found %u. Refusing to format.", populated);
        return false;
    }

    start = read_le32(selected + 8);
    count = read_le32(selected + 12);
    if (start < 2048 || count < 4194304u || start > UINT32_MAX - count) {
        snprintf(message, message_size, "Partition bounds or size are unsupported. With 32 KiB clusters, at least 2 GiB is required for FAT32.");
        return false;
    }
    if (!end_sector_readable) {
        snprintf(message, message_size, "The final partition sector could not be read. Device bounds are unverified.");
        return false;
    }

    /* 32 KiB clusters suit large SDXC volumes and remain FAT32-compatible. */
    for (pass = 0; pass < 8; ++pass) {
        uint64_t overhead = FAT32_RESERVED_SECTORS +
                            (uint64_t)FAT32_FAT_COUNT * fat_sectors;
        if (overhead >= count) break;
        clusters = (uint32_t)((count - overhead) / FAT32_SECTORS_PER_CLUSTER);
        previous = fat_sectors;
        fat_sectors = (uint32_t)(((uint64_t)(clusters + 2u) * 4u + 511u) / 512u);
        if (fat_sectors == previous) break;
    }

    if (clusters < 65525u || clusters >= 0x0FFFFFF5u ||
        fat_sectors == 0 || fat_sectors > UINT32_MAX) {
        snprintf(message, message_size, "Partition geometry cannot produce a valid FAT32 volume.");
        return false;
    }

    plan->partition_start = start;
    plan->partition_sectors = count;
    plan->sectors_per_fat = fat_sectors;
    plan->cluster_count = clusters;
    plan->original_partition_type = selected[4];
    plan->partition_index = (u8)selected_index;
    plan->sectors_per_cluster = FAT32_SECTORS_PER_CLUSTER;

    snprintf(message, message_size,
             "SD partition: %lu MiB\nStart LBA: %lu\nSectors: %lu\n"
             "Layout: one MBR primary partition\nFormat: FAT32, 32 KiB clusters",
             (unsigned long)(count / 2048u), (unsigned long)start,
             (unsigned long)count);
    return true;
}

bool fat32_inspect_sd(Fat32FormatPlan *plan, char *message, size_t message_size) {
    u8 mbr[SECTOR_SIZE] ATTRIBUTE_ALIGN(32);
    u8 end_sector[SECTOR_SIZE] ATTRIBUTE_ALIGN(32);
    uint32_t start = 0, count = 0;
    const u8 *partition = NULL;
    unsigned int i;
    bool end_ok;

    if (!plan || !message || message_size == 0) return false;
    message[0] = '\0';

    if (!__io_wiisd.startup || !__io_wiisd.startup() ||
        !__io_wiisd.isInserted || !__io_wiisd.isInserted()) {
        snprintf(message, message_size, "No readable SD card detected.");
        return false;
    }
    if (!__io_wiisd.readSectors || !__io_wiisd.readSectors(0, 1, mbr)) {
        snprintf(message, message_size, "Could not read SD sector 0.");
        return false;
    }

    if (mbr[510] == 0x55 && mbr[511] == 0xAA) {
        for (i = 0; i < 4; ++i) {
            const u8 *candidate = mbr + MBR_PARTITION_OFFSET + i * MBR_ENTRY_SIZE;
            if (candidate[4] != 0 && read_le32(candidate + 12) != 0) {
                partition = candidate;
                break;
            }
        }
    }
    if (partition) {
        start = read_le32(partition + 8);
        count = read_le32(partition + 12);
    }
    end_ok = false;
    if (start > 0 && count > 0 && start <= UINT32_MAX - count &&
        __io_wiisd.readSectors) {
        end_ok = __io_wiisd.readSectors(start + count - 1u, 1, end_sector);
    }

    return build_plan(mbr, end_ok, plan, message, message_size);
}

static bool write_sectors(sec_t lba, sec_t count, const void *buffer) {
    return __io_wiisd.writeSectors &&
           __io_wiisd.writeSectors(lba, count, buffer);
}

static bool write_zero_range(sec_t start, sec_t count) {
    u8 zeros[SECTOR_SIZE * WRITE_CHUNK_SECTORS] ATTRIBUTE_ALIGN(32);
    memset(zeros, 0, sizeof(zeros));
    while (count) {
        sec_t chunk = count > WRITE_CHUNK_SECTORS ? WRITE_CHUNK_SECTORS : count;
        if (!write_sectors(start, chunk, zeros)) return false;
        start += chunk;
        count -= chunk;
    }
    return true;
}

static void make_boot_sector(u8 *boot, const Fat32FormatPlan *plan) {
    memset(boot, 0, SECTOR_SIZE);
    boot[0] = 0xEB; boot[1] = 0x58; boot[2] = 0x90;
    memcpy(boot + 3, "MSWIN4.1", 8);
    write_le16(boot + 11, 512);
    boot[13] = plan->sectors_per_cluster;
    write_le16(boot + 14, FAT32_RESERVED_SECTORS);
    boot[16] = FAT32_FAT_COUNT;
    write_le16(boot + 17, 0);
    write_le16(boot + 19, 0);
    boot[21] = 0xF8;
    write_le16(boot + 22, 0);
    write_le16(boot + 24, 63);
    write_le16(boot + 26, 255);
    write_le32(boot + 28, plan->partition_start);
    write_le32(boot + 32, plan->partition_sectors);
    write_le32(boot + 36, plan->sectors_per_fat);
    write_le16(boot + 40, 0);
    write_le16(boot + 42, 0);
    write_le32(boot + 44, FAT32_ROOT_CLUSTER);
    write_le16(boot + 48, 1);
    write_le16(boot + 50, 6);
    boot[64] = 0x80;
    boot[66] = 0x29;
    write_le32(boot + 67, 0x57444E53u);
    memcpy(boot + 71, "WIIDNSPLOIT", 11);
    memcpy(boot + 82, "FAT32   ", 8);
    boot[510] = 0x55;
    boot[511] = 0xAA;
}

static void make_fsinfo(u8 *info, const Fat32FormatPlan *plan) {
    memset(info, 0, SECTOR_SIZE);
    write_le32(info + 0, 0x41615252u);
    write_le32(info + 484, 0x61417272u);
    write_le32(info + 488, plan->cluster_count - 1u);
    write_le32(info + 492, 3u);
    write_le32(info + 508, 0xAA550000u);
}

bool fat32_format_sd(const Fat32FormatPlan *plan, char *message, size_t message_size) {
    u8 mbr[SECTOR_SIZE] ATTRIBUTE_ALIGN(32);
    u8 verify[SECTOR_SIZE] ATTRIBUTE_ALIGN(32);
    u8 boot[SECTOR_SIZE] ATTRIBUTE_ALIGN(32);
    u8 fsinfo[SECTOR_SIZE] ATTRIBUTE_ALIGN(32);
    u8 fat_sector[SECTOR_SIZE] ATTRIBUTE_ALIGN(32);
    u8 last[SECTOR_SIZE] ATTRIBUTE_ALIGN(32);
    uint32_t start, count, fat_size, data_start;
    unsigned int i, populated = 0;
    const u8 *entry;
    Fat32FormatPlan checked_plan;
    char check_message[192];
    sec_t fat1, fat2;

    if (!plan || !message || message_size == 0) return false;
    message[0] = '\0';

#if !DNSA_FORMATTER_WRITE_ENABLED
    (void)plan;
    snprintf(message, message_size,
             "Destructive writes are locked until SD detection, target selection, and formatting preflight pass real-Wii hardware tests.");
    return false;
#endif


    if (!__io_wiisd.startup || !__io_wiisd.startup() ||
        !__io_wiisd.isInserted || !__io_wiisd.isInserted() ||
        !(__io_wiisd.features & FEATURE_MEDIUM_CANWRITE) ||
        !__io_wiisd.readSectors || !__io_wiisd.writeSectors) {
        snprintf(message, message_size, "SD card is not ready or is not writable.");
        return false;
    }

    if (!__io_wiisd.readSectors(0, 1, mbr) ||
        mbr[510] != 0x55 || mbr[511] != 0xAA) {
        snprintf(message, message_size, "SD partition table changed or is unreadable. No writes performed.");
        return false;
    }

    entry = NULL;
    for (i = 0; i < 4; ++i) {
        const u8 *candidate = mbr + MBR_PARTITION_OFFSET + i * MBR_ENTRY_SIZE;
        if (candidate[4] == 0 && read_le32(candidate + 12) == 0) continue;
        populated++;
        entry = candidate;
    }
    if (populated != 1 || !entry ||
        read_le32(entry + 8) != plan->partition_start ||
        read_le32(entry + 12) != plan->partition_sectors ||
        entry[4] != plan->original_partition_type ||
        plan->partition_index >= 4 ||
        entry != (mbr + MBR_PARTITION_OFFSET + plan->partition_index * MBR_ENTRY_SIZE)) {
        snprintf(message, message_size, "SD partition identity changed since preview. No writes performed.");
        return false;
    }

    start = plan->partition_start;
    count = plan->partition_sectors;
    fat_size = plan->sectors_per_fat;
    if (start < 2048 || count < 4194304u ||
        start > UINT32_MAX - count ||
        plan->sectors_per_cluster != FAT32_SECTORS_PER_CLUSTER ||
        fat_size == 0 ||
        !__io_wiisd.readSectors(start + count - 1u, 1, last) ||
        !build_plan(mbr, true, &checked_plan, check_message, sizeof(check_message)) ||
        checked_plan.partition_start != plan->partition_start ||
        checked_plan.partition_sectors != plan->partition_sectors ||
        checked_plan.sectors_per_fat != plan->sectors_per_fat ||
        checked_plan.cluster_count != plan->cluster_count ||
        checked_plan.original_partition_type != plan->original_partition_type ||
        checked_plan.partition_index != plan->partition_index) {
        snprintf(message, message_size, "SD partition bounds or geometry failed the final safety check. No writes performed.");
        return false;
    }

    /* The application is already loaded into memory; release libfat's SD mount. */
    fatUnmount("sd");

    fat1 = start + FAT32_RESERVED_SECTORS;
    fat2 = fat1 + fat_size;
    data_start = start + FAT32_RESERVED_SECTORS + FAT32_FAT_COUNT * fat_size;

    snprintf(message, message_size, "Formatting SD partition... please do not power off.");
    if (!write_zero_range(fat1, fat_size) ||
        !write_zero_range(fat2, fat_size)) {
        snprintf(message, message_size, "Write error while clearing FAT tables. Formatting is incomplete.");
        return false;
    }

    memset(fat_sector, 0, sizeof(fat_sector));
    write_le32(fat_sector + 0, 0x0FFFFFF8u);
    write_le32(fat_sector + 4, 0xFFFFFFFFu);
    write_le32(fat_sector + 8, 0x0FFFFFFFu);
    if (!write_sectors(fat1, 1, fat_sector) ||
        !write_sectors(fat2, 1, fat_sector)) {
        snprintf(message, message_size, "Could not initialize FAT tables. Formatting is incomplete.");
        return false;
    }

    if (!write_zero_range(data_start, plan->sectors_per_cluster)) {
        snprintf(message, message_size, "Could not initialize the root directory. Formatting is incomplete.");
        return false;
    }

    make_boot_sector(boot, plan);
    make_fsinfo(fsinfo, plan);
    if (!write_sectors(start, 1, boot) ||
        !write_sectors(start + 1u, 1, fsinfo) ||
        !write_sectors(start + 6u, 1, boot) ||
        !write_sectors(start + 7u, 1, fsinfo)) {
        snprintf(message, message_size, "Could not write FAT32 boot metadata. Formatting is incomplete.");
        return false;
    }

    /* Change only the existing MBR partition type, after the volume structures exist. */
    mbr[MBR_PARTITION_OFFSET + plan->partition_index * MBR_ENTRY_SIZE + 4] = 0x0C; /* FAT32 LBA */
    if (!write_sectors(0, 1, mbr) ||
        !__io_wiisd.readSectors(0, 1, verify) ||
        verify[510] != 0x55 || verify[511] != 0xAA ||
        verify[MBR_PARTITION_OFFSET + plan->partition_index * MBR_ENTRY_SIZE + 4] != 0x0C ||
        !__io_wiisd.readSectors(start, 1, verify) ||
        verify[510] != 0x55 || verify[511] != 0xAA ||
        memcmp(verify + 82, "FAT32   ", 8) != 0) {
        snprintf(message, message_size, "Post-write verification failed. Do not remove the SD card yet.");
        return false;
    }

    if (!fatMountSimple("sd", &__io_wiisd)) {
        snprintf(message, message_size, "FAT32 metadata was written, but libfat could not remount the SD card.");
        return false;
    }
    fatUnmount("sd");
    snprintf(message, message_size, "FAT32 format and libfat remount verification succeeded. SD partition is ready.");
    return true;
}
