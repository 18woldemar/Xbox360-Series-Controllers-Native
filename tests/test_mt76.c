// SPDX-License-Identifier: GPL-3.0-or-later
#include <assert.h>

#include "../core/mt76.h"

int main(void)
{
	u8 fw[XA_MT_FW_HDR_LEN] = { 0 };

	assert(!xa_mt_firmware_valid(fw, XA_MT_FW_HDR_LEN - 1));
	assert(xa_mt_firmware_valid(fw, sizeof(fw)));

	put_le32(fw, 1);
	assert(!xa_mt_firmware_valid(fw, sizeof(fw)));
	put_le32(fw + 4, 1);
	assert(!xa_mt_firmware_valid(fw, sizeof(fw)));

	put_le32(fw, UINT32_MAX);
	put_le32(fw + 4, 1);
	assert(!xa_mt_firmware_valid(fw, sizeof(fw)));

	put_le32(fw, 4);
	put_le32(fw + 4, 8);
	assert(xa_mt_firmware_valid(fw, XA_MT_FW_HDR_LEN + 12));
	return 0;
}
