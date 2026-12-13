#!/bin/bash
# Build the open-source GOST-TLS stack for macOS (arm64) inside the project.
# Produces thirdparty/mac-gost/{bin/stunnel,lib/gost.so} linked against
# Homebrew openssl@3.6 (ENGINE API still present there; gone in openssl@4).
# Reads: thirdparty/gost-engine (vendored), stunnel 5.74 tarball (downloaded
# once into thirdparty/dl/, SHA256-verified, pinned to the lab version).
# Idempotent: skips rebuilds whose outputs already exist (FORCE=1 to redo).
set -u
PROJECT="$(cd "$(dirname "$0")/../.." && pwd)"
DL="$PROJECT/thirdparty/dl"
PREFIX="$PROJECT/thirdparty/mac-gost"
STUNNEL_V=5.74
STUNNEL_SHA=9bef235ab5d24a2a8dff6485dfd782ed235f4407e9bc8716deb383fc80cd6230
ORT36="$(brew --prefix openssl@3.6 2>/dev/null)" || { echo "need: brew install openssl@3.6"; exit 1; }
[ -x "$ORT36/bin/openssl" ] || { echo "openssl@3.6 missing"; exit 1; }
mkdir -p "$DL" "$PREFIX"
if [ ! -f "$DL/stunnel-$STUNNEL_V.tar.gz" ]; then
  curl -sL -o "$DL/stunnel-$STUNNEL_V.tar.gz" \
    "https://www.stunnel.org/downloads/archive/5.x/stunnel-$STUNNEL_V.tar.gz"
fi
echo "$STUNNEL_SHA  $DL/stunnel-$STUNNEL_V.tar.gz" | shasum -a 256 -c - || exit 1
if [ "${FORCE:-0}" = 1 ] || [ ! -x "$PREFIX/bin/stunnel" ]; then
  rm -rf "$DL/stunnel-$STUNNEL_V"
  tar -xzf "$DL/stunnel-$STUNNEL_V.tar.gz" -C "$DL"
  (cd "$DL/stunnel-$STUNNEL_V" && ./configure --prefix="$PREFIX" --with-ssl="$ORT36" \
    --disable-systemd >/dev/null && make -j"$(sysctl -n hw.ncpu)" >/dev/null && make install >/dev/null)
  "$PREFIX/bin/stunnel" -version 2>&1 | head -n 1
fi
if [ "${FORCE:-0}" = 1 ] || [ ! -f "$PREFIX/lib/gost.so" ]; then
  cmake -S "$PROJECT/thirdparty/gost-engine" -B "$PROJECT/thirdparty/gost-engine/build-mac" \
    -DOPENSSL_ROOT_DIR="$ORT36" -DOPENSSL_ENGINES_DIR="$PREFIX/lib" \
    -DCMAKE_BUILD_TYPE=Release >/dev/null && \
  cmake --build "$PROJECT/thirdparty/gost-engine/build-mac" --config Release >/dev/null
  mkdir -p "$PREFIX/lib"
  GOSX="$(ls "$PROJECT/thirdparty/gost-engine/build-mac/bin/gost."{so,dylib} 2>/dev/null | head -n 1)"
  [ -n "$GOSX" ] || { echo "gost engine module not built"; exit 1; }
  mkdir -p "$PREFIX/lib"
  cp "$GOSX" "$PREFIX/lib/"
fi
ls -la "$PREFIX/bin" "$PREFIX/lib"
OPENSSL_ENGINES="$PREFIX/lib" "$ORT36/bin/openssl" engine -t gost 2>&1 | head -n 2
echo BUILD_MAC_GOST_DONE
