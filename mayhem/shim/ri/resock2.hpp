// Linux build shim for the vendored (Windows-patched) asio in deps/asio.
// asio's socket_ops.ipp includes this Windows socket wrapper unconditionally; its ri:: symbols
// are only used on ASIO_WINDOWS paths. address_v6.ipp calls OutputDebugStringA on an error path.
#pragma once
#ifndef _WIN32
static inline void OutputDebugStringA(const char*) {}
#endif
