# Vendored upstream: str2hax

This directory contains the complete source tree of **str2hax** by Fullmetal5, copied without modification from:

- Upstream: https://github.com/Fullmetal5/str2hax
- Pinned upstream commit: `44b0eda1fc8af55759e62fa8ca5789b319d244be`
- License: GNU General Public License v3.0 (see [LICENSE](LICENSE))

The original copyright notices and source files are preserved. This copy is included as the existing Wii EULA entry-point implementation; it is not an original Wii DNSploit exploit.

## Build and deployment

The upstream `create.sh` expects a `boot.elf` input to `payload/make_it.sh`, which generates `payload/payload.png`; that generated image is not present in the upstream source tree. The full final-site build therefore cannot be completed until a legitimate, user-supplied homebrew payload ELF is selected. The new `.github/workflows/str2hax-build.yml` checks the independently buildable chain builder, PowerPC loader, and loader stub without fetching or bundling an installer. The original project also requires a compatible HTTP host and DNS service for the Wii's EULA hostname. GitHub Pages alone is not a DNS server and cannot accept arbitrary DNS UDP/TCP traffic.

No live DNS endpoint is configured by this repository, and no payload has been built or tested on the target console by this import.

## Integration status

- [x] Complete upstream source and assets vendored.
- [x] GPL-3.0 license included.
- [ ] Build toolchain and reproducible artifact verified in CI.
- [ ] EULA region/language paths verified against the target Wii.
- [ ] Controlled end-to-end test performed on hardware.

