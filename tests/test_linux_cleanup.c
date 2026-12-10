// SPDX-License-Identifier: GPL-3.0-or-later
#include <assert.h>
#include <stdlib.h>

#define main xadapter_main
#include "../linux/main.c"
#undef main

static struct libusb_transfer *pending[8];
static int pending_count, freed, submit_result;

struct libusb_transfer *libusb_alloc_transfer(int iso_packets)
{
	(void)iso_packets;
	return calloc(1, sizeof(struct libusb_transfer));
}

int libusb_submit_transfer(struct libusb_transfer *transfer)
{
	if (submit_result)
		return submit_result;
	pending[pending_count++] = transfer;
	return 0;
}

int libusb_cancel_transfer(struct libusb_transfer *transfer)
{
	transfer->status = LIBUSB_TRANSFER_CANCELLED;
	return 0;
}

int libusb_handle_events_timeout(void *ctx, struct timeval *tv)
{
	(void)ctx; (void)tv;
	while (pending_count) {
		struct libusb_transfer *t = pending[--pending_count];
		t->callback(t);
	}
	return 0;
}

void libusb_free_transfer(struct libusb_transfer *transfer)
{
	freed++;
	free(transfer);
}

void xa_log(const char *fmt, ...) { (void)fmt; }

int main(void)
{
	assert(start_in(0x85, 64) == 0);
	assert(start_in(0x84, 64) == 0);
	assert(pending_count == 8);
	submit_result = -1;
	in_transfers[0]->status = LIBUSB_TRANSFER_ERROR;
	on_in_done(in_transfers[0]);
	assert(in_active == 7);
	stop_in();
	assert(pending_count == 0);
	assert(freed == 8);
	return 0;
}
