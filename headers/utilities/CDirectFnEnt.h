#pragma once
#include "../windissect_forwards.h"

// Reconstructed from ntdll.dll by Windissect. 3 member(s).
class CDirectFnEnt {
public:
    // Category: Method | Source: PDB Internal
    // Symbol: ?ChainUp@CDirectFnEnt@@QEAA_NXZ
    bool ChainUp();
    // Category: Accessor | Source: PDB Internal
    // Symbol: ?GetExceptionHandler@CDirectFnEnt@@QEAA_NKPEAP6A?AW4_EXCEPTION_DISPOSITION@@PEAU_EXCEPTION_RECORD@@PEAXPEAU_CONTEXT@@1@ZPEAPEAX@Z
    bool GetExceptionHandler(unsigned long, int ( * *)(_EXCEPTION_RECORD *, void *, _CONTEXT *, void *), void * *);
private:
    // Category: Method | Source: PDB Internal
    // Symbol: ?AttachFnEntData@CDirectFnEnt@@AEAAXPEBU_IMAGE_RUNTIME_FUNCTION_ENTRY@@_K@Z
    void AttachFnEntData(_IMAGE_RUNTIME_FUNCTION_ENTRY const *, uint64_t);
};
