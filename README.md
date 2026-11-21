## Description

`⚠️ Ongoing Research and Development`

<br />

<img width="846" height="439" alt="Screenshot From 2026-11-21 06-12-55" src="https://github.com/user-attachments/assets/d6a6460f-f349-42d6-8093-dcaae4f858f8" />

<br />
<br />
<br />

> - The [Logitech](https://www.logitechg.com/en-us/shop/p/pro-mechanical-gaming-keyboard.920-009388) does not have fully support for Linux Systems in configuring the keyboard functionality.
> - The primarily goal of this project is to reverse engineer the Logitech G-HUB controls such as _presets_, _freestyle per-key colors_, and _animations_.
> - Also, to test myself if I have the skills and knowledge for this kind of domain.
> - We might not need a Linux Kernel Module for this one, but if we have to, will create a separate one.
> - We have two separate program for this project:
>   - __kt-gproctl__ - This is the user facing tool where a user can choose its preferences.
>   - __kt-gprod__ - This is the Daemon (background process) that writes in to the "/dev/hidrawN" file.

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
