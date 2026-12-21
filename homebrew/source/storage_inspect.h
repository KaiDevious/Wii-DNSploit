#ifndef WII_DNSPLOIT_STORAGE_INSPECT_H
#define WII_DNSPLOIT_STORAGE_INSPECT_H

#include <stdbool.h>

typedef struct {
    bool detected;
    bool mbr_signature;
    bool gpt_protective;
    bool unsupported_extended;
    unsigned int partition_count;
    unsigned int first_partition_type;
    unsigned int first_partition_start;
    unsigned int first_partition_sectors;
    char summary[192];
} StorageInspection;

void storage_inspect_sd(bool already_mounted, StorageInspection *out);
void storage_inspect_usb(StorageInspection *out);

#endif
