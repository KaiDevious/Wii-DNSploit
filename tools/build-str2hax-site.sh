#!/usr/bin/env bash
set -euo pipefail

repo_root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
payload_elf="${1:-$repo_root/homebrew/boot.elf}"
output_zip="${2:-$repo_root/build/str2hax-site.zip}"

if [[ "$payload_elf" != /* ]]; then
    payload_elf="$repo_root/$payload_elf"
fi

if [[ ! -s "$payload_elf" ]]; then
    printf 'Payload ELF is missing or empty: %s\nBuild homebrew/boot.elf first.\n' "$payload_elf" >&2
    exit 1
fi

elf_magic="$(od -An -N4 -tx1 "$payload_elf" | tr -d '[:space:]')"
if [[ "$elf_magic" != "7f454c46" ]]; then
    printf 'Payload is not an ELF file: %s\n' "$payload_elf" >&2
    exit 1
fi

: "${DEVKITPPC:?Set DEVKITPPC to the devkitPro Wii PowerPC toolchain}"
export PATH="$DEVKITPPC/bin:$PATH"
if [[ ! -f "$DEVKITPPC/wii_rules" ]]; then
    printf 'devkitPro Wii make rules are missing from %s\n' "$DEVKITPPC" >&2
    exit 1
fi

for command in gcc make powerpc-eabi-gcc powerpc-eabi-ld powerpc-eabi-objcopy \
    powerpc-eabi-strip convert zip unzip xxd; do
    if ! command -v "$command" >/dev/null 2>&1; then
        printf 'Required build tool is not available: %s\n' "$command" >&2
        exit 1
    fi
done

payload_elf="$(realpath -- "$payload_elf")"

if [[ "$output_zip" != /* ]]; then
    output_zip="$repo_root/$output_zip"
fi
mkdir -p -- "$(dirname -- "$output_zip")"

build_root="$(mktemp -d "${TMPDIR:-/tmp}/wii-dnsploit-str2hax.XXXXXX")"
build_root="$(cd -- "$build_root" && pwd)"
trap 'rm -rf -- "$build_root"' EXIT

stripped_elf="$build_root/boot.elf"
powerpc-eabi-strip --strip-debug -o "$stripped_elf" "$payload_elf"
test -s "$stripped_elf"

str2hax_work="$build_root/str2hax"
magick_config="$build_root/magick-config"
mkdir -p -- "$str2hax_work"
cp -a -- "$repo_root/vendor/str2hax/." "$str2hax_work/"
mkdir -p -- "$magick_config"

cat >"$magick_config/policy.xml" <<'XML'
<policymap>
  <policy domain="resource" name="memory" value="256MiB"/>
  <policy domain="resource" name="map" value="512MiB"/>
  <policy domain="resource" name="disk" value="1GiB"/>
  <policy domain="resource" name="area" value="128MP"/>
  <policy domain="resource" name="height" value="16KP"/>
  <policy domain="resource" name="width" value="1MP"/>
  <policy domain="coder" rights="none" pattern="URL"/>
  <policy domain="coder" rights="none" pattern="HTTP"/>
  <policy domain="coder" rights="none" pattern="HTTPS"/>
  <policy domain="coder" rights="none" pattern="PS"/>
  <policy domain="coder" rights="none" pattern="PS2"/>
  <policy domain="coder" rights="none" pattern="PS3"/>
  <policy domain="coder" rights="none" pattern="EPS"/>
  <policy domain="coder" rights="none" pattern="PDF"/>
  <policy domain="coder" rights="none" pattern="XPS"/>
  <policy domain="path" rights="none" pattern="@*"/>
</policymap>
XML

(
    cd -- "$str2hax_work/payload"
    MAGICK_CONFIGURE_PATH="$magick_config" bash -e ./make_it.sh "$stripped_elf"
)
test -s "$str2hax_work/payload/payload.png"

(
    cd -- "$str2hax_work"
    bash -euo pipefail ./create.sh
)

for generated in build/chain.bin build/final.bin build/output.bin build/hax.ascii; do
    if [[ ! -s "$str2hax_work/$generated" ]]; then
        printf 'Upstream str2hax build did not generate %s\n' "$generated" >&2
        exit 1
    fi
done

built_zip="$str2hax_work/site.zip"
test -s "$built_zip"
unzip -tq "$built_zip"

zip_entries="$(unzip -Z1 "$built_zip")"
for entry in .htaccess haxs/.htaccess haxs/index.html haxs/payload.png haxs/rd.png; do
    if ! grep -Fxq "$entry" <<<"$zip_entries"; then
        printf 'Generated str2hax site is missing %s\n' "$entry" >&2
        exit 1
    fi
done

eula_html="$(unzip -p "$built_zip" haxs/index.html)"
if ! grep -Fq '<title>End User License Agreement</title>' <<<"$eula_html"; then
    printf 'Generated site does not contain the expected EULA document title.\n' >&2
    exit 1
fi
if ! grep -Fq 'a.src = "payload.png";' <<<"$eula_html"; then
    printf 'Generated EULA page does not reference its packaged payload.\n' >&2
    exit 1
fi
if grep -Fq 'INSERT_HERE' <<<"$eula_html"; then
    printf 'Generated EULA page still contains the payload insertion placeholder.\n' >&2
    exit 1
fi

cp -- "$built_zip" "$output_zip"
printf 'Built str2hax site with payload %s\nArchive: %s\n' "$payload_elf" "$output_zip"
