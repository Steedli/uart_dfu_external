/*
 * Copyright (c) 2020 Nordic Semiconductor ASA
 *
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/uart.h>


#include "app.h"
#include "upgrade_app.h"

#define FW_VERSION			"1.0.2"


int main(void)
{
	int err;

	printk("\nUart dfu sample has started, version is %s.\n\n",FW_VERSION);

	dfu_work_init();
	uart_handler_init();
	
	while (true) 
	{
		k_sleep(K_SECONDS(5));
	}	

	return 0;
}
