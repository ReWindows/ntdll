// Windissect exact-build RVA call helpers. DO NOT EDIT.
// Configure set_resolver() with a loader that validates the expected build.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdlib>

#if defined(_M_IX86) || defined(__i386__)
#error "Windissect typed direct calls currently require the Windows x64 ABI"
#endif

namespace windissect_calls {
using ResolveRva = const void* (*)(std::uint32_t);
#if defined(_WIN32)
extern "C" __declspec(dllimport) void* __stdcall GetModuleHandleW(const wchar_t*);
[[nodiscard]] inline const void* default_resolver(std::uint32_t rva) {
static constexpr wchar_t module_name[10] = {0x006E, 0x0074, 0x0064, 0x006C, 0x006C, 0x002E, 0x0064, 0x006C, 0x006C, 0x0000};
const auto base = static_cast<const std::uint8_t*>(GetModuleHandleW(module_name));
if (base == nullptr) return nullptr;
const auto pe = *reinterpret_cast<const std::uint32_t*>(base + 0x3c);
const auto live_timestamp = *reinterpret_cast<const std::uint32_t*>(base + pe + 8);
const auto image_size = *reinterpret_cast<const std::uint32_t*>(base + pe + 80);
if (live_timestamp != 2658559418U || rva >= image_size) return nullptr;
return base + rva;
}
inline ResolveRva resolver = nullptr; // Explicit identity/lifetime-validating resolver required.
#else
inline ResolveRva resolver = nullptr;
#endif
inline void set_resolver(ResolveRva value) noexcept { resolver = value; }
[[nodiscard]] inline const void* require(std::uint32_t rva) {
if (resolver == nullptr) std::abort();
const void* address = resolver(rva);
if (address == nullptr) std::abort();
return address;
}
namespace windissect_calls { inline constexpr const char* expected_binary_sha256 = "2db1d6fccdc096dbfdaa223a14d209ffb13a3cad27d32855facbb3b539f33766"; }

// RVA 0x87CE0; ?Cleanup@?$RTL_BINARY_ARRAY@URTLP_FLS_SLOT@@$07$03@@SAXPEAU1@@Z; PDB internal.
inline void RTL_BINARY_ARRAY_struct_RTLP_FLS_SLOT__8__4__Cleanup(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x87CE0U)));
    target(p0);
}

// RVA 0x93148; ?ChunkAllocate@?$RTL_BINARY_ARRAY@URTLP_FLS_CALLBACK_ENTRY@@$07$03@@SAPEAURTL_BINARY_ARRAY_CHUNK@1@PEAU1@K@Z; PDB internal.
[[nodiscard]] inline void* RTL_BINARY_ARRAY_struct_RTLP_FLS_CALLBACK_ENTRY__8__4__ChunkAllocate(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x93148U)));
    return target(p0, p1);
}

// RVA 0x940A0; ?SlotFree@?$RTL_BINARY_ARRAY@URTLP_FLS_CALLBACK_ENTRY@@$07$03@@SAXPEAU1@K@Z; PDB internal.
inline void RTL_BINARY_ARRAY_struct_RTLP_FLS_CALLBACK_ENTRY__8__4__SlotFree(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x940A0U)));
    target(p0, p1);
}

// RVA 0xBF274; ??$RtlpVirtualPopShadowStack@PEAU_CONTEXT@@@@YAXPEAU_CONTEXT@@KK@Z; PDB internal.
inline void global_RtlpVirtualPopShadowStack_struct__CONTEXT(void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = void (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBF274U)));
    target(p0, p1, p2);
}

// RVA 0xFCE18; ??$RtlpVirtualPopShadowStack@PEAU_CONTEXT_FOR_STACKWALK@@@@YAXPEAU_CONTEXT_FOR_STACKWALK@@KK@Z; PDB internal.
inline void global_RtlpVirtualPopShadowStack_struct__CONTEXT_FOR_STACKWALK(void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = void (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xFCE18U)));
    target(p0, p1, p2);
}

// RVA 0x1268B0; ?SbFilterProcedure_RTL@@YAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_SbFilterProcedure_RTL(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1268B0U)));
    return target(p0);
}

// RVA 0x13B260; ??$InsertModuleFunctions@U_IMAGE_THUNK_DATA32@@K$0IAAAAAAA@@@YAJPEAU_IMPORTTABLEP_IMPORTTABLEP_SORTED_LIST_ENTRY@@PEAXPEAU_IMAGE_NT_HEADERS64@@PEFAU_IMAGE_IMPORT_DESCRIPTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_InsertModuleFunctions_struct__IMAGE_THUNK_DATA32__unsigned_long__-2147483648(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13B260U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x13B324; ??$InsertModuleFunctions@U_IMAGE_THUNK_DATA64@@_K$0?IAAAAAAAAAAAAAAA@@@YAJPEAU_IMPORTTABLEP_IMPORTTABLEP_SORTED_LIST_ENTRY@@PEAXPEAU_IMAGE_NT_HEADERS64@@PEFAU_IMAGE_IMPORT_DESCRIPTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_InsertModuleFunctions_struct__IMAGE_THUNK_DATA64__uint64_t__0(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13B324U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x13F41C; ?RtlpOrAffinityEx@@YAKPEAU_KAFFINITY_EX@@00G@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_RtlpOrAffinityEx(void* p0, void* p1, void* p2, std::uint16_t p3) {
    using Fn = std::uint32_t (*)(void*, void*, void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13F41CU)));
    return target(p0, p1, p2, p3);
}

// RVA 0x13F538; ?RtlpSubtractAffinityEx@@YAKPEAU_KAFFINITY_EX@@00G@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_RtlpSubtractAffinityEx(void* p0, void* p1, void* p2, std::uint16_t p3) {
    using Fn = std::uint32_t (*)(void*, void*, void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13F538U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x13F624; ?RtlpXorAffinityEx@@YAKPEAU_KAFFINITY_EX@@00G@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_RtlpXorAffinityEx(void* p0, void* p1, void* p2, std::uint16_t p3) {
    using Fn = std::uint32_t (*)(void*, void*, void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13F624U)));
    return target(p0, p1, p2, p3);
}

} // namespace windissect_calls
