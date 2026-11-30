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
if (live_timestamp != 4248150227U || rva >= image_size) return nullptr;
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
namespace windissect_calls { inline constexpr const char* expected_binary_sha256 = "e94c5435200cd3f28329e1bd190995e6f5f5a3fbc4627c2ff5592f85743fc73b"; }

// RVA 0x788EC; ?SlotFree@?$RTL_BINARY_ARRAY@URTLP_FLS_CALLBACK_ENTRY@@$07$03@@SAXPEAU1@K@Z; PDB internal.
inline void RTL_BINARY_ARRAY_struct_RTLP_FLS_CALLBACK_ENTRY__8__4__SlotFree(void* p0, std::uint32_t p1) {
    using Fn = void (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x788ECU)));
    target(p0, p1);
}

// RVA 0x88F30; ?Cleanup@?$RTL_BINARY_ARRAY@URTLP_FLS_SLOT@@$07$03@@SAXPEAU1@@Z; PDB internal.
inline void RTL_BINARY_ARRAY_struct_RTLP_FLS_SLOT__8__4__Cleanup(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x88F30U)));
    target(p0);
}

// RVA 0xA4128; ?ChunkAllocate@?$RTL_BINARY_ARRAY@URTLP_FLS_CALLBACK_ENTRY@@$07$03@@SAPEAURTL_BINARY_ARRAY_CHUNK@1@PEAU1@K@Z; PDB internal.
[[nodiscard]] inline void* RTL_BINARY_ARRAY_struct_RTLP_FLS_CALLBACK_ENTRY__8__4__ChunkAllocate(void* p0, std::uint32_t p1) {
    using Fn = void* (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xA4128U)));
    return target(p0, p1);
}

// RVA 0xFBB64; ??$RtlpVirtualPopShadowStack@PEAU_CONTEXT_FOR_STACKWALK@@@@YAXPEAU_CONTEXT_FOR_STACKWALK@@KK@Z; PDB internal.
inline void global_RtlpVirtualPopShadowStack_struct__CONTEXT_FOR_STACKWALK(void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = void (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xFBB64U)));
    target(p0, p1, p2);
}

// RVA 0x118998; ??$RtlpVirtualPopShadowStack@PEAU_CONTEXT@@@@YAXPEAU_CONTEXT@@KK@Z; PDB internal.
inline void global_RtlpVirtualPopShadowStack_struct__CONTEXT(void* p0, std::uint32_t p1, std::uint32_t p2) {
    using Fn = void (*)(void*, std::uint32_t, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x118998U)));
    target(p0, p1, p2);
}

// RVA 0x11B9A0; ??$RtlpGetApxContextPointers@PEAU_CONTEXT@@@@YAPEA_KPEAU_CONTEXT@@PEBU_AMD64_UNWIND_PARAMS@@@Z; PDB internal.
[[nodiscard]] inline void* global_RtlpGetApxContextPointers_struct__CONTEXT(void* p0, const void* p1) {
    using Fn = void* (*)(void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x11B9A0U)));
    return target(p0, p1);
}

// RVA 0x121BF4; ?RtlpWodSize@@YAKE@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_RtlpWodSize(std::uint8_t p0) {
    using Fn = std::uint32_t (*)(std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x121BF4U)));
    return target(p0);
}

// RVA 0x122870; ?RtlpDecodeWodOpcode@@YAEE@Z; PDB internal.
[[nodiscard]] inline std::uint8_t global_RtlpDecodeWodOpcode(std::uint8_t p0) {
    using Fn = std::uint8_t (*)(std::uint8_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x122870U)));
    return target(p0);
}

// RVA 0x125BA0; ?SbFilterProcedure_RTL@@YAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_SbFilterProcedure_RTL(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x125BA0U)));
    return target(p0);
}

// RVA 0x12E8AC; ?_HandleError@_GsFailureOnError@__gshandler_internal@@SAXXZ; PDB internal.
inline void GsFailureOnError__HandleError() {
    using Fn = void (*)();
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x12E8ACU)));
    target();
}

// RVA 0x13BF80; ??$InsertModuleFunctions@U_IMAGE_THUNK_DATA32@@K$0IAAAAAAA@@@YAJPEAU_IMPORTTABLEP_IMPORTTABLEP_SORTED_LIST_ENTRY@@PEAXPEAU_IMAGE_NT_HEADERS64@@PEFAU_IMAGE_IMPORT_DESCRIPTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_InsertModuleFunctions_struct__IMAGE_THUNK_DATA32__unsigned_long__-2147483648(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13BF80U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x13C028; ??$InsertModuleFunctions@U_IMAGE_THUNK_DATA64@@_K$0?IAAAAAAAAAAAAAAA@@@YAJPEAU_IMPORTTABLEP_IMPORTTABLEP_SORTED_LIST_ENTRY@@PEAXPEAU_IMAGE_NT_HEADERS64@@PEFAU_IMAGE_IMPORT_DESCRIPTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_InsertModuleFunctions_struct__IMAGE_THUNK_DATA64__uint64_t__0(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13C028U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x13CAC0; ?RtlInitializeContext@@YAXPEAXPEAU_CONTEXT@@000@Z; PE export.
inline void global_RtlInitializeContext(void* p0, void* p1, void* p2, void* p3, void* p4) {
    using Fn = void (*)(void*, void*, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x13CAC0U)));
    target(p0, p1, p2, p3, p4);
}

// RVA 0x140BBC; ?RtlpOrAffinityEx@@YAKPEAU_KAFFINITY_EX@@00G@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_RtlpOrAffinityEx(void* p0, void* p1, void* p2, std::uint16_t p3) {
    using Fn = std::uint32_t (*)(void*, void*, void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x140BBCU)));
    return target(p0, p1, p2, p3);
}

// RVA 0x140C8C; ?RtlpSubtractAffinityEx@@YAKPEAU_KAFFINITY_EX@@00G@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_RtlpSubtractAffinityEx(void* p0, void* p1, void* p2, std::uint16_t p3) {
    using Fn = std::uint32_t (*)(void*, void*, void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x140C8CU)));
    return target(p0, p1, p2, p3);
}

// RVA 0x140D58; ?RtlpXorAffinityEx@@YAKPEAU_KAFFINITY_EX@@00G@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_RtlpXorAffinityEx(void* p0, void* p1, void* p2, std::uint16_t p3) {
    using Fn = std::uint32_t (*)(void*, void*, void*, std::uint16_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x140D58U)));
    return target(p0, p1, p2, p3);
}

// RVA 0x1469C4; ?RtlpGetLegacyContextLength2@@YAXKPEAK0PEAU_XSTATE_CONFIGURATION@@@Z; PDB internal.
inline void global_RtlpGetLegacyContextLength2(std::uint32_t p0, void* p1, void* p2, void* p3) {
    using Fn = void (*)(std::uint32_t, void*, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1469C4U)));
    target(p0, p1, p2, p3);
}

// RVA 0x14A790; ??$RtlpLocateTargetContextExXStateChunk@VCDirectMemoryAccessors@@@@YAPEAXPEBU_CONTEXT_EX@@PEBU_AMD64_UNWIND_PARAMS@@@Z; PDB internal.
[[nodiscard]] inline void* global_RtlpLocateTargetContextExXStateChunk_class_CDirectMemoryAccessors(const void* p0, const void* p1) {
    using Fn = void* (*)(const void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14A790U)));
    return target(p0, p1);
}

// RVA 0x14E03C; ??$RtlpxLookupPrimaryFunctionEntry@VCDirectFnEnt@@@@YAXAEAVCDirectFnEnt@@@Z; PDB internal.
inline void global_RtlpxLookupPrimaryFunctionEntry_class_CDirectFnEnt(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14E03CU)));
    target(p0);
}

// RVA 0x14E194; ??$RtlpxTrivialFunction@VCDirectFnEnt@@@@YAKAEBVCDirectFnEnt@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_RtlpxTrivialFunction_class_CDirectFnEnt(const void* p0) {
    using Fn = std::uint32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14E194U)));
    return target(p0);
}

// RVA 0x14FA04; ?ChainUp@CDirectFnEnt@@QEAA_NXZ; PDB internal.
[[nodiscard]] inline bool CDirectFnEnt_ChainUp(void* self) {
    using Fn = bool (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14FA04U)));
    return target(self);
}

// RVA 0x14FA4C; ?GetExceptionHandler@CDirectFnEnt@@QEAA_NKPEAP6A?AW4_EXCEPTION_DISPOSITION@@PEAU_EXCEPTION_RECORD@@PEAXPEAU_CONTEXT@@1@ZPEAPEAX@Z; PDB internal.
[[nodiscard]] inline bool CDirectFnEnt_GetExceptionHandler(void* self, std::uint32_t p0, void* p1, void* p2) {
    using Fn = bool (*)(void*, std::uint32_t, void*, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14FA4CU)));
    return target(self, p0, p1, p2);
}

// RVA 0x14FAB8; ?RtlpGetSizeOfPrologV3@@YAKPEBUUNWIND_INFO_V3@@@Z; PDB internal.
[[nodiscard]] inline std::uint32_t global_RtlpGetSizeOfPrologV3(const void* p0) {
    using Fn = std::uint32_t (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14FAB8U)));
    return target(p0);
}

// RVA 0x14FAD8; ?RtlpSkipEpilogDescriptorsV3@@YAPEBEPEBUUNWIND_INFO_V3@@@Z; PDB internal.
[[nodiscard]] inline const void* global_RtlpSkipEpilogDescriptorsV3(const void* p0) {
    using Fn = const void* (*)(const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x14FAD8U)));
    return target(p0);
}

} // namespace windissect_calls
