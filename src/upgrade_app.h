/*
 * Copyright (c) 2018 Nordic Semiconductor ASA
 *
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

#ifndef __UPGRADE_APP_H_
#define __UPGRADE_APP_H_

#include "dfu_lib/nrf_dfu_flash.h"


enum fota_state { 
    IDLE, 
    UPDATE_SERIAL,  //serial port update
    UPDATE_DOWNLOAD,    //ftp download update
    UPDATE_PENDING, 
    UPDATE_APPLY 
};

struct image_t {
    uint32_t file_length;	//fetch length of file
    uint32_t total_length;	//received total length of file
};


extern struct image_t upgrade;	

extern void apply_state(enum fota_state new_state);

extern void image_data_save(uint8_t *data, uint16_t length);

extern int fetch_file_length(const uint8_t *msg);

extern void dfu_work_init(void);
#endif