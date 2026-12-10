// SPDX-License-Identifier: GPL-3.0-or-later
#include <assert.h>

#define BARRIER() __asm__ __volatile__("" ::: "memory")
#include "../xbox360/platform_360.c"

void *ExAllocatePool(size_t size) { (void)size; return NULL; }
void ExFreePool(void *p) { (void)p; }

int main(void)
{
	u8 buf[32] = { 0 };
	struct xa_xfer x = { .buffer = buf, .size = sizeof(buf) };

	x.c.t.length = 0;
	x.length_after = 0;
	assert(frame_length(&x) == 0);

	put_le32(buf, 12);
	x.length_after = 4;
	assert(frame_length(&x) == 0);
	x.length_after = 20;
	assert(frame_length(&x) == 20);
	x.length_after = sizeof(buf);
	assert(frame_length(&x) == 20);

	put_le32(buf, 0x3fff);
	x.length_after = sizeof(buf);
	assert(frame_length(&x) == 0);

	assert(!xa_usb_has_bytes(&x, sizeof(buf) + 1));
	assert(xa_usb_has_bytes(&x, sizeof(buf)));

	rx_read = 40;
	rx_write = 128;
	xa_usb_rx_reset();
	assert(rx_read == 0 && rx_write == 0);
	assert(xa_usb_rx_next(&(const u8 *){ 0 }, &(u8){ 0 }) == 0);
	return 0;
}
