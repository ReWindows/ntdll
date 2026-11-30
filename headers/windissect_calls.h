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
if (live_timestamp != 4244996816U || rva >= image_size) return nullptr;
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
namespace windissect_calls { inline constexpr const char* expected_binary_sha256 = "310ab1433aee88a9f70122d9e1dc62e2612de2f78875f8145d8f7746692d9263"; }

// RVA 0x49490; ?Cleanup@?$RTL_BINARY_ARRAY@URTLP_FLS_SLOT@@$07$03@@SAXPEAU1@@Z; PDB internal.
inline void RTL_BINARY_ARRAY_struct_RTLP_FLS_SLOT__8__4__Cleanup(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x49490U)));
    target(p0);
}

// RVA 0x729C0; ?SlotFree@?$RTL_BINARY_ARRAY@URTLP_FLS_CALLBACK_ENTRY@@$07$03@@SAXPEAU1@K@Z; PDB internal.
inline void RTL_BINARY_ARRAY_struct_RTLP_FLS_CALLBACK_ENTRY__8__4__SlotFree(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x729C0U)));
    target(p0, p1);
}

// RVA 0xABC38; ?ChunkAllocate@?$RTL_BINARY_ARRAY@URTLP_FLS_CALLBACK_ENTRY@@$07$03@@SAPEAURTL_BINARY_ARRAY_CHUNK@1@PEAU1@K@Z; PDB internal.
[[nodiscard]] inline void* RTL_BINARY_ARRAY_struct_RTLP_FLS_CALLBACK_ENTRY__8__4__ChunkAllocate(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xABC38U)));
    return target(p0, p1);
}

// RVA 0xB9CF8; ??$RtlpVirtualPopShadowStack@PEAU_CONTEXT@@@@YAXPEAU_CONTEXT@@KK@Z; PDB internal.
inline void global_RtlpVirtualPopShadowStack_struct__CONTEXT(void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = void (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xB9CF8U)));
    target(p0, p1, p2);
}

// RVA 0xE8E9C; ??$RtlpVirtualPopShadowStack@PEAU_CONTEXT_FOR_STACKWALK@@@@YAXPEAU_CONTEXT_FOR_STACKWALK@@KK@Z; PDB internal.
inline void global_RtlpVirtualPopShadowStack_struct__CONTEXT_FOR_STACKWALK(void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = void (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xE8E9CU)));
    target(p0, p1, p2);
}

// RVA 0x11E080; ??$RtlpGetApxContextPointers@PEAU_CONTEXT@@@@YAPEA_KPEAU_CONTEXT@@PEBU_AMD64_UNWIND_PARAMS@@@Z; PDB internal.
[[nodiscard]] inline void* global_RtlpGetApxContextPointers_struct__CONTEXT(void* p0, const void* p1) {
    using Fn = void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11E080U)));
    return target(p0, p1);
}

// RVA 0x11EB64; ?RtlpWodSize@@YAKE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_RtlpWodSize(std::uint8_t p0) {
    using Fn = std::uint32_t (*)(std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11EB64U)));
    return target(p0);
}

// RVA 0x126A38; ?RtlpDecodeWodOpcode@@YAEE@Z; PDB internal.
[[nodiscard]] inline std::uint8_t global_RtlpDecodeWodOpcode(std::uint8_t p0) {
    using Fn = std::uint8_t (*)(std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x126A38U)));
    return target(p0);
}

// RVA 0x12A3C0; ?SbFilterProcedure_RTL@@YAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_SbFilterProcedure_RTL(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x12A3C0U)));
    return target(p0);
}

// RVA 0x13F740; ??$InsertModuleFunctions@U_IMAGE_THUNK_DATA32@@K$0IAAAAAAA@@@YAJPEAU_IMPORTTABLEP_IMPORTTABLEP_SORTED_LIST_ENTRY@@PEAXPEAU_IMAGE_NT_HEADERS64@@PEFAU_IMAGE_IMPORT_DESCRIPTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_InsertModuleFunctions_struct__IMAGE_THUNK_DATA32__unsigned_long__-2147483648(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13F740U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x13F804; ??$InsertModuleFunctions@U_IMAGE_THUNK_DATA64@@_K$0?IAAAAAAAAAAAAAAA@@@YAJPEAU_IMPORTTABLEP_IMPORTTABLEP_SORTED_LIST_ENTRY@@PEAXPEAU_IMAGE_NT_HEADERS64@@PEFAU_IMAGE_IMPORT_DESCRIPTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_InsertModuleFunctions_struct__IMAGE_THUNK_DATA64__uint64_t__0(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13F804U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x14394C; ?RtlpOrAffinityEx@@YAKPEAU_KAFFINITY_EX@@00G@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_RtlpOrAffinityEx(void* p0, void* p1, void* p2, std::uint16_t p3) {
    using Fn = std::uint32_t (*)(void*, void*, void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14394CU)));
    return target(p0, p1, p2, p3);
}

// RVA 0x143A68; ?RtlpSubtractAffinityEx@@YAKPEAU_KAFFINITY_EX@@00G@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_RtlpSubtractAffinityEx(void* p0, void* p1, void* p2, std::uint16_t p3) {
    using Fn = std::uint32_t (*)(void*, void*, void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x143A68U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x143B54; ?RtlpXorAffinityEx@@YAKPEAU_KAFFINITY_EX@@00G@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_RtlpXorAffinityEx(void* p0, void* p1, void* p2, std::uint16_t p3) {
    using Fn = std::uint32_t (*)(void*, void*, void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x143B54U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x14E198; ??$RtlpSkipEpilogDescriptorsV3@PEAU_UNWIND_INFO_V3@@@@YAPEBEPEAU_UNWIND_INFO_V3@@@Z; PDB internal.
[[nodiscard]] inline const void* global_RtlpSkipEpilogDescriptorsV3_struct__UNWIND_INFO_V3(void* p0) {
    using Fn = const void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14E198U)));
    return target(p0);
}

} // namespace windissect_calls
