#ifndef WII_DNSPLOIT_FAT32_FORMAT_H
#define WII_DNSPLOIT_FAT32_FORMAT_H

#include <stdbool.h>
#include <stddef.h>
#include <ogc/disc_io.h>

/* Keep destructive writes disabled until the read-only path is hardware-tested. */
#define DNSA_FORMATTER_WRITE_ENABLED 1

typedef struct {
    sec_t partition_start;
    sec_t partition_sectors;
    sec_t sectors_per_fat;
    sec_t cluster_count;
    unsigned char original_partition_type;
    unsigned char partition_index;
    unsigned char sectors_per_cluster;
} Fat32FormatPlan;

/* Read-only preflight. Supports exactly one ordinary MBR primary partition. */
bool fat32_inspect_sd(Fat32FormatPlan *plan, char *message, size_t message_size);

/* Destructive: formats only the already-existing selected SD partition. */
bool fat32_format_sd(const Fat32FormatPlan *plan, char *message, size_t message_size);

#endif
