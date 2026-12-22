## Description

`⚠️ Ongoing Research and Development`

<br />

<img width="846" height="439" alt="Screenshot From 2026-11-21 06-12-55" src="https://github.com/user-attachments/assets/d6a6460f-f349-42d6-8093-dcaae4f858f8" />

<br />
<br />
<br />

> - The [Logitech](https://www.logitechg.com/en-us/shop/p/pro-mechanical-gaming-keyboard.920-009388) does not have full support for Linux Systems in configuring the keyboard functionality.
> - The primarily goal of this project is to reverse engineer the Logitech G-HUB controls in changing the keyboard keys color.
> - Also, to test myself if I have the skills and knowledge for this kind of domain.
> - I might not need a Linux Kernel Module for this one, but if we have to, will create a separate one.
> - As much as possible I will implement the solution in user space only.

<br />
<br />
<br />




## Local Development

> - I'll be using [ncurses](https://tldp.org/HOWTO/NCURSES-Programming-HOWTO/intro.html#WHERETOGETIT) library in building the __kt-proctl__ program.

```sh
# Download the tarball codebase.
curl -O https://ftp.gnu.org/pub/gnu/ncurses/ncurses-6.6.tar.gz

# Extract the tarball.
tar -zxf ncurses-6.6

# Configure the ncurses.
cd ncurses-6.6
./configure

# Install.
make
sudo make install

# You can locate the ncurses files and headers here.
/usr/lib
/usr/include
/usr/bin
```

> - To check the different event inputs information use [evtest](https://packages.debian.org/sid/utils/evtest?pow_referer=https%3A%2F%2Fsearch.brave.com%2F).

```sh
# After running this, find the input event based on your keyboard name.
sudo evtest

# You can also check the name.
# E.g. event5
sudo cat /sys/class/input/event5/device/name
```

<br />

> - Run the program.

```sh
# Check the input event of the keyboard.
# Optional program only.
# E.g. event5
make run-research-input-event event=event5

# Build and run the program.
make run-kt-gpro
```
