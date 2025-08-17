# Cult of the Lamb Crown
Arduino code for the little screen in my prop replica of the [Red Crown](https://cult-of-the-lamb.fandom.com/wiki/Red_Crown) from [Cult of the Lamb](https://www.cultofthelamb.com/). It is written to run on the [ESP32CYD](https://github.com/witnessmenow/ESP32-Cheap-Yellow-Display). See more details on my [blog post](https://sskki.fyi/archives/444).

![](https://github.com/Sskki-exe/Cult_of_the_Lamb_Crown/blob/main/readme_images/RedCrown.gif)

## Requirements
### Arduino Libraries
- [lvgl](https://lvgl.io/) (9.1.0) by kisvegabor for graphics
- [TFT_eSPI](https://github.com/Bodmer/TFT_eSPI) by Bodmer for driving the display

See the [ESP32CYD repo](https://github.com/witnessmenow/ESP32-Cheap-Yellow-Display) for instructions on setting up the ESP32CYD itself. Also note that later versions of LVGL such as (9.2.0) will break the code.

## Code Explanation
The Arduino code is in the folder `cotl_crown_code/`. It contains the code `cotl_crown_code.ino` as well as the `.h` formatted image assets.

The eye is randomly procedurally animated. All timing is given in milliseconds.
#### Normal State
- When the pupil is ready to move, it will randomly choose a coordinate destination
- The pupil movement is smoothed by the factor `smoothing`
- After reaching its destination, the pupil will wait a `rest_time` before choosing its next destination
- While the pupil is moving, the eyelid will blink every `blink_dutycycle_short` for a duration of `blink duration`
- However, if the chosen coordinate destination is within `center_threshold` pixels of the center of the screen, the eye will enter the "center state"
#### Center State
- In the "center state", the pupil will stay in the center of the screen and the eyelid will blink after `blink_dutycycle_long`
- It after blinking once, the eye will attempt to return to "normal state" by choosing a random coordinate destination
- If the chosen coordinate is still within the `center_threshold`, the eye will stay in "center state" and wait until the next blink to attempt to return again

I found that this pattern of movement was the most compelling as viewers may question whether or not the crown is alive as most of the time, it will pretend to be static.

## Creating the Art Assets
The images used in this program was made using Asesprite. The Asesprite file `cotl_eye_animation.aseprite` is included inside the `art_assets/` folder along with the exported `.png` files.

![](https://github.com/Sskki-exe/Cult_of_the_Lamb_Crown/blob/main/readme_images/RedCrownAsesprite.png)

These were converted into `.h` files which Arduino can read using the [lvgl Image Converter](https://lvgl.io/tools/imageconverter) to convert `.png` to `.c` (use RGB565) and then a custom Python script `cFile_to_hFile_converter.py` to convert from `.c` to `.h`. The Python script does not have any dependencies; just input the filepath to the `.c` file you want to convert and it will output a `.h` file inside an `output/` folder.
![](https://github.com/Sskki-exe/Cult_of_the_Lamb_Crown/blob/main/readme_images/imageconverter.png)
