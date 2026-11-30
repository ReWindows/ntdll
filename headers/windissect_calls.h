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
if (live_timestamp != 1556944010U || rva >= image_size) return nullptr;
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
namespace windissect_calls { inline constexpr const char* expected_binary_sha256 = "cbf31857f0456576b7c09149e8a58df72491ae88b58afacbcd8acffe714cf3db"; }

// RVA 0xAC4B0; ?SbFilterProcedure_RTL@@YAPEAXPEAX@Z; PDB internal.
[[nodiscard]] inline void* global_SbFilterProcedure_RTL(void* p0) {
    using Fn = void* (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xAC4B0U)));
    return target(p0);
}

// RVA 0xDC00C; ??$InsertModuleFunctions@U_IMAGE_THUNK_DATA32@@K$0IAAAAAAA@@@YAJPEAU_IMPORTTABLEP_IMPORTTABLEP_SORTED_LIST_ENTRY@@PEAXPEAU_IMAGE_NT_HEADERS64@@PEFAU_IMAGE_IMPORT_DESCRIPTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_InsertModuleFunctions_struct__IMAGE_THUNK_DATA32__unsigned_long__-2147483648(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDC00CU)));
    return target(p0, p1, p2, p3);
}

// RVA 0xDC0CC; ??$InsertModuleFunctions@U_IMAGE_THUNK_DATA64@@_K$0?IAAAAAAAAAAAAAAA@@@YAJPEAU_IMPORTTABLEP_IMPORTTABLEP_SORTED_LIST_ENTRY@@PEAXPEAU_IMAGE_NT_HEADERS64@@PEFAU_IMAGE_IMPORT_DESCRIPTOR@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_InsertModuleFunctions_struct__IMAGE_THUNK_DATA64__uint64_t__0(void* p0, void* p1, void* p2, const void* p3) {
    using Fn = std::int32_t (*)(void*, void*, void*, const void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0xDC0CCU)));
    return target(p0, p1, p2, p3);
}

// RVA 0x100090; ??$RecurseValidate@PEAU_RESCDIRECTORY@@@@YAHPEAU_RESCDIRECTORY@@HPEAE@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_RecurseValidate_struct__RESCDIRECTORY(void* p0, std::int32_t p1, void* p2) {
    using Fn = std::int32_t (*)(void*, std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x100090U)));
    return target(p0, p1, p2);
}

// RVA 0x100270; ??$Validate@PEAU_RESCDIRECTORY@@PEAU_RESCDENTRY@@@@YAHPEAU_RESCDIRECTORY@@@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_Validate_struct__RESCDIRECTORY____struct__RESCDENTRY(void* p0) {
    using Fn = std::int32_t (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x100270U)));
    return target(p0);
}

// RVA 0x106124; ??$InitStack@H@@YAHPEAPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_InitStack_int(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x106124U)));
    return target(p0, p1);
}

// RVA 0x106124; ??$InitStack@I@@YAHPEAPEAXI@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_InitStack_unsigned_int(void* p0, std::uint32_t p1) {
    using Fn = std::int32_t (*)(void*, std::uint32_t);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x106124U)));
    return target(p0, p1);
}

// RVA 0x1061BC; ??$ReleaseStack@I@@YAXPEAX@Z; PDB internal.
inline void global_ReleaseStack_unsigned_int(void* p0) {
    using Fn = void (*)(void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x1061BCU)));
    target(p0);
}

// RVA 0x10620C; ??$StackPush@H@@YAHHPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_StackPush_int(std::int32_t p0, void* p1) {
    using Fn = std::int32_t (*)(std::int32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10620CU)));
    return target(p0, p1);
}

// RVA 0x10620C; ??$StackPush@I@@YAHIPEAX@Z; PDB internal.
[[nodiscard]] inline std::int32_t global_StackPush_unsigned_int(std::uint32_t p0, void* p1) {
    using Fn = std::int32_t (*)(std::uint32_t, void*);
    auto target = reinterpret_cast<Fn>(const_cast<void*>(require(0x10620CU)));
    return target(p0, p1);
}

} // namespace windissect_calls
