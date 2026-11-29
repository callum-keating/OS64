/*
 * ________________________________________________________________________________________________
 *
 *                                      VIRTUAL MEMORY MANAGER
 * This is the virtual memory manager.
 * It maps and unmaps virtual memory by filling in the Page tables (PML4, PDPT, PD, PT)
 * Since this is a 64 bit system it will use a PML4
 * Current design will not account for userspace and will instead be focused around a single PML4
 * It uses frames outputted by the PMM
 * For the initial write of the page tables the [limine HHDM](https://github.com/limine-bootloader/limine-protocol/blob/trunk/PROTOCOL.md#hhdm-higher-half-direct-map-feature)
 * After the inital paging structure has been made it uses 
 * Entry 510 will be the recursive entry
 * ________________________________________________________________________________________________
*/
#include "memory/vmm.h"
#include "memory/pmm.h"
#include "memory/addr.h"
#include "log.h"
#include <stdint.h>
#include <stddef.h>

void vmm_init(void) {

}

int vmm_map_page(uint64_t virt, uint64_t phys, uint64_t flags) {

}

void vmm_unmap_page(uint64_t virt) {

}

uint64_t vmm_get_phys(uint64_t virt) {

}
