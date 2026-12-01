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
#include "hcf.h"
#include "limine.h"
#include "memory/pmm.h"
#include "memory/addr.h"
#include "log.h"
#include "limine/boot_data.h"
#include <stdint.h>
#include <stddef.h>

#define PAGE_ADDRESS 0x000FFFFFFFFFF000ULL

uint64_t *pml4;

int isPresent(uint64_t page) {
    if ((page & 1) == 1)
        return 1;
    return 0;
}

void zeroPageTable(uint64_t *page_table) {
    for (int i = 0; i < 512; i++) {
        page_table[i] = 0;
    }
}

uint64_t *create_page_table() {
    uint64_t *table = (uint64_t *)(pmm_alloc_frame() + hhdm_offset);

    zeroPageTable(table);

    return table;
}

uint64_t *getAddress(uint64_t entry) {
    uint64_t physical_address = entry & PAGE_ADDRESS;
    return (uint64_t *)(physical_address + hhdm_offset);
}

void create_page(uint64_t *page, uint64_t page_index, uint64_t physical_address) {
    logf("Mapping page\n");
    // set to present
    page[page_index] = 1;

    // make R/W
    page[page_index] |= 1ULL << 1;
    // enable write through caching
    page[page_index] |= 1ULL << 3;

    // if something ever breaks its probably here
    // because this assumes 48 bit physical address length
    page[page_index] |= physical_address & PAGE_ADDRESS;
}

uint64_t *get_or_create_table(uint64_t *parent, uint64_t index) {
    if (isPresent(parent[index])) {
        return getAddress(parent[index]);
    }

    uint64_t *new_table = create_page_table();
    uint64_t physical = (uint64_t)new_table - hhdm_offset;
    parent[index] = (physical & PAGE_ADDRESS) | 0x3;
    return new_table;
}

int map_page(uint64_t virtual_address, uint64_t physical_address) {
    uint64_t pml4_index = (virtual_address >> 39) & 0x1FF;
    uint64_t pdpt_index = (virtual_address >> 30) & 0x1FF;
    uint64_t pd_index   = (virtual_address >> 21) & 0x1FF;
    uint64_t pt_index   = (virtual_address >> 12) & 0x1FF;

    uint64_t *pdpt = get_or_create_table(pml4, pml4_index);
    uint64_t *pd = get_or_create_table(pdpt, pdpt_index);
    uint64_t *pt = get_or_create_table(pd, pd_index);

    pt[pt_index] = (physical_address & PAGE_ADDRESS) | 0x3;
};

void map_hhdm_page(uint64_t physical_address) {
    map_page(physical_address + hhdm_offset, physical_address);
};

void map_hhdm_pages() {
    logf("mapping default pages now\n");
    for (int byte = 0; byte < bitmap.length; byte++) {
        for (int bit = 0; bit < 8; bit++) {
            if (!((bitmap.location[byte] >> bit) & 0x1))
                continue;
            uint64_t physical_address = (byte * 8 + bit) * PAGE_SIZE;
            map_hhdm_page(physical_address);
        }
    }
}

void map_kernel_pages() {
    struct limine_memmap_response *memmap = boot_data_get_memmap_response();
}

void vmm_init(void) {
    pml4 = create_page_table();
    logf("pml4 will be at %p in virtual memory. Mapping now\n", pml4);
    zeroPageTable(pml4);
    map_hhdm_pages();
    map_kernel_pages();
    vmm_switch_to_new_pts();
}

void vmm_switch_to_new_pts() {
    uint64_t pml4_physical = (uint64_t)pml4 - hhdm_offset;

    asm volatile(
        "mov %0, %%cr3"
        :
        : "r"(pml4_physical)
        : "memory"
    );
}
