// SPDX-License-Identifier: GPL-3.0-or-later
#include <assert.h>
#include <stdarg.h>

#include "../xbox360/detour.c"

u32 XaDetourPatch(u32 context) { (void)context; return 0; }
u32 xa_trampolines[TRAMPOLINES * DETOUR_TRAMPOLINE_WORDS];
void xa_log(const char *fmt, ...) { (void)fmt; }

static void *fake_ipi(void *function, u32 context)
{
	(void)function;
	uintptr_t high = (uintptr_t)&context & 0xffffffff00000000ULL;
	XaDetourPatchC((void *)(high | context));
	return NULL;
}

int main(void)
{
	u32 target[4] = { 0x7c0802a6, 0x90010004, 0x80010004, 0x7c0803a6 };
	u32 original[4];
	u32 hook = 0x91500000;

	memcpy(original, target, sizeof(original));
	assert(detour_install(&(struct detour){ 0 }, "test", target, &hook) == -XA_ENODEV);
	assert(!memcmp(target, original, sizeof(original)));

	detour_init(fake_ipi);
	struct detour d = { 0 };
	assert(detour_install(&d, "test", target, &hook) == 0);
	assert(target[0] != original[0]);
	assert(d.trampoline != NULL);
	detour_remove(&d);
	assert(!memcmp(target, original, sizeof(original)));
	return 0;
}
