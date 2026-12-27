/*
 * Copyright (c) 2026 Kash Hopkins
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to
 * deal in the Software without restriction, including without limitation the
 * rights to use, copy, modify, merge, publish, distribute, sublicense, and/or
 * sell copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS
 * IN THE SOFTWARE.
 */

#pragma once

#include "../efi_types.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct efi_file_protocol efi_file_protocol;
typedef struct efi_simple_file_system_protocol efi_simple_file_system_protocol;

typedef efi_status(EFI_API *efi_file_open)(efi_file_protocol *this, efi_file_protocol **new_handle, uint16_t *file_name,
                                           uint64_t open_mode, uint64_t attributes);

typedef efi_status(EFI_API *efi_file_close)(efi_file_protocol *this);

typedef efi_status(EFI_API *efi_file_delete)(efi_file_protocol *this);

typedef efi_status(EFI_API *efi_file_read)(efi_file_protocol *this, size_t *buffer_size, void *buffer);

struct efi_file_protocol {
    uint64_t revision;
    efi_file_open open;
    efi_file_close close;
    efi_file_delete delete;
    efi_file_read read;
    // ...
};

typedef efi_status(EFI_API *efi_simple_file_system_protocol_open_volume)(efi_simple_file_system_protocol *this,
                                                                         efi_file_protocol **root);

struct efi_simple_file_system_protocol {
    uint64_t revision;
    efi_simple_file_system_protocol_open_volume open_volume;
};