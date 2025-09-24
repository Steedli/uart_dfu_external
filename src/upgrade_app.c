#include <stdio.h>
#include <stdbool.h>
#include <errno.h>
#include <stdlib.h>
#include <zephyr/posix/fcntl.h>
#include <zephyr/kernel.h>
#include <zephyr/dfu/mcuboot.h>
#include <zephyr/sys/reboot.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(custom_dfu, 4);

#include "upgrade_app.h"
// #include "dfu_lib/nrf_dfu_flash.h"


static struct k_work fota_work;

static enum fota_state state = IDLE;



// uint32_t file_length = 0;	//fetch length of file
// static uint32_t total_length = 0;	//received total length of file
struct image_t upgrade = {0};


int fetch_file_length(const uint8_t *msg)
{
    int bytes;
    
    if (sscanf(msg, "%*[^()](%d bytes)", &bytes) == 1) {
        LOG_INF("Fetch file length: %d\n", bytes);
    } else {
        LOG_WRN("Can not fetch file length\n");
    }
	return bytes;
}

void apply_state(enum fota_state new_state)
{
	// __ASSERT(state != new_state, "State already set: %d", state);		
	state = new_state;

	switch (new_state) {
	case IDLE:
		break;
	case UPDATE_SERIAL:
		//	LOG_INF("Now enter 'transfer' to transfer new application firmware\n");
        k_work_submit(&fota_work);
		LOG_INF("Now enter 'transparent mode' to receive new application firmware through uart!\n");
		break;
	case UPDATE_DOWNLOAD:
		k_work_submit(&fota_work);
		LOG_INF("Now start to download new application firmware\n");
		break;
	case UPDATE_PENDING:
		if(upgrade.total_length >= 0)
		{
			 // state = UPDATE_APPLY;
			LOG_INF("file download succsee, now enter mcuboot!\n");
		}
		else
		{
			state = UPDATE_DOWNLOAD;		//download fiale, reconnect and download again
			LOG_INF("Now enter 'download' to download new application firmware\n");	
		}
		k_work_submit(&fota_work);
		break;
	case UPDATE_APPLY:
		k_work_submit(&fota_work);
		break;
	}
}

static void fota_work_cb(struct k_work *work)
{
	int err;

	ARG_UNUSED(work);

	switch (state) {
	case UPDATE_DOWNLOAD:
		// err = start_dfu_process();
		break;
	case UPDATE_APPLY:
        // err = fota_image_apply();
		sys_reboot(SYS_REBOOT_WARM);
		break;
	default:
		break;
	}
}


void image_data_save(uint8_t *data, uint16_t length)
{
	// LOG_HEXDUMP_INF(data, length, "FTP received:");

	upgrade.total_length += length;
	if(length < 708)
	{
		LOG_INF("Received image: data_length=%d	total_length=%d\n", length, upgrade.total_length);
	}
	// LOG_INF("FTP total_length = %d\n", total_length);
	
	int rc = 0;


	if(upgrade.total_length < upgrade.file_length)
	{
		rc = dfu_data_store(data, length, false);
		if(rc != 0)
		{
			LOG_ERR("flash img write fail");
		}
	}
	else
	{
		if(upgrade.file_length > 1024)
		{
			rc = dfu_data_store(data, length, true);
			if(rc != 0)
			{
				LOG_INF("flash img write fail");
			}

			dfu_flash_finish();
		}
	}
}

void dfu_work_init(void)
{
    k_work_init(&fota_work, fota_work_cb);
}
