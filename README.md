# Custom DFU demo
This sample demostrate how to develop your own protocol to perferm dfu with mcuboot, both external and internal flash dfu are supported.
By default the transfer layer is UART, you can use any methods to transfer new image such as ble, spi,i2c, as long as you store the new image in the mcuboot_secondary.
please refer to bellow test procedure to test the features.


#### UART upgrade test

UART upgrade needs a PC tool to send image data to device, I've design a python tool for your test, it is `serial_upgrade.py` in the `scripts` folder.

First, open the uart terminal to check the log, when you found `I: UART init!` log, it means that the UART has initialized, you can start uart upgrade task.

Then you need to close the uart terminal, and enter the `scripts` folder to run the upgrade scripts, input below command in python environment.

`python serial_upgrade.py COM6 115200 ./signed_patch.bin`
