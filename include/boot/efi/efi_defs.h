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

typedef struct EfiTableHeader EfiTableHeader;
typedef struct EfiBootServices EfiBootServices;
typedef struct EfiSystemTable EfiSystemTable;

struct EfiTableHeader {
  uint64_t Signature;
  uint32_t Revision;
  uint32_t HeaderSize;
  uint32_t CRC32;
  uint32_t Reserved;
};

typedef EfiStatus(EFI_API *EfiAllocatePages)(uint32_t *Type,
                                             uint32_t MemoryType, size_t Pages,
                                             EfiPhysicalAddress *Memory);

typedef EfiStatus(EFI_API *EfiFreePages)(EfiPhysicalAddress Memory,
                                         size_t Pages);

typedef EfiStatus(EFI_API *EfiGetMemoryMap)(size_t *MemoryMapSize,
                                            EfiMemoryDescriptor *MemoryMap,
                                            size_t *MapKey,
                                            size_t DescriptorSize,
                                            uint32_t DescriptorVersion);

typedef EfiStatus(EFI_API *EfiAllocatePool)(uint32_t PoolType, size_t Size,
                                            void **Buffer);

typedef EfiStatus(EFI_API *EfiFreePool)(void *Buffer);

typedef EfiStatus(EFI_API *EfiLocateHandle)(uint32_t SearchType,
                                            EfiGuid *Protocol, void *SearchKey,
                                            size_t *BufferSize,
                                            EfiHandle *Buffer);

typedef EfiStatus(EFI_API *EfiLocateDevicePath)(
    EfiGuid *Protocol, EfiDevicePathProtocol **DevicePath, void **Interface);

typedef EfiStatus(EFI_API *EfiImageLoad)(bool BootPolicy,
                                         EfiHandle ParentImageHandle,
                                         EfiDevicePathProtocol *DevicePath,
                                         void *SourceBuffer, size_t SourceSize,
                                         EfiHandle *ImageHandle);

typedef EfiStatus(EFI_API *EfiImageUnload)(EfiHandle ImageHandle);

typedef EfiStatus(EFI_API *EfiExitBootServices)(EfiHandle ImageHandle,
                                                size_t MapKey);

typedef EfiStatus(EFI_API *EfiOpenProtocol)(EfiHandle Handle, EfiGuid *Protocol,
                                            void **Interface,
                                            EfiHandle AgentHandle,
                                            EfiHandle ControllerHandle,
                                            uint32_t Attributes);

struct EfiBootServices {
  EfiTableHeader Hdr;
  void *RaiseTPL;
  void *RestoreTPL;

  EfiAllocatePages AllocatePages;
  EfiFreePages FreePages;
  EfiGetMemoryMap GetMemoryMap;
  EfiAllocatePool AllocatePool;
  EfiFreePool FreePool;

  void *CreateEvent;
  void *SetTimer;
  void *WaitForEvent;
  void *SignalEvent;
  void *CloseEvent;
  void *CheckEvent;

  void *InstallProtocolInterface;
  void *ReinstallProtocolInterface;
  void *UninstallProtocolInterface;
  void *HandleProtocol;
  void *Reserved;

  void *RegisterProtocolNotify;
  EfiLocateHandle LocateHandle;
  EfiLocateDevicePath LocateDevicePath;
  void *InstallConfigurationTable;

  EfiImageLoad LoadImage;
  void *StartImage;
  void *Exit;
  EfiImageUnload UnloadImage;
  EfiExitBootServices ExitBootServices;

  void *GetNextMonotonicCount;
  void *Stall;
  void *SetWatchdogTimer;

  void *ConnectController;
  void *DisconnectController;

  EfiFileProtocol OpenProtocol;
  EfiFileProtocol CloseProtocol;
  // ...
};

struct EfiSystemTable {
  EfiTableHeader Hdr;
  uint16_t *FirmwareVendor;
  uint32_t FirmwareRevision;
  EfiHandle ConsoleInHandle;
  EfiSimpleTextInputProtocol *ConIn;
  EfiHandle ConsoleOutHandle;
  EfiSimpleTextOutputProtocol *ConOut;
  void *StandardErrorHandle;
  void *StdErr;
  void *RuntimeServices;
  EfiBootServices *BootServices;
  // ...
};