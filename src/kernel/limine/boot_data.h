#pragma once
#include "limine.h"

void boot_data_perform_checks();
struct limine_framebuffer_response *boot_data_get_framebuffer_response();
struct limine_rsdp_response *boot_data_get_rsdp_response();
struct limine_hhdm_response *boot_data_get_hhdm_response();
struct limine_memmap_response *boot_data_get_memmap_response();
struct limine_executable_address_response *boot_data_get_executable_address_response(void);
struct limine_paging_mode_response *boot_data_get_paging_mode_response(void);
struct limine_executable_cmdline_response *boot_data_get_executable_cmdline_response(void);
struct limine_executable_file_response *boot_data_get_executable_file_response(void);
