# Terms

`HID Device Node`
> - A file in __/dev/*__ that the kernel exposes so userspace can talk to a Human Interface Device (HID).
> - When you connect a keyboard, the kernel's HID subsystem parses the USB/Bluetooth HID report descriptors and creates a device node.
>   - Typically something like __/dev/hidraw0__.

<br />

`HID++ 2.0`
> - A proprietary protocol by Logitech layered on top of standard HID.
> - Its how Logitech talks to their higher-end peripherals for features that vanilla HID can't express.
> - https://github.com/torvalds/linux/blob/master/drivers/hid/hid-logitech-hidpp.c

<br />

`Daemon`
> - A process that runs in the background, detached from any controlling terminal, waiting to do work.
> - Only daemon writes to a keyboard.

<br />

`ctl`
> - Control utilities is a userspace program that talk to a daemon to query or change its state.
> - Daemon runs in the background, while __ctl__ is the human-facing CLI to control it.
