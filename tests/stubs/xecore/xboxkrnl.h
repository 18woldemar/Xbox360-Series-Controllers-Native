#pragma once
#include <stddef.h>
#include <stdint.h>

typedef void *HANDLE;
#define ERROR_SUCCESS 0
#define ERROR_DEVICE_NOT_CONNECTED 1167
#define ERROR_INVALID_PARAMETER 87

long XexGetModuleHandle(const char *name, HANDLE *module);
long XexGetProcedureAddress(HANDLE module, uint32_t ordinal, void *address);
int ExCreateThread(HANDLE *thread, uint32_t stack, uint32_t *tid, void *reserved,
		   void *start, void *context, uint32_t flags);
void ExTerminateThread(uint32_t code);

void XeCryptRandom(void *buf, int len);
void KeDelayExecutionThread(int mode, int alertable, int64_t *interval);
void KeQuerySystemTime(int64_t *time);
void *ExAllocatePool(size_t size);
void ExFreePool(void *p);
