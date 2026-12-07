#!/bin/sh
# Construit le paquet Sailfish OS (aarch64) et l'archive des sources dans
# dist/. À lancer sur un ordinateur Debian ou Ubuntu :
#   sudo apt install rpm gcc-aarch64-linux-gnu curl qttools5-dev-tools
# GitHub Actions runs it too (.github/workflows/build-rpm.yml). RELEASE, when
# set, replaces the package Release (test builds: 0.ci<run number>).
set -e
cd "$(dirname "$0")"
V=$(awk '/^Version:/ {print $2}' rpm/notivox.spec)
# The spec's Release is a macro: 1 unless a test build sets RELEASE.
R=${RELEASE:-1}
PIPER_URL=https://github.com/rhasspy/piper/releases/download/2023.11.14-2/piper_linux_aarch64.tar.gz
DEB=https://deb.debian.org/debian/pool/main/g/gcc-10
# Debian 11 is being moved to archive.debian.org: fall back to it.
DEB_ARCHIVE=https://archive.debian.org/debian/pool/main/g/gcc-10
TOP=$(pwd)

# The service, the spec and make-dist.sh must agree on the version.
grep -q "^VERSION = \"$V\"" sailfish/notivox-daemon || {
    echo "VERSION in sailfish/notivox-daemon is not $V" >&2; exit 1; }

# Downloads are checked against known checksums.
fetch() { # url file sha256
    curl -fsSL -o "$2" "$1" || curl -fsSL -o "$2" "$4"
    echo "$3  $2" | sha256sum -c --quiet -
}

# 1. Piper pour ARM 64 bits, avec une libstdc++ plus récente que celle de
#    Sailfish OS (libpiper_phonemize en demande la version 3.4.26).
mkdir -p vendor
if [ ! -f vendor/piper-aarch64.tar.gz ]; then
    W=$(mktemp -d)
    fetch "$PIPER_URL" "$W/piper.tar.gz" \
        fea0fd2d87c54dbc7078d0f878289f404bd4d6eea6e7444a77835d1537ab88eb
    tar -xzf "$W/piper.tar.gz" -C "$W"
    for p in libstdc++6_10.2.1-6_arm64.deb:7869aa540cc46e9f3d4267d5bde2af0e5b429a820c1d6f1a4cfccfe788c31890 \
             libgcc-s1_10.2.1-6_arm64.deb:e2fcdb378d3c1ad1bcb64d4fb6b37aab44011152beca12a4944f435a2582df1f; do
        f=${p%%:*}
        fetch "$DEB/$f" "$W/$f" "${p#*:}" "$DEB_ARCHIVE/$f"
        mkdir -p "$W/x" && dpkg-deb -x "$W/$f" "$W/x"
    done
    cp "$W/x/usr/lib/aarch64-linux-gnu/libstdc++.so.6.0.28" "$W/piper/libstdc++.so.6"
    cp "$W/x/lib/aarch64-linux-gnu/libgcc_s.so.1" "$W/piper/"
    rm -rf "$W/piper/pkgconfig" "$W/piper/piper_phonemize"
    chmod 755 "$W/piper/piper" "$W/piper/espeak-ng"
    tar -C "$W" -czf vendor/piper-aarch64.tar.gz piper
    rm -rf "$W"
fi

# 2. Assistant de lecture des bases protégées (carnet, notifications),
#    lié statiquement.
mkdir -p build
aarch64-linux-gnu-gcc -O2 -static -Wall -Wno-format-truncation \
    -o build/notivox-helper sailfish/notivox-helper.c
aarch64-linux-gnu-strip build/notivox-helper

# 3. Traductions du titre de la page des Paramètres.
LRELEASE=$(command -v lrelease-qt5 || ls /usr/lib/*/qt5/bin/lrelease 2>/dev/null | head -1 || command -v lrelease)
for f in translations/*.ts; do "$LRELEASE" -idbased -silent "$f" -qm "${f%.ts}.qm"; done

# 4. Archive des sources et paquet RPM.
rm -rf dist rpmbuild
mkdir -p dist rpmbuild/SOURCES rpmbuild/SPECS
tar --transform "s,^\.,notivox-$V," \
    --exclude=./dist --exclude=./rpmbuild --exclude=./vendor \
    --exclude=./.git --exclude='__pycache__' \
    -czf "rpmbuild/SOURCES/notivox-$V.tar.gz" .
cp vendor/piper-aarch64.tar.gz rpmbuild/SOURCES/
cp "rpmbuild/SOURCES/notivox-$V.tar.gz" dist/
# --nodeps: the dependencies are those of Sailfish OS, not of this computer.
if [ -n "$RELEASE" ]; then set -- --define "release_override $RELEASE"; else set --; fi
rpmbuild --define "_topdir $TOP/rpmbuild" "$@" \
    --target aarch64 --nodeps -bb rpm/notivox.spec
cp rpmbuild/RPMS/aarch64/notivox-$V-$R.aarch64.rpm dist/
rm -rf rpmbuild
ls -l dist
