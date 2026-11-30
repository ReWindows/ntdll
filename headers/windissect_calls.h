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
if (live_timestamp != 3227272967U || rva >= image_size) return nullptr;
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
namespace windissect_calls { inline constexpr const char* expected_binary_sha256 = "08118e4c55385a0484ba31e79b096c5589814e3399da541d861d0291ed63e4a8"; }

// RVA 0x46770; ?Cleanup@?$RTL_BINARY_ARRAY@URTLP_FLS_SLOT@@$07$03@@SAXPEAU1@@Z; PDB internal.
inline void RTL_BINARY_ARRAY_struct_RTLP_FLS_SLOT__8__4__Cleanup(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x46770U)));
    target(p0);
}

// RVA 0x72D10; ?SlotFree@?$RTL_BINARY_ARRAY@URTLP_FLS_CALLBACK_ENTRY@@$07$03@@SAXPEAU1@K@Z; PDB internal.
inline void RTL_BINARY_ARRAY_struct_RTLP_FLS_CALLBACK_ENTRY__8__4__SlotFree(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x72D10U)));
    target(p0, p1);
}

// RVA 0xACB98; ?ChunkAllocate@?$RTL_BINARY_ARRAY@URTLP_FLS_CALLBACK_ENTRY@@$07$03@@SAPEAURTL_BINARY_ARRAY_CHUNK@1@PEAU1@K@Z; PDB internal.
[[nodiscard]] inline void* RTL_BINARY_ARRAY_struct_RTLP_FLS_CALLBACK_ENTRY__8__4__ChunkAllocate(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xACB98U)));
    return target(p0, p1);
}

// RVA 0xBAC58; ??$RtlpVirtualPopShadowStack@PEAU_CONTEXT@@@@YAXPEAU_CONTEXT@@KK@Z; PDB internal.
inline void global_RtlpVirtualPopShadowStack_struct__CONTEXT(void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = void (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xBAC58U)));
    target(p0, p1, p2);
}

// RVA 0xE9A9C; ??$RtlpVirtualPopShadowStack@PEAU_CONTEXT_FOR_STACKWALK@@@@YAXPEAU_CONTEXT_FOR_STACKWALK@@KK@Z; PDB internal.
inline void global_RtlpVirtualPopShadowStack_struct__CONTEXT_FOR_STACKWALK(void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = void (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE9A9CU)));
    target(p0, p1, p2);
}

// RVA 0x11DEB0; ??$RtlpGetApxContextPointers@PEAU_CONTEXT@@@@YAPEA_KPEAU_CONTEXT@@PEBU_AMD64_UNWIND_PARAMS@@@Z; PDB internal.
[[nodiscard]] inline void* global_RtlpGetApxContextPointers_struct__CONTEXT(void* p0, const void* p1) {
    using Fn = void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11DEB0U)));
    return target(p0, p1);
}

// RVA 0x11E994; ?RtlpWodSize@@YAKE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_RtlpWodSize(std::uint8_t p0) {
    using Fn = std::uint32_t (*)(std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11E994U)));
    return target(p0);
}

// RVA 0x126818; ?RtlpDecodeWodOpcode@@YAEE@Z; PDB internal.
[[nodiscard]] inline std::uint8_t global_RtlpDecodeWodOpcode(std::uint8_t p0) {
    using Fn = std::uint8_t (*)(std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x126818U)));
    return target(p0);
}

// RVA 0x12A1A0; ?SbFilterProcedure_RTL@@YAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_SbFilterProcedure_RTL(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x12A1A0U)));
    return target(p0);
}

// RVA 0x13F520; ??$InsertModuleFunctions@U_IMAGE_THUNK_DATA32@@K$0IAAAAAAA@@@YAJPEAU_IMPORTTABLEP_IMPORTTABLEP_SORTED_LIST_ENTRY@@PEAXPEAU_IMAGE_NT_HEADERS64@@PEFAU_IMAGE_IMPORT_DESCRIPTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_InsertModuleFunctions_struct__IMAGE_THUNK_DATA32__unsigned_long__-2147483648(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13F520U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x13F5E4; ??$InsertModuleFunctions@U_IMAGE_THUNK_DATA64@@_K$0?IAAAAAAAAAAAAAAA@@@YAJPEAU_IMPORTTABLEP_IMPORTTABLEP_SORTED_LIST_ENTRY@@PEAXPEAU_IMAGE_NT_HEADERS64@@PEFAU_IMAGE_IMPORT_DESCRIPTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_InsertModuleFunctions_struct__IMAGE_THUNK_DATA64__uint64_t__0(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13F5E4U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x14382C; ?RtlpOrAffinityEx@@YAKPEAU_KAFFINITY_EX@@00G@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_RtlpOrAffinityEx(void* p0, void* p1, void* p2, std::uint16_t p3) {
    using Fn = std::uint32_t (*)(void*, void*, void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14382CU)));
    return target(p0, p1, p2, p3);
}

// RVA 0x143948; ?RtlpSubtractAffinityEx@@YAKPEAU_KAFFINITY_EX@@00G@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_RtlpSubtractAffinityEx(void* p0, void* p1, void* p2, std::uint16_t p3) {
    using Fn = std::uint32_t (*)(void*, void*, void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x143948U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x143A34; ?RtlpXorAffinityEx@@YAKPEAU_KAFFINITY_EX@@00G@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_RtlpXorAffinityEx(void* p0, void* p1, void* p2, std::uint16_t p3) {
    using Fn = std::uint32_t (*)(void*, void*, void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x143A34U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x14E078; ??$RtlpSkipEpilogDescriptorsV3@PEAU_UNWIND_INFO_V3@@@@YAPEBEPEAU_UNWIND_INFO_V3@@@Z; PDB internal.
[[nodiscard]] inline const void* global_RtlpSkipEpilogDescriptorsV3_struct__UNWIND_INFO_V3(void* p0) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14E078U)));
    return target(p0);
}

} // namespace windissect_calls
