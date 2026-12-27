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

typedef struct efi_simple_text_input_protocol efi_simple_text_input_protocol;
typedef struct efi_simple_text_output_protocol efi_simple_text_output_protocol;

typedef struct {
    uint16_t scan_code;
    uint16_t unicode_char;
} efi_input_key;

typedef efi_status(EFI_API *efi_input_reset)(efi_simple_text_input_protocol *this, bool extended_verification);

typedef efi_status(EFI_API *efi_input_read_key)(efi_simple_text_input_protocol *this, efi_input_key *key);

struct efi_simple_text_input_protocol {
    efi_input_reset reset;
    efi_input_read_key read_key_stroke;
    efi_event wait_for_key;
};

typedef efi_status(EFI_API *efi_text_reset)(efi_simple_text_output_protocol *this, bool extended_verification);

typedef efi_status(EFI_API *efi_text_string)(efi_simple_text_output_protocol *this, uint16_t *string);

typedef efi_status(EFI_API *efi_text_test_string)(efi_simple_text_output_protocol *this, uint16_t *string);

typedef efi_status(EFI_API *efi_text_query_mode)(efi_simple_text_output_protocol *this, size_t mode_number,
                                                     size_t *columns, size_t *rows);

typedef efi_status(EFI_API *efi_text_set_mode)(efi_simple_text_output_protocol *this, size_t mode_number);

typedef efi_status(EFI_API *efi_text_set_attribute)(efi_simple_text_output_protocol *this, size_t attribute);

typedef efi_status(EFI_API *efi_text_clear_screen)(efi_simple_text_output_protocol *this);

struct efi_simple_text_output_protocol {
    efi_text_reset reset;
    efi_text_string output_string;
    efi_text_test_string test_string;
    efi_text_query_mode query_mode;
    efi_text_set_mode set_mode;
    efi_text_set_attribute set_attribute;
    efi_text_clear_screen clear_screen;
    // ...
};