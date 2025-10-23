/*
 * SPLATSTORM X - PS2 Function Stubs
 * Minimal implementations for missing PS2SDK functions
 */

#include "splatstorm_x.h"

// GS Functions
void GS_SET_CSR(u32 value) {
    // Write to GS CSR register
    *(volatile u32*)0x12001000 = value;
}

u64 GS_SETREG_FRAME_1(u32 fbp, u32 fbw, u32 psm, u32 fbmsk) {
    // Create GS FRAME register value
    return ((u64)fbp) | (((u64)fbw) << 16) | (((u64)psm) << 24) | (((u64)fbmsk) << 32);
}

// VU Functions
void vu0_reset(void) {
    // Reset VU0 via VIF0
    *(volatile u32*)0x10003800 = 0x02;  // VIF0_FBRST
}

void vu1_reset(void) {
    // Reset VU1 via VIF1
    *(volatile u32*)0x10003C00 = 0x02;  // VIF1_FBRST
}

void vu0_upload_microcode(u32* start, u32* end) {
    // Upload microcode to VU0 memory
    u32 size = (u32)end - (u32)start;
    u32* vu0_mem = (u32*)0x11004000;  // VU0 memory base
    
    u32 i;
    for (i = 0; i < size / 4; i++) {
        vu0_mem[i] = start[i];
    }
}

void vu1_upload_microcode(u32* start, u32* end) {
    // Upload microcode to VU1 memory
    u32 size = (u32)end - (u32)start;
    u32* vu1_mem = (u32*)0x11008000;  // VU1 memory base
    
    u32 j;
    for (j = 0; j < size / 4; j++) {
        vu1_mem[j] = start[j];
    }
}

// SIF Functions
int SifIopReset(const char* arg, int mode) {
    // Reset IOP - simplified implementation
    *(volatile u32*)0x1000F000 = 0x01;  // IOP reset
    return 1;
}

int SifIopSync(void) {
    // Wait for IOP sync - simplified implementation
    volatile u32* iop_status = (volatile u32*)0x1000F004;
    while (*iop_status & 0x01) {
        // Wait for IOP ready
    }
    return 1;
}