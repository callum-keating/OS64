/*
 * ________________________________________________________________________________________________________________________________________________________________________________________________
 *
 *                                      VIRTUAL MEMORY MANAGER
 * This is the virtual memory manager.
 * It maps and unmaps virtual memory by filling in the Page tables (PML4, PDPT, PD, PT)
 * Since this is a 64 bit system it will use a PML4
 * Current design will not account for userspace and will instead be focused around a single PML4
 * It uses frames outputted by the PMM
 * For the initial write of the page tables the [limine HHDM](https://github.com/limine-bootloader/limine-protocol/blob/trunk/PROTOCOL.md#hhdm-higher-half-direct-map-feature)
 * After the inital paging structure has been made it uses 
 * Will use hhdm
 * ________________________________________________________________________________________________________________________________________________________________________________________________
*/
#include "memory/vmm.h"
#include "limine.h"
#include "memory/pmm.h"
#include "memory/addr.h"
#include "log.h"
#include <stdint.h>
#include <stddef.h>
#include "limine/boot_data.h"

uint64_t hhdm = 0;
uint64_t *pml4;

void vmm_map_default_pages() {
    pml4 = (uint64_t *)(pmm_alloc_frame() + hhdm);
    logf("pml4 will be at %p in virtual memory. Mapping now\n", pml4);
    for (int i = 0; i < 256; i++) {
        pml4[i] = 0;
    }
    logf("Zeroed pml4\n");
}

void vmm_init(void) {
    hhdm = boot_data_get_hhdm_response()->offset;
    logf("hhdm var is set to %p\n", hhdm);
    vmm_map_default_pages();
}

void vmm_map_new_pts(void) {

};
