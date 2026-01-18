This repository contains source code for a couple of userspace apps from Realtek.

The most prominent ones:

- **rtkbosa**

This is an app that initializes and interacts with laser driver phy over i2c.

- **boa**

This is highly modified version of Boa, web server, found in all of the RTL960X based routers.

- **smuxdev**

This is "SMUX Device" kernel module and an app which seems to be highly integrated with networking stuff on RTL960X.

- **systemd**

This looks like a system daemon app that keeps track of OMCI/PON link changes.

- **rtk_nv**

This is an app to interact with uboot environment variables.
