# Synclavier/Fairlight-Style Monochrome Touch GUI for Embedded Systems (Raspberry Pi)

## **Project Overview**

- **Goal:** Build a C-based, ultra-lightweight, monochrome GUI for a touchscreen, inspired by the Synclavier 9600 and Fairlight Series III.
- **Platform:** Raspberry Pi (bare-metal preferred, but minimal Linux is an option).
- **Features:** Fast boot, minimal dependencies, touch input, 1-bit display, retro design.

---

## **1. Project Requirements**

- **Monochrome graphics:** 1-bit color (black/white).
- **Touchscreen support:** Responsive touch input.
- **Ultra-lightweight:** Minimal RAM/CPU use, quick boot.
- **Runs on Pi:** No/Minimal OS (bare-metal or stripped-down Linux).
- **Written in C.**

---

## **2. Platform Choices**

### **A. Bare-Metal (No Linux)**

#### **What is Bare-Metal?**
Running “bare-metal” means your code runs directly on the hardware, without any operating system. This gives you maximum control, minimal overhead, and the fastest possible boot times.

#### **Relevant Frameworks:**

- **[Ultibo](https://ultibo.org/):** Pascal-based, but C libraries can be used via bindings. Community resources for Pi.
- **[Circle](https://github.com/rsta2/circle):** C++ framework, but you can write C code and interface with C++ as needed. Well-documented and has display/touch examples.
- **DIY (Do It Yourself):** Write your own startup code, linker script, and drivers.

#### **Advantages/Disadvantages:**

|              | Advantages                                         | Disadvantages                          |
|--------------|----------------------------------------------------|----------------------------------------|
| **Bare-metal** | Instant boot, full control, low resource usage      | You must implement or port drivers, more setup required |

#### **When to use this:**  
If you want instant boot and are comfortable working close to the hardware.

---

### **B. Minimal Linux**

#### **What is Minimal Linux?**
You boot a stripped-down Linux kernel with minimal userland (often BusyBox), only what’s necessary to launch your app. You get driver support and easier hardware access.

#### **Relevant Builders:**

- **[Buildroot](https://buildroot.org/):** Easiest for first-time users, generates Pi-ready SD card images.
- **[Yocto Project](https://www.yoctoproject.org/):** More complex but powerful.

#### **Advantages/Disadvantages:**

|                | Advantages                                  | Disadvantages    |
|----------------|---------------------------------------------|------------------|
| **Minimal Linux** | Easier driver access, can use standard C libraries | Slightly slower boot, slightly more resource usage |

#### **When to use this:**  
If you want to leverage existing drivers, standard C libraries, and still keep things light.

---

## **3. GUI/Graphics Libraries**

### **A. LVGL (LittlevGL)**
- **Homepage:** https://lvgl.io/
- **Pros:** Highly modular, C, supports monochrome (1-bit), touch, embedded, bare-metal or Linux.
- **Cons:** Some features you won’t use (strip them out).

#### **Key links:**
- [Monochrome support](https://docs.lvgl.io/latest/en/html/get-started/monochrome.html)
- [Raspberry Pi port](https://github.com/lvgl/lv_port_raspberry_pi)
- [Getting started](https://docs.lvgl.io/latest/en/html/get-started/index.html)

### **B. uGFX**
- **Homepage:** https://ugfx.io/
- **Pros:** Small, C, monochrome, touch, embeddable.
- **Cons:** Development has slowed, but still very usable.

#### **Key links:**
- [Getting started](https://wiki.ugfx.io/index.php/Getting_Started)

### **C. µGUI**
- **Homepage:** https://github.com/achimdoebler/UGUI
- **Pros:** Extremely tiny, C, monochrome, you supply the framebuffer and touch callbacks.
- **Cons:** No built-in widgets (you build your own).

#### **Key links:**
- [µGUI documentation](https://github.com/achimdoebler/UGUI)

### **D. DIY Graphics**
- **Option:** Write your own framebuffer, pixel, line, rectangle, and text functions.
- **Reference:** [Raspberry Pi bare metal graphics tutorial](https://www.valvers.com/open-software/raspberry-pi/bare-metal-programming-in-c-part-6-graphics/)

---

## **4. Hardware**

- **Raspberry Pi:** Any model (Zero/3/4). Model 3 or higher recommended for touch LCDs.
- **Display:** SPI, DPI, or DSI LCD with touch overlay (e.g., ILI9341, SSD1306 for OLED, or Pi official touchscreen).
- **Touch controller:** Usually SPI or I2C (e.g., XPT2046, FT6206).

**Example:**  
- [3.5" SPI Touchscreen for Pi](https://www.waveshare.com/wiki/3.5inch_RPi_LCD_(A))
- [FT6206 Capacitive Touch Controller](https://www.adafruit.com/product/1947)

---

## **5. Development Environment (on Solus Linux)**

### **A. General Tools**
- **C compiler:** `gcc`, `clang`
- **Cross-compiler for ARM:**
  - `arm-none-eabi-gcc` (bare-metal)
  - `arm-linux-gnueabihf-gcc` (Linux)
- **Make:** `make`
- **Debugger:** `gdb-multiarch`, `openocd`
- **Flashing tools:** `dd`, `rpi-imager`, or SD card writer for Pi images
- **Others:** `git`, `cmake` (if used by chosen library)

#### **Install commands:**
```bash
sudo eopkg install gcc clang make gdb git cmake
# For ARM bare-metal cross-compiling
sudo eopkg install arm-none-eabi-gcc binutils-arm-none-eabi
# For ARM Linux cross-compiling
sudo eopkg install gcc-arm-linux-gnueabihf
```

### **B. Buildroot (Minimal Linux)**
- Download: [Buildroot releases](https://buildroot.org/download.html)
- Docs: [Buildroot manual](https://buildroot.org/docs.html)
- Tutorials: [Raspberry Pi + Buildroot](https://medium.com/@valentind/buildroot-on-raspberry-pi-4-6e8e1f6ecb90)

#### **Example: Building a minimal Linux for Pi**
```bash
git clone https://github.com/buildroot/buildroot.git
cd buildroot
make raspberrypi_defconfig   # or raspberrypi3_defconfig etc.
make menuconfig              # customize (strip everything!)
make                        # builds SD card image (output/images/sdcard.img)
```
- Write image to SD card: `sudo dd if=output/images/sdcard.img of=/dev/sdX bs=4M status=progress`

---

## **6. Project Structure Example**

```plaintext
/ (repo root)
 ├── src/
 │    ├── main.c
 │    ├── display_driver.c
 │    ├── touch_driver.c
 │    └── gui.c
 ├── lvgl/   # or ugfx or µgui
 ├── Makefile
 └── README.md
```

---

## **7. Example: Setting up LVGL on Bare-Metal**

### **A. Skeleton Code**

```c
#include "lvgl/lvgl.h"
#include "display_driver.h"
#include "touch_driver.h"

int main(void) {
    display_init();      // Set up LCD and framebuffer
    touch_init();        // Set up touch controller
    lv_init();

    lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.flush_cb = my_disp_flush; // Your display driver
    lv_disp_drv_register(&disp_drv);

    lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv.read_cb = my_touch_read; // Your touch driver
    lv_indev_drv_register(&indev_drv);

    gui_create(); // Your custom UI

    while (1) {
        lv_task_handler();
        delay_ms(5); // Implement this for your platform
    }
}
```
**Reference:**  
- [LVGL "Porting" Guide](https://docs.lvgl.io/latest/en/html/porting/index.html)
- [LVGL Monochrome](https://docs.lvgl.io/latest/en/html/get-started/monochrome.html)

---

### **B. How to Write a Display Driver (LVGL Example)**

**You need to provide functions to draw pixels to your hardware framebuffer.**

```c
void my_disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p) {
    for(int y = area->y1; y <= area->y2; y++) {
        for(int x = area->x1; x <= area->x2; x++) {
            // Put pixel to framebuffer:
            draw_pixel(x, y, lv_color_brightness(color_p->full) > 128 ? 1 : 0);
            color_p++;
        }
    }
    lv_disp_flush_ready(disp);
}
```
- Replace `draw_pixel` with your framebuffer or LCD driver function.
- For monochrome, convert color to 1-bit.

### **C. How to Write a Touch Driver (LVGL Example)**

**You need to provide a function to poll the touch controller and fill `lv_indev_data_t`:**

```c
void my_touch_read(lv_indev_drv_t *drv, lv_indev_data_t *data) {
    int16_t touch_x, touch_y;
    bool touched = read_touch(&touch_x, &touch_y); // Your function
    if (touched) {
        data->state = LV_INDEV_STATE_PR;
        data->point.x = touch_x;
        data->point.y = touch_y;
    } else {
        data->state = LV_INDEV_STATE_REL;
    }
}
```
- Implement `read_touch` for your hardware (using I2C/SPI).

---

## **8. How to Design a Retro Monochrome UI**

**Emulate the Synclavier/Fairlight style:**
- **Monochrome:** Only black and white, no grays.
- **Blocky:** Use rectangles, lines, and large text.
- **Bitmapped fonts:** Use a pixel font similar to 1980s workstations.
- **Large controls:** All elements need to be touch-friendly.
- **No animations or gradients.**

**Example LVGL layout:**

```c
void gui_create(void) {
    lv_obj_t *bg = lv_obj_create(lv_scr_act());
    lv_obj_set_size(bg, 320, 240); // e.g., 320x240 LCD
    lv_obj_set_style_bg_color(bg, lv_color_black(), 0);

    lv_obj_t *label = lv_label_create(bg);
    lv_label_set_text(label, "SYNCLAVIER III");
    lv_obj_align(label, LV_ALIGN_TOP_MID, 0, 10);

    lv_obj_t *btn = lv_btn_create(bg);
    lv_obj_set_size(btn, 120, 40);
    lv_obj_align(btn, LV_ALIGN_CENTER, 0, 0);

    lv_obj_t *btn_label = lv_label_create(btn);
    lv_label_set_text(btn_label, "PLAY");
}
```

**Bitmap Font:**  
- [Unifont](https://unifoundry.com/unifont/index.html) or [Proggy Fonts](https://proggyfonts.net/)  
- Many retro pixel fonts are open source.

---

## **9. Useful Links & Resources**

**General:**
- [Raspberry Pi Bare Metal Resources](https://wiki.osdev.org/Raspberry_Pi_Bare_Bones)
- [Valvers: Pi Bare Metal Graphics](https://www.valvers.com/open-software/raspberry-pi/bare-metal-programming-in-c-part-6-graphics/)
- [Raspberry Pi Display HAT Touch I2C Example](https://github.com/adafruit/Adafruit_Python_FT232H/blob/master/examples/FT232H_touch.py)

**GUI Libraries:**
- [LVGL Docs](https://docs.lvgl.io/latest/en/html/get-started/monochrome.html)
- [uGFX Docs](https://wiki.ugfx.io/index.php/Getting_Started)
- [µGUI](https://github.com/achimdoebler/UGUI)

**Bare-Metal Frameworks:**
- [Ultibo](https://ultibo.org/)
- [Circle](https://github.com/rsta2/circle)

**Minimal Linux:**
- [Buildroot](https://buildroot.org/)
- [Buildroot + Pi tutorial](https://medium.com/@valentind/buildroot-on-raspberry-pi-4-6e8e1f6ecb90)

**Touchscreen Hardware:**
- [Waveshare Pi Touchscreens](https://www.waveshare.com/wiki/3.5inch_RPi_LCD_(A))
- [Adafruit Touch Controllers](https://www.adafruit.com/category/63_98)

---

## **10. Next Steps Checklist (with Details & Examples)**

### **A. Select Raspberry Pi and Display Hardware**

**What to do:**
- Choose a Pi (Zero, 3, or 4).
- Choose a compatible display (e.g., 3.5" SPI LCD with touchscreen).

**Example Shopping List:**
- Raspberry Pi 3B+
- 3.5" SPI LCD (ILI9341) with XPT2046 touch controller
- SD card (16GB+)

---

### **B. Set Up Cross-Compilation Toolchain on Solus Linux**

**For Bare-Metal:**
```bash
sudo eopkg install arm-none-eabi-gcc binutils-arm-none-eabi
```
- Test: `arm-none-eabi-gcc --version`

**For Minimal Linux:**
```bash
sudo eopkg install gcc-arm-linux-gnueabihf
```
- Test: `arm-linux-gnueabihf-gcc --version`

---

### **C. Choose and Configure GUI Library**

**Option 1:** LVGL  
**Option 2:** uGFX  
**Option 3:** µGUI  
- Clone the library into your project.
- Follow the porting guide for your platform (bare-metal or Linux).

**Example: Cloning LVGL**
```bash
git clone https://github.com/lvgl/lvgl.git
```
- Include LVGL source files in your Makefile.

---

### **D. Build/Port Display & Touch Drivers**

**Display:**  
- If using ILI9341 (SPI): Use [lv_port_esp32](https://github.com/lvgl/lv_port_esp32) as a reference.  
- For Pi, see [fbtft](https://github.com/notro/fbtft) for Linux or [Valvers tutorial](https://www.valvers.com/open-software/raspberry-pi/bare-metal-programming-in-c-part-6-graphics/) for bare-metal.

**Touch:**  
- For XPT2046 (SPI), see [LVGL XPT2046 example](https://github.com/lvgl/lv_drivers/blob/master/indev/xpt2046.c).

**Example: Writing a Minimal Display Driver**
```c
void draw_pixel(int x, int y, int color) {
    // For a 1-bit framebuffer, set or clear the pixel bit
    int byte_index = (y * WIDTH + x) / 8;
    int bit = x % 8;
    if (color)
        framebuffer[byte_index] |= (1 << bit);
    else
        framebuffer[byte_index] &= ~(1 << bit);
}
```

---

### **E. Create a Minimal Test GUI**

**Draw a box and handle touch:**
```c
void gui_create() {
    lv_obj_t *btn = lv_btn_create(lv_scr_act());
    lv_obj_set_size(btn, 100, 50);
    lv_obj_align(btn, LV_ALIGN_CENTER, 0, 0);
    lv_obj_t *label = lv_label_create(btn);
    lv_label_set_text(label, "HELLO");
}
```
- Touching the button can trigger a callback (see LVGL docs on events).

---

### **F. Build, Flash, and Test**

- Build your project for ARM.
- For bare-metal: Copy the binary to SD card with a Pi bootloader (kernel.img).
- For minimal Linux: Use Buildroot to add your binary as the init process or an autostart app.

**Flashing Example:**
```bash
sudo dd if=kernel.img of=/dev/sdX bs=4M
```
(Change `/dev/sdX` to your SD card device.)

---

### **G. Iterate on UI, Optimize, and Expand Functionality**

- Remove unused fonts, widgets, and color code from the GUI library.
- Use `-Os` for size optimization when compiling.
- Pre-render static UI elements if possible.

---

## **11. Going Further: DIY Graphics (If You Want Ultimate Minimalism)**

**Write your own graphics:**
- Implement a framebuffer (array of bytes, one bit per pixel).
- Write simple functions to set/clear a pixel, draw a line (Bresenham’s), rectangle, and bitmap font text.
- Use an open-source bitmap font (e.g., Unifont, Proggy).

**Touch:**
- Poll the touch controller (SPI or I2C), decode coordinates.
- Map X/Y to your UI elements.

**Example: Drawing a Monochrome Rectangle**
```c
void draw_rect(int x0, int y0, int w, int h, int color) {
    for (int y = y0; y < y0 + h; y++)
        for (int x = x0; x < x0 + w; x++)
            draw_pixel(x, y, color);
}
```

**Example: Reading Touch (Pseudo-code)**
```c
bool read_touch(int *x, int *y) {
    // SPI/I2C read from controller (see datasheet)
    // Parse response, set *x, *y
    return touched; // true if touch detected
}
```

---

## **12. Troubleshooting & Learning Resources**

- **Pi won’t boot:** Check SD card image, bootloader files, power supply.
- **No display:** Double-check pinout, SPI/I2C connections, and LCD power.
- **No touch response:** Confirm touch controller wiring and address, use logic analyzer if needed.
- **LVGL/GUI not showing:** Ensure your display driver is registered and flushes framebuffer properly.
- **Debugging bare-metal:** Use UART for debug print statements; consider a JTAG debugger if advanced.

**Learning:**
- [OSDev Raspberry Pi](https://wiki.osdev.org/Raspberry_Pi)
- [Valvers Bare-Metal Tutorials](https://www.valvers.com/open-software/raspberry-pi/)
- [LVGL Forums](https://forum.lvgl.io/)
- [Stack Overflow (tag: raspberry-pi, bare-metal, lvgl)](https://stackoverflow.com/questions/tagged/lvgl)

---

## **13. Example: Complete Minimal Project Flow**

1. **Get hardware**: Pi, LCD, touch screen, SD card.
2. **On Solus:** Install toolchain (`arm-none-eabi-gcc`).
3. **Clone LVGL and reference code.**
4. **Write or adapt display and touch drivers.**
5. **Create GUI code with LVGL widgets (monochrome mode).**
6. **Build with cross-compiler.**
7. **Place binary as `kernel.img` on SD card (bare-metal) or package with Buildroot (Linux).**
8. **Boot Pi and test.**
9. **Iterate: Improve UI, optimize for size, tune touch handling.**
10. **Document and version control your work (e.g., on GitHub).**

---

**Ready to get started? If you need help at any step, with hardware, toolchain setup, driver writing, or GUI code, just ask for a specific example or walkthrough!**