#!/usr/bin/env bash
set -euo pipefail

if [[ "${EUID}" -ne 0 ]]; then
    echo "Run this integration test as root inside the disposable CI container." >&2
    exit 2
fi

archive="${1:-}"
if [[ -z "$archive" || ! -s "$archive" ]]; then
    echo "Usage: $0 path/to/str2hax-site.zip" >&2
    exit 2
fi

for command in apache2ctl a2enmod a2ensite a2dissite a2enconf a2disconf curl unzip; do
    command -v "$command" >/dev/null 2>&1 || {
        echo "Missing required command: $command" >&2
        exit 2
    }
done

archive="$(realpath -- "$archive")"
tmp="$(mktemp -d /tmp/wii-dnsploit-apache-test.XXXXXX)"
site_name="000-wii-dnsploit-str2hax-ci"
site_conf="/etc/apache2/sites-available/${site_name}.conf"
servername_conf="/etc/apache2/conf-available/wii-dnsploit-ci-servername.conf"
was_default_enabled=0
[[ -e /etc/apache2/sites-enabled/000-default.conf ]] && was_default_enabled=1

cleanup() {
    apache2ctl stop >/dev/null 2>&1 || true
    a2dissite "$site_name" >/dev/null 2>&1 || true
    a2disconf wii-dnsploit-ci-servername >/dev/null 2>&1 || true
    rm -f -- "$site_conf" "$servername_conf"
    if [[ "$was_default_enabled" -eq 1 ]]; then
        a2ensite 000-default >/dev/null 2>&1 || true
    fi
    rm -rf -- "$tmp"
}
trap cleanup EXIT

mkdir -p "$tmp/site"
chmod 755 "$tmp" "$tmp/site"
unzip -q "$archive" -d "$tmp/site"
test -s "$tmp/site/.htaccess"
test -s "$tmp/site/haxs/.htaccess"
test -s "$tmp/site/haxs/index.html"
test -s "$tmp/site/haxs/payload.png"

printf 'ServerName localhost\n' >"$servername_conf"
a2enconf wii-dnsploit-ci-servername >/dev/null
a2enmod rewrite >/dev/null
a2dissite 000-default >/dev/null 2>&1 || true

cat >"$site_conf" <<EOF
<VirtualHost *:80>
    ServerName cfh.wapp.wii.com
    DocumentRoot "$tmp/site"
    <Directory "$tmp/site">
        Options FollowSymLinks
        AllowOverride FileInfo
        Require all granted
    </Directory>
    ErrorLog "$tmp/error.log"
    CustomLog "$tmp/access.log" combined
</VirtualHost>
EOF

a2ensite "$site_name" >/dev/null
apache2ctl configtest
apache2ctl start

ready=0
for _ in $(seq 1 30); do
    if curl --silent --output /dev/null http://127.0.0.1/; then
        ready=1
        break
    fi
    sleep 1
done
if [[ "$ready" -ne 1 ]]; then
    cat "$tmp/error.log" >&2 || true
    echo "Apache did not become ready." >&2
    exit 1
fi

if ! curl --fail --silent --show-error \
    -H 'Host: cfh.wapp.wii.com' \
    -D "$tmp/eula.headers" \
    -o "$tmp/eula.html" \
    http://127.0.0.1/eula/049/en.html; then
    cat "$tmp/error.log" >&2 || true
    exit 1
fi

grep -Eiq '^HTTP/[0-9.]+ 200([[:space:]]|$)' "$tmp/eula.headers"
grep -Fq '<title>End User License Agreement</title>' "$tmp/eula.html"

if ! curl --fail --silent --show-error \
    -H 'Host: cfh.wapp.wii.com' \
    -D "$tmp/payload.headers" \
    -o "$tmp/payload.png" \
    http://127.0.0.1/haxs/payload.png; then
    cat "$tmp/error.log" >&2 || true
    exit 1
fi

grep -Eiq '^HTTP/[0-9.]+ 200([[:space:]]|$)' "$tmp/payload.headers"
grep -Eiq '^Content-Type: image/png' "$tmp/payload.headers"
png_magic="$(od -An -N8 -tx1 "$tmp/payload.png" | tr -d '[:space:]')"
[[ "$png_magic" == "89504e470d0a1a0a" ]]

echo "PASS: packaged /eula/049/en.html resolves to the EULA document."
echo "PASS: packaged /haxs/payload.png is served as a valid PNG."
echo "PASS: Apache mod_rewrite handles both packaged .htaccess files."
