```mermaid
%%{init: {'theme': 'dark', 'themeVariables': {'background': '#000000'}}}%%
flowchart TB
  user([User])

  subgraph app["kt-gpro (userspace process)"]
    direction TB
    main["main()<br/>event loop + app state"]
    subgraph ui["UI layer (ncurses)"]
      draw["drawing_refresh()<br/>sliders, preview, panels"]
      hex["drawing_read_hex()"]
    end
    subgraph persist["Persistence"]
      state["state_load() / state_save()<br/>state_path()"]
    end
    subgraph dev["Device layer"]
      keyboard_apply["keyboard_apply()"]
      open["hidraw_open_keyboard()<br/>hidraw_find_node()"]
      set["set_color()<br/>20-byte packet"]
    end
  end

  file[("~/.local/state/.../state")]
  term["Terminal"]

  subgraph kernel["Linux kernel"]
    hidraw["hidraw<br/>/dev/hidrawN"]
    usb["HID core / usbhid / USB"]
  end

  subgraph kbd["Logitech G Pro (046d:c339)"]
    fw["Firmware"]
    leds["Key LEDs + logo LED"]
  end

  user -->|keypress| term
  term -->|"getch()"| main
  main --> draw
  main --> hex
  draw -->|"drawing_refresh()"| term
  main <--> state
  state <--> file
  main -->|"rgb, target"| keyboard_apply
  keyboard_apply --> open
  keyboard_apply --> set
  open -->|"open() + ioctl()"| hidraw
  set -->|"write()"| hidraw
  hidraw --> usb
  usb -->|"HID output report 0x11"| fw
  fw --> leds
```
