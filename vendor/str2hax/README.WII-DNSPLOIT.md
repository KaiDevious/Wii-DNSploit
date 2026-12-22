# Vendored upstream: str2hax

This directory contains the complete source tree of **str2hax** by Fullmetal5, copied without modification from:

- Upstream: https://github.com/Fullmetal5/str2hax
- Pinned upstream commit: `44b0eda1fc8af55759e62fa8ca5789b319d244be`
- License: GNU General Public License v3.0 (see [LICENSE](LICENSE))

The original copyright notices and source files are preserved. This copy is included as the existing Wii EULA entry-point implementation; it is not an original Wii DNSploit exploit.

## Build and deployment

The upstream `create.sh` expects `payload/payload.png`, generated from a Wii-compatible `boot.elf` by `payload/make_it.sh`. `tools/build-str2hax-site.sh` strips debug sections from the project's built `homebrew/boot.elf` and packages it into the upstream str2hax site without modifying the vendored source tree. The `.github/workflows/str2hax-build.yml` builds both the homebrew and the complete site archive, then publishes them as the `wii-dnsploit-str2hax-entrypoint` workflow artifact.

The archive contains the EULA page, exploit assets, and the upstream rewrite/handler configuration. It is a build artifact only: this does not deploy a web host, configure DNS, or prove compatibility on a Wii. A compatible plain-HTTP host must still route the Wii's original EULA host and path.

No live DNS endpoint is configured by this repository. The payload now builds from the Wii DNSploit homebrew ELF, but it has not been hosted or tested on the target console.

## Integration status

- [x] Complete upstream source and assets vendored.
- [x] GPL-3.0 license included.
- [x] Build workflow connects the Wii DNSploit homebrew ELF to the upstream site packager.
- [ ] Combined build and reproducible site artifact verified in CI.
- [ ] EULA region/language paths verified against the target Wii.
- [ ] Controlled end-to-end test performed on hardware.

