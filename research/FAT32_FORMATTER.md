# DNSA FAT32 formatter research

## Current implementation boundary

The homebrew application has a read-only sector-0 inspection prototype for the Wii SD interface and the libogc USB mass-storage interface. It reads the first 512-byte sector, checks for the MBR signature, and reports primary partition entry metadata. It does not mount USB volumes, parse GPT, determine full device capacity, or write sectors. This inspection is a prototype and still needs hardware validation.

The Wii SD interface is exposed by libogc as `__io_wiisd` through `sdcard/wiisd_io.h`. USB mass storage is exposed as `__io_usbstorage` through `ogc/usbstorage.h`. Both are `DISC_INTERFACE`-style block interfaces. USB startup performs USB host and mass-storage initialization; the storage interface can enumerate a mass-storage device and read sectors. The current libogc interface selects the first supported mass-storage device/LUN it finds; it does not provide a user-facing identity picker in this prototype. Disconnect other USB drives during inspection. Never treat this scan as safe device selection for formatting.

References:
- [libogc SD interface header](https://github.com/devkitPro/libogc/blob/master/gc/sdcard/wiisd_io.h)
- [libogc USB storage interface header](https://github.com/devkitPro/libogc/blob/master/gc/ogc/usbstorage.h)
- [libogc USB storage implementation](https://github.com/devkitPro/libogc/blob/master/libogc/usbstorage.c)
- [libogc project](https://github.com/devkitPro/libogc)

## Partition inspection rules

- Sector reads are read-only and must use an aligned buffer.
- MBR signature is checked at byte offsets 510-511.
- At most four primary MBR entries are inspected.
- GPT protective MBR (type 0xEE) is identified but GPT is not parsed.
- Extended partition entries are flagged as unsupported.
- Invalid or unclear layouts must be refused by any future formatter.
- A valid MBR signature with no partition entries is reported as unclassified; it may be superfloppy media or unpartitioned media.
- Partition start and length are reported as sectors only. They are not presented as verified physical device capacity.

The current inspector is intentionally conservative. It does not infer a device's complete capacity from partition extents and does not claim to support every SD card, USB enclosure, or partition scheme.

## Formatter-library research

ChaN's FatFs documents an `f_mkfs` API that can create FAT volumes. Its documented options include FAT32 and SFD (super-floppy) modes. The documentation also distinguishes formatting an existing mapped partition from creating a whole-drive partition table, and notes that `f_fdisk` is a separate partitioning function when multiple-partition support is enabled.

This is promising research, not an implementation decision. The Wii project currently uses libfat, a different integration layer; do not assume its bundled FatFs-derived code exports `f_mkfs` or that the on-disk driver exposes the required disk-format hooks. Before adoption, inspect the exact libfat revision and build configuration, verify the API symbols and configuration, check sector-size and LBA constraints, and preserve the relevant license notices.

References:
- [FatFs f_mkfs documentation](https://elm-chan.org/fsw/ff/doc/mkfs.html)
- [FatFs application note and license](https://elm-chan.org/fsw/ff/doc/appnote.html)
- [devkitPro libfat source repository](https://github.com/devkitPro/libfat)

## Safety gate before any write support

1. Hardware-test read-only SD and USB detection against known media.
2. Add reliable device capacity reporting and complete partition-table parsing, or explicitly limit supported layouts.
3. Reject GPT, extended partitions, multiple partitions, unsupported sector sizes, malformed tables, and ambiguous devices until deliberately supported and tested.
4. Verify exact device identity and selected partition immediately before any write.
5. Require a second confirmation that names the selected device and warns that all data will be erased.
6. Ensure the selected volume is unmounted and no file handles remain open.
7. Format only the selected removable device/partition, then remount and verify.
8. Never expose Wii NAND as a target.

No formatter write path is implemented or enabled.
