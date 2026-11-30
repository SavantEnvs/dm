#!/usr/bin/env bash
#
# mayhem/build.sh — build the Discord Messenger fuzz harnesses and the functional self-test.
#
# Upstream only builds the Win32 client (MinGW Makefile / MSVC projects). The portable core
# (src/core: gateway/REST JSON handling, markdown, protobuf settings, local config) is compiled
# here directly into a static library, once with the fuzz flags and once with normal flags for
# the self-test, and linked against mayhem/harnesses/dm_stubs.cpp, which stands in for the Win32
# frontend (Frontend, HTTPClient, WebsocketClient, markdown text interface) with no-ops.
# network/WebsocketClient.cpp (Winsock-specific) is replaced by those stubs.
# mayhem/shim/ri/resock2.hpp satisfies the vendored asio fork's unconditional Windows include.
set -euo pipefail
[ -n "${SOURCE_DATE_EPOCH:-}" ] || unset SOURCE_DATE_EPOCH

: "${SANITIZER_FLAGS=-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer}"
: "${DEBUG_FLAGS:=-g -gdwarf-3}"
: "${CC:=clang}" ; : "${CXX:=clang++}" ; : "${LIB_FUZZING_ENGINE:=-fsanitize=fuzzer}"
: "${MAYHEM_JOBS:=$(nproc)}"
: "${COVERAGE_FLAGS=}"
export SANITIZER_FLAGS DEBUG_FLAGS CC CXX LIB_FUZZING_ENGINE MAYHEM_JOBS COVERAGE_FLAGS

cd "$SRC"

BUILD="$SRC/build"          # gitignored by upstream (build/)
INCS=(-include "$SRC/mayhem/shim/ri/resock2.hpp" -I"$SRC/mayhem/shim" -I"$SRC/src" -I"$SRC/src/core"
      -I"$SRC/deps" -I"$SRC/deps/asio" -I"$SRC/mayhem/harnesses")
DEFS=(-DASIO_STANDALONE -DDISCORD_MESSENGER)
STD=(-std=c++17 -w)

mapfile -t CORE_SRCS < <(cd "$SRC" && find src/core -name '*.cpp' ! -path 'src/core/network/WebsocketClient.cpp' | LC_ALL=C sort)

# build_lib <outdir> <flags...>: compile src/core + the stubs into <outdir>/libdmcore.a
build_lib() {
  local out="$1"; shift
  mkdir -p "$out/obj"
  local objs=()
  local s
  for s in "${CORE_SRCS[@]}" mayhem/harnesses/dm_stubs.cpp; do
    objs+=("$out/obj/$(echo "$s" | tr '/' '_').o")
  done
  local pids=() i=0
  for s in "${CORE_SRCS[@]}" mayhem/harnesses/dm_stubs.cpp; do
    local extra=()
    # SettingsManager::GetGuildDMBlocklist does memcpy(NULL, NULL, 0) whenever the blocklist is
    # empty (nearly every input): UBSan's nonnull-attribute check fires on it and would make the
    # settings target unfuzzable. Only that check, only in this file, is relaxed.
    [ "$s" = src/core/config/SettingsManager.cpp ] && extra=(-fno-sanitize=nonnull-attribute)
    "$CXX" "${STD[@]}" "$@" "${extra[@]}" "${DEFS[@]}" "${INCS[@]}" -c "$SRC/$s" -o "${objs[$i]}" &
    pids+=($!); i=$((i+1))
    if [ "${#pids[@]}" -ge "$MAYHEM_JOBS" ]; then wait "${pids[0]}"; pids=("${pids[@]:1}"); fi
  done
  for p in "${pids[@]}"; do wait "$p"; done
  rm -f "$out/libdmcore.a"
  ar rcs "$out/libdmcore.a" "${objs[@]}"
}

FUZZ_FLAGS=($SANITIZER_FLAGS $DEBUG_FLAGS -O1)
TEST_FLAGS=(-O1 $COVERAGE_FLAGS)

# 1) Sanitized + DWARF-3 core library for the fuzzers.
build_lib "$BUILD/fuzz" "${FUZZ_FLAGS[@]}" -fsanitize=fuzzer-no-link

# 2) Harnesses: libFuzzer binary + standalone reproducer each.
mkdir -p "$BUILD/bin"
"$CXX" "${FUZZ_FLAGS[@]}" -c "$SRC/mayhem/lsan_off.cc" -o "$BUILD/fuzz/lsan_off.o"
"$CC" "${FUZZ_FLAGS[@]}" -c "$STANDALONE_FUZZ_MAIN" -o "$BUILD/fuzz/standalone_main.o"
LIBS=(-lssl -lcrypto -lpthread)
for h in fuzz_gateway fuzz_request fuzz_formatted_text fuzz_settings_proto fuzz_local_settings; do
  "$CXX" "${STD[@]}" "${FUZZ_FLAGS[@]}" "${DEFS[@]}" "${INCS[@]}" -c "$SRC/mayhem/harnesses/$h.cpp" -o "$BUILD/fuzz/$h.o"
  "$CXX" "${FUZZ_FLAGS[@]}" $LIB_FUZZING_ENGINE "$BUILD/fuzz/$h.o" "$BUILD/fuzz/lsan_off.o" \
      "$BUILD/fuzz/libdmcore.a" "${LIBS[@]}" -o "$BUILD/bin/$h"
  "$CXX" "${FUZZ_FLAGS[@]}" "$BUILD/fuzz/standalone_main.o" "$BUILD/fuzz/$h.o" "$BUILD/fuzz/lsan_off.o" \
      "$BUILD/fuzz/libdmcore.a" "${LIBS[@]}" -o "$BUILD/bin/$h-standalone"
done

# 3) Functional self-test (normal flags, no sanitizers) for mayhem/test.sh.
build_lib "$BUILD/test" "${TEST_FLAGS[@]}"
"$CXX" "${STD[@]}" "${TEST_FLAGS[@]}" "${DEFS[@]}" "${INCS[@]}" "$SRC/mayhem/tests/dm_selftest.cpp" \
    "$BUILD/test/libdmcore.a" "${LIBS[@]}" -o "$BUILD/bin/dm_selftest"

ls -l "$BUILD/bin"
