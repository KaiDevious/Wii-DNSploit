# Vendored upstream: str2hax

This directory contains the source tree of **str2hax** by Fullmetal5, based on:

- Upstream: https://github.com/Fullmetal5/str2hax
- Pinned upstream commit: `44b0eda1fc8af55759e62fa8ca5789b319d244be`
- License: GNU General Public License v3.0 (see [LICENSE](LICENSE))

The upstream source and original copyright notices are preserved. Wii DNSploit makes one documented hosting-compatibility change in `htaccess_handler`: it corrects the Apache `REQUEST_FILENAME` variable syntax and removes unrelated PHP/CGI handler directives. This keeps the page and image delivery static and avoids requiring LiteSpeed-specific PHP handling. The change does not alter the upstream exploit logic or generated payload.

## Build and deployment

The upstream `create.sh` expects `payload/payload.png`, generated from a Wii-compatible `boot.elf` by `payload/make_it.sh`. `tools/build-str2hax-site.sh` strips debug sections from the project's built `homebrew/boot.elf` and packages it into a temporary copy of the upstream str2hax tree. The `.github/workflows/str2hax-build.yml` builds both the homebrew and the complete site archive, then publishes them as the `wii-dnsploit-str2hax-entrypoint` workflow artifact.

The site uses Apache `mod_rewrite` in the document root and the `haxs/` directory. The handler is static-file routing only: it does not require PHP, CGI execution, or an `application/x-httpd-lsphp` handler. A host must permit `.htaccess` overrides for rewrite rules (or translate these rules into its virtual-host configuration).

CI tests the actual generated ZIP using Apache: it checks that `/eula/049/en.html` returns the packaged EULA document and that `/haxs/payload.png` is served as a valid PNG. This verifies the tested Apache configuration only; other hosts may have different restrictions.

The archive is a build artifact only. It does not deploy a web host, configure DNS, or prove compatibility on a Wii. A compatible plain-HTTP host must still route the Wii's original EULA host and path.

No live DNS endpoint is configured by this repository. The payload has not been hosted or tested on the target console.

## Integration status

- [x] Complete upstream source and assets vendored.
- [x] GPL-3.0 license included.
- [x] Build workflow connects the Wii DNSploit homebrew ELF to the upstream site packager.
- [x] Combined build and artifact verified in CI.
- [x] Packaged EULA and payload routes tested with Apache `mod_rewrite` in CI.
- [ ] EULA region/language paths verified against the target Wii.
- [ ] Controlled end-to-end test performed on hardware.
