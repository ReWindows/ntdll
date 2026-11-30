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
if (live_timestamp != 1183456242U || rva >= image_size) return nullptr;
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
namespace windissect_calls { inline constexpr const char* expected_binary_sha256 = "b9fe6b85c174db6bcaf0da9961b9247fc79f0757db3401aa3184e80be339cb75"; }

// RVA 0x685A4; ?RtlpFlsAlloc@@YAJPEAU_RTLP_FLS_CONTEXT@@PEAU_RTLP_FLS_THREAD_CONTEXT@@P6AXPEAX@ZPEAK@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RtlpFlsAlloc(void* p0, void* p1, void* p2, void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x685A4U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x686F0; ?SlotAllocate@?$RTL_BINARY_ARRAY@URTLP_FLS_CALLBACK_ENTRY@@$07$03@@SAKPEAU1@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t RTL_BINARY_ARRAY_struct_RTLP_FLS_CALLBACK_ENTRY__8__4__SlotAllocate(void* p0) {
    using Fn = std::uint32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x686F0U)));
    return target(p0);
}

// RVA 0x6ADF4; ?RtlpFlsDataCleanup@@YAXPEAU_RTLP_FLS_CONTEXT@@PEAU_RTLP_FLS_DATA@@K@Z; PDB internal.
inline void global_RtlpFlsDataCleanup(void* p0, void* p1, std::uint32_t p2) {
    using Fn = void (*)(void*, void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x6ADF4U)));
    target(p0, p1, p2);
}

// RVA 0x73FE0; ?RtlpFlsFree@@YAJPEAU_RTLP_FLS_CONTEXT@@K@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RtlpFlsFree(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x73FE0U)));
    return target(p0, p1);
}

// RVA 0x7419C; ?SlotFree@?$RTL_BINARY_ARRAY@URTLP_FLS_CALLBACK_ENTRY@@$07$03@@SAXPEAU1@K@Z; PDB internal.
inline void RTL_BINARY_ARRAY_struct_RTLP_FLS_CALLBACK_ENTRY__8__4__SlotFree(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x7419CU)));
    target(p0, p1);
}

// RVA 0x84AE0; ?SbFilterProcedure_RTL@@YAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_SbFilterProcedure_RTL(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x84AE0U)));
    return target(p0);
}

// RVA 0x9B50C; ?ChunkAllocate@?$RTL_BINARY_ARRAY@URTLP_FLS_SLOT@@$07$03@@SAPEAURTL_BINARY_ARRAY_CHUNK@1@PEAU1@K@Z; PDB internal.
[[nodiscard]] inline void* RTL_BINARY_ARRAY_struct_RTLP_FLS_SLOT__8__4__ChunkAllocate(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B50CU)));
    return target(p0, p1);
}

// RVA 0x9B598; ?Cleanup@?$RTL_BINARY_ARRAY@URTLP_FLS_SLOT@@$07$03@@SAXPEAU1@@Z; PDB internal.
inline void RTL_BINARY_ARRAY_struct_RTLP_FLS_SLOT__8__4__Cleanup(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B598U)));
    target(p0);
}

// RVA 0x9B5E4; ?IsEmpty@RTLP_FLS_CALLBACK_ENTRY@@SA_NPEAU1@@Z; PDB internal.
[[nodiscard]] inline bool RTLP_FLS_CALLBACK_ENTRY_IsEmpty(void* p0) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x9B5E4U)));
    return target(p0);
}

// RVA 0xDE428; ?RtlpFlsCloneComplete@@YAXPEAU_RTLP_FLS_CONTEXT@@K@Z; PDB internal.
inline void global_RtlpFlsCloneComplete(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDE428U)));
    target(p0, p1);
}

// RVA 0xDE4D0; ?RtlpFlsClonePrepare@@YAXPEAU_RTLP_FLS_CONTEXT@@@Z; PDB internal.
inline void global_RtlpFlsClonePrepare(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDE4D0U)));
    target(p0);
}

// RVA 0xDE580; ?RtlpFlsInitialize@@YAXPEAU_RTLP_FLS_CONTEXT@@@Z; PDB internal.
inline void global_RtlpFlsInitialize(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDE580U)));
    target(p0);
}

// RVA 0xDF3D0; ??$InsertModuleFunctions@U_IMAGE_THUNK_DATA32@@K$0IAAAAAAA@@@YAJPEAU_IMPORTTABLEP_IMPORTTABLEP_SORTED_LIST_ENTRY@@PEAXPEAU_IMAGE_NT_HEADERS64@@PEFAU_IMAGE_IMPORT_DESCRIPTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_InsertModuleFunctions_struct__IMAGE_THUNK_DATA32__unsigned_long__-2147483648(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDF3D0U)));
    return target(p0, p1, p2, p3);
}

// RVA 0xDF490; ??$InsertModuleFunctions@U_IMAGE_THUNK_DATA64@@_K$0?IAAAAAAAAAAAAAAA@@@YAJPEAU_IMPORTTABLEP_IMPORTTABLEP_SORTED_LIST_ENTRY@@PEAXPEAU_IMAGE_NT_HEADERS64@@PEFAU_IMAGE_IMPORT_DESCRIPTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_InsertModuleFunctions_struct__IMAGE_THUNK_DATA64__uint64_t__0(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDF490U)));
    return target(p0, p1, p2, p3);
}

} // namespace windissect_calls
