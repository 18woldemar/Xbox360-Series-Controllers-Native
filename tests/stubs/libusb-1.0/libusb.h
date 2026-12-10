#pragma once
#include <stdint.h>
#include <sys/time.h>

#define LIBUSB_CALL
#define LIBUSB_TRANSFER_COMPLETED 0
#define LIBUSB_TRANSFER_ERROR 1
#define LIBUSB_TRANSFER_CANCELLED 2
#define LIBUSB_TRANSFER_NO_DEVICE 4
#define LIBUSB_ERROR_NO_DEVICE -4
#define LIBUSB_ERROR_TIMEOUT -7

typedef struct libusb_device_handle { int unused; } libusb_device_handle;
struct libusb_transfer;
typedef void (*libusb_transfer_cb_fn)(struct libusb_transfer *transfer);
struct libusb_transfer {
	libusb_device_handle *dev_handle;
	uint8_t endpoint;
	int length;
	int actual_length;
	uint8_t *buffer;
	libusb_transfer_cb_fn callback;
	void *user_data;
	int status;
};

int libusb_init(void *ctx);
void libusb_exit(void *ctx);
libusb_device_handle *libusb_open_device_with_vid_pid(void *ctx, uint16_t vid, uint16_t pid);
int libusb_set_auto_detach_kernel_driver(libusb_device_handle *dev, int enable);
int libusb_claim_interface(libusb_device_handle *dev, int interface);
int libusb_release_interface(libusb_device_handle *dev, int interface);
void libusb_close(libusb_device_handle *dev);
struct libusb_transfer *libusb_alloc_transfer(int iso_packets);
void libusb_free_transfer(struct libusb_transfer *transfer);
int libusb_submit_transfer(struct libusb_transfer *transfer);
int libusb_cancel_transfer(struct libusb_transfer *transfer);
int libusb_handle_events_timeout(void *ctx, struct timeval *tv);
int libusb_control_transfer(libusb_device_handle *dev, uint8_t type, uint8_t request,
			    uint16_t value, uint16_t index, uint8_t *data, uint16_t length,
			    unsigned int timeout);
int libusb_bulk_transfer(libusb_device_handle *dev, uint8_t endpoint, uint8_t *data,
			 int length, int *actual, unsigned int timeout);

static inline void libusb_fill_bulk_transfer(struct libusb_transfer *transfer,
					     libusb_device_handle *dev, uint8_t endpoint,
					     uint8_t *buffer, int length,
					     libusb_transfer_cb_fn callback, void *user_data,
					     unsigned int timeout)
{
	(void)timeout;
	transfer->dev_handle = dev;
	transfer->endpoint = endpoint;
	transfer->buffer = buffer;
	transfer->length = length;
	transfer->callback = callback;
	transfer->user_data = user_data;
}
