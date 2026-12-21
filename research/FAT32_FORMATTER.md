# DNSA FAT32 formatter research and prototype

## Current implementation

The homebrew application now contains a FAT32 formatting prototype in:

- `homebrew/source/fat32_format.h`
- `homebrew/source/fat32_format.c`
- `homebrew/source/main.c`

The implementation is deliberately limited to the Wii SD slot and an existing MBR containing exactly one ordinary primary partition. It formats that existing partition; it does not create, resize, or move partitions. It rejects GPT protective MBRs, extended partitions, multiple partitions, malformed entries, invalid boot flags, undersized volumes, arithmetic overflow, and an unreadable final partition sector.

The SD preflight reports the partition's size from its MBR sector count, starting LBA, and intended FAT32 geometry. This is **partition capacity**, not a verified physical-card capacity or a hardware serial-number identity. Before any future write, the code re-reads sector 0 and checks that the selected partition start, length, and original type still match the preview; it also re-reads the final partition sector and recomputes the FAT32 geometry.

The formatter constructs a FAT32 volume with 512-byte sectors, 32 KiB clusters, 32 reserved sectors, two FAT copies, a root directory cluster, FSInfo, and a backup boot sector. It updates the existing MBR partition type to FAT32 LBA (0x0C) only after writing the volume structures. It then reads the metadata back and asks libfat to remount the volume as a final filesystem check.

**Destructive writes are currently compile-time locked** by `DNSA_FORMATTER_WRITE_ENABLED 0` in `fat32_format.h`. The code compiles, but the current DOL cannot erase or format media. Do not change the gate until read-only SD detection and target selection have passed real-Wii hardware testing. No real formatting has been performed.

USB formatting is not enabled. libogc's current `__io_usbstorage` interface selects the first supported mass-storage device/LUN and this project does not yet have a reliable user-facing USB device identity/selection mechanism. A USB preview or first-device scan is not sufficient authorization to write.

## Storage interfaces and library findings

The Wii SD interface is exposed by libogc as `__io_wiisd` through `sdcard/wiisd_io.h`. USB mass storage is exposed as `__io_usbstorage` through `ogc/usbstorage.h`. Both use the `DISC_INTERFACE` block-device abstraction with sector read/write callbacks.

The devkitPro libfat `fat.h` API provides startup, mount, and unmount functions. Its public API does not expose an `f_mkfs()` formatter. DNSA therefore has a small, explicitly scoped FAT32 metadata writer rather than relying on a nonexistent libfat formatting API.

References:
- [libogc SD interface header](https://github.com/devkitPro/libogc/blob/master/gc/sdcard/wiisd_io.h)
- [libogc block-device interface](https://github.com/devkitPro/libogc/blob/master/gc/ogc/disc_io.h)
- [libogc USB storage interface](https://github.com/devkitPro/libogc/blob/master/gc/ogc/usbstorage.h)
- [libogc USB storage implementation](https://github.com/devkitPro/libogc/blob/master/libogc/usbstorage.c)
- [devkitPro libfat public API](https://github.com/devkitPro/libfat/blob/master/include/fat.h)
- [devkitPro libfat partition parser](https://github.com/devkitPro/libfat/blob/master/source/partition.c)

## Supported layout and limits

- Sector size is fixed at 512 bytes.
- Exactly one ordinary MBR primary partition is supported; accepted source types are common FAT/FAT32 and exFAT/NTFS MBR type codes (0x06, 0x07, 0x0B, 0x0C, 0x0E). EFI, Linux, unknown, extended, and GPT types are refused.
- The partition must start at or after LBA 2048 and contain at least 4,194,304 sectors (2 GiB) for the selected 32 KiB cluster geometry.
- The MBR's partition extent supplies the format boundary; the final LBA must also be readable.
- The formatter preserves the partition start and sector count and changes only its partition-type byte after volume metadata is written.
- GPT, extended/logical partitions, multiple primary partitions, superfloppy media, unpartitioned media, malformed entries, and unclear bounds are refused.
- The formatter does not securely erase old data; it rebuilds filesystem metadata and the root cluster only.
- No Wii NAND interface or target is included.

## Safety gates before enabling writes

1. Test the read-only SD slot detection and partition preview on the actual Wii with known media.
2. Verify that the displayed partition size, start LBA, MBR type, and final-LBA read are correct for the user's SDXC card.
3. Review the preview and final-confirmation UI on hardware; the final prompt must clearly name the SD target and partition size.
4. Keep the compile-time write lock disabled until those tests pass.
5. Recheck the MBR partition identity and geometry immediately before writes.
6. Unmount the selected SD volume before raw sector writes.
7. Format only the existing selected partition, then read metadata back and remount through libfat.
8. On any failed write or verification, report an incomplete format and never claim success.
9. Keep USB disabled until unique device/LUN identity and explicit target selection are implemented and tested.
10. Never expose Wii NAND as a formatter target.

The current state is a compiled prototype, not a hardware-verified formatter. The Homebrew build passed in [run 50712149407](https://github.com/KaiDevious/Wii-DNSploit/actions/runs/50712149407), and the latest Python test suite passed in [run 50712172043](https://github.com/KaiDevious/Wii-DNSploit/actions/runs/50712172043). The DOL keeps destructive formatting locked; no user data has been written or erased by this prototype.
