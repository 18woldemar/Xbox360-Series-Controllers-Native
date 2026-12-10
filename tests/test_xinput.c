// SPDX-License-Identifier: GPL-3.0-or-later
#include <assert.h>
#include <pthread.h>
#include <stdarg.h>
#include <stdio.h>
#include <time.h>

#define BARRIER() __asm__ __volatile__("" ::: "memory")
#include "../xbox360/xinput_360.c"

static int bind_status;
static u8 bind_user;

static int fake_bind(u32 id, u32 context, u8 category, int disconnect, u8 *user)
{
	(void)id; (void)context; (void)category;
	if (!disconnect)
		*user = bind_user;
	return bind_status;
}

void xa_log(const char *fmt, ...)
{
	(void)fmt;
}

void xa_sleep_ms(unsigned int ms)
{
	struct timespec ts = { ms / 1000, (long)(ms % 1000) * 1000000 };
	nanosleep(&ts, NULL);
}

void ExTerminateThread(uint32_t code) { (void)code; }

static void *run_xam(void *arg)
{
	(void)arg;
	XaXamThreadC(NULL);
	return NULL;
}

int main(void)
{
	pthread_t thread;

	pXamUserBind = fake_bind;
	xam_stop = 0;
	assert(!pthread_create(&thread, NULL, run_xam, NULL));
	while (!xam_running)
		xa_sleep_ms(1);

	bind_status = -1;
	bind_user = 0xff;
	assert(xa_xinput_bind(0) < 0);
	assert(!g_xpad[0].active);

	bind_status = 0;
	bind_user = 2;
	assert(xa_xinput_bind(1) == 0);
	assert(g_xpad[1].active && g_xpad[1].user_index == 2);

	xam_stop = 1;
	pthread_join(thread, NULL);
	return 0;
}
