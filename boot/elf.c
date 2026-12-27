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

#include "../include/boot/elf.h"
#include "../include/boot/libc/string.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool is_valid_elf64(const uint8_t *buf, size_t buf_size)
{
    if (!buf || buf_size < sizeof(elf64_header)) {
        return false;
    }

    if (memcmp(buf, "\177ELF", 4) != 0) {
        return false;
    }

    if (buf[EI_CLASS] != ELF_CLASS_64 || buf[EI_DATA] != ELF_DATA_LE) {
        return false;
    }

    elf64_header ehdr;
    memcpy(&ehdr, buf, sizeof(ehdr));

    if (ehdr.type != ELF_TYPE_EXEC || ehdr.machine != ELF_MACHINE_X86_64) {
        return false;
    }

    if (ehdr.ph_off == 0 || ehdr.ph_entry_sz != sizeof(elf64_program_header)) {
        return false;
    }

    if (ehdr.ph_off > buf_size || (buf_size - ehdr.ph_off) / ehdr.ph_entry_sz < ehdr.ph_entry_num) {
        return false;
    }

    return true;
}

uint64_t get_elf64_entry(const uint8_t *buf, size_t buf_size)
{
    if (!is_valid_elf64(buf, buf_size)) {
        return 0;
    }

    elf64_header ehdr;
    memcpy(&ehdr, buf, sizeof(ehdr));

    return ehdr.entry;
}
