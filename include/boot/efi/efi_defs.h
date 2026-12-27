/*
 * Copyright (c) 2026 Kash Hopkins
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#pragma once

#include "efi.h"
#include "efi_types.h"
#include "protocols/efi_con.h"
#include "protocols/efi_dev.h"
#include "protocols/efi_fs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct efi_table_header efi_table_header;
typedef struct efi_boot_services efi_boot_services;
typedef struct efi_system_table efi_system_table;

struct efi_table_header {
    uint64_t signature;
    uint32_t revision;
    uint32_t header_size;
    uint32_t cr_c32;
    uint32_t reserved;
};

typedef efi_status(EFI_API *efi_allocate_pages)(uint32_t *type, uint32_t memory_type, size_t pages,
                                               efi_physical_address *memory);

typedef efi_status(EFI_API *efi_free_pages)(efi_physical_address memory, size_t pages);

typedef efi_status(EFI_API *efi_get_memory_map)(size_t *memory_map_size, efi_memory_descriptor *memory_map, size_t *map_key,
                                               size_t descriptor_size, uint32_t descriptor_version);

typedef efi_status(EFI_API *efi_allocate_pool)(uint32_t pool_type, size_t size, void **buffer);

typedef efi_status(EFI_API *efi_free_pool)(void *buffer);

typedef efi_status(EFI_API *efi_locate_handle)(uint32_t search_type, efi_guid *protocol, void *search_key,
                                              size_t *buffer_size, efi_handle *buffer);

typedef efi_status(EFI_API *efi_locate_device_path)(efi_guid *protocol, efi_device_path_protocol **device_path,
                                                   void **interface);

typedef efi_status(EFI_API *efi_image_load)(bool boot_policy, efi_handle parent_image_handle,
                                           efi_device_path_protocol *device_path, void *source_buffer, size_t source_size,
                                           efi_handle *image_handle);

typedef efi_status(EFI_API *efi_image_unload)(efi_handle image_handle);

typedef efi_status(EFI_API *efi_exit_boot_services)(efi_handle image_handle, size_t map_key);

typedef efi_status(EFI_API *efi_open_protocol)(efi_handle handle, efi_guid *protocol, void **interface,
                                              efi_handle agent_handle, efi_handle controller_handle, uint32_t attributes);
struct efi_boot_services {
    efi_table_header hdr;
    void *raise_tpl;
    void *restore_tpl;

    efi_allocate_pages allocate_pages;
    efi_free_pages free_pages;
    efi_get_memory_map get_memory_map;
    efi_allocate_pool allocate_pool;
    efi_free_pool free_pool;

    void *create_event;
    void *set_timer;
    void *wait_for_event;
    void *signal_event;
    void *close_event;
    void *check_event;

    void *install_protocol_interface;
    void *reinstall_protocol_interface;
    void *uninstall_protocol_interface;
    void *handle_protocol;
    void *reserved;

    void *register_protocol_notify;
    efi_locate_handle locate_handle;
    efi_locate_device_path locate_device_path;
    void *install_configuration_table;

    efi_image_load load_image;
    void *start_image;
    void *exit;
    efi_image_unload unload_image;
    efi_exit_boot_services exit_boot_services;

    void *get_next_monotonic_count;
    void *stall;
    void *set_watchdog_timer;

    void *connect_controller;
    void *disconnect_controller;

    efi_file_protocol open_protocol;
    efi_file_protocol close_protocol;
    // ...
};

struct efi_system_table {
    efi_table_header hdr;
    uint16_t *firmware_vendor;
    uint32_t firmware_revision;
    efi_handle console_in_handle;
    efi_simple_text_input_protocol *con_in;
    efi_handle  console_out_handle;
    efi_simple_text_output_protocol *con_out;
    void *standard_error_handle;
    void *std_err;
    void *runtime_services;
    efi_boot_services *boot_services;
    // ...
};
