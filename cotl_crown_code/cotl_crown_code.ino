#include <lvgl.h>  // USE 9.1.0, 9.2.0 BREAKS IT
#include <TFT_eSPI.h>
#include <eye.h>
#include <pupil.h>
#include <closed.h>

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240

#define DRAW_BUF_SIZE (SCREEN_WIDTH * SCREEN_HEIGHT / 10 * (LV_COLOR_DEPTH / 8))
uint32_t draw_buf[DRAW_BUF_SIZE / 4];

// Animation variables
int blink_timer;
int blink_dutycycle;
int blink_dutycycle_short = 200;
int blink_dutycycle_long = 800;
int blink_duration = 10;

bool center_flag;
bool center_flag2;
int center_threshold = 31;

int rest_time = 1000;
float smoothing = .95; // keep below 1.0

int x_max = 85;
int y_max = 30;

int16_t x_smoothed;
int16_t y_smoothed;
int16_t x_prev;
int16_t y_prev;
int16_t x_goal;
int16_t y_goal;

// Pointers to the image objects
lv_obj_t* img_eye;
lv_obj_t* img_pupil;
lv_obj_t* img_closed;

void draw_image(void) {
  // Create the eye image
  LV_IMAGE_DECLARE(eye);
  img_eye = lv_image_create(lv_scr_act());
  lv_image_set_src(img_eye, &eye);
  lv_obj_align(img_eye, LV_ALIGN_CENTER, 0, 0);

  // Create the pupil image
  LV_IMAGE_DECLARE(pupil);
  img_pupil = lv_image_create(lv_scr_act());
  lv_image_set_src(img_pupil, &pupil);
  lv_obj_align(img_pupil, LV_ALIGN_CENTER, 0, 0);  // Set initial position

  // Create the closed eye image
  LV_IMAGE_DECLARE(closed);
  img_closed = lv_image_create(lv_scr_act());
  lv_image_set_src(img_closed, &closed);
  lv_obj_align(img_closed, LV_ALIGN_CENTER, 0, 0);
  lv_obj_add_flag(img_closed, LV_OBJ_FLAG_HIDDEN);
}

//int coord_index = 0;
void animate_pupil(void) {
  x_smoothed = (x_goal * (1 - smoothing)) + (x_prev * smoothing);
  y_smoothed = (y_goal * (1 - smoothing)) + (y_prev * smoothing);

  if (x_prev == x_smoothed) {
    if (center_flag) {
      return;
    }
    delay(rest_time);
    do {
      x_goal = random(-x_max, x_max + 1);
      y_goal = random(-y_max, y_max + 1);
    } while (abs(x_goal) * abs(x_goal) / x_max / x_max + abs(y_goal) * abs(y_goal) / y_max / y_max < 1);

    if (abs(x_goal) < center_threshold && abs(y_goal) < center_threshold) {
      x_goal = 0;
      y_goal = 0;
      center_flag = true;
      center_flag2 = true;
    }
  }

  x_prev = x_smoothed;
  y_prev = y_smoothed;

  lv_obj_set_pos(img_pupil, x_smoothed, y_smoothed);
}

void setup() {
  String LVGL_Arduino = String("LVGL Library Version: ") + lv_version_major() + "." + lv_version_minor() + "." + lv_version_patch();

  // Start LVGL
  lv_init();

  // Initialize the TFT display using the TFT_eSPI library
  lv_tft_espi_create(SCREEN_WIDTH, SCREEN_HEIGHT, draw_buf, sizeof(draw_buf));

  // Function to draw the images
  draw_image();
}

void loop() {
  lv_task_handler();  // let the GUI do its work
  lv_tick_inc(10);    // tell LVGL how much time has passed

  if (blink_timer > blink_dutycycle) {
    lv_obj_clear_flag(img_closed, LV_OBJ_FLAG_HIDDEN);
    if (blink_timer > blink_dutycycle + blink_duration) {
      lv_obj_add_flag(img_closed, LV_OBJ_FLAG_HIDDEN);
      blink_timer = 0;
      if (center_flag) {
        center_flag2 = false;
      }
    }
  } else {
    animate_pupil();  // Update pupil position
  }

  if (center_flag) {
    blink_dutycycle = blink_dutycycle_long;
    if (blink_timer > blink_dutycycle) {
      lv_obj_clear_flag(img_closed, LV_OBJ_FLAG_HIDDEN);
      blink_timer++;
      return;
    }
    if (!center_flag2) {
      if (random(10) > 7) {
        center_flag = false;
      }
    }
  } else {
    blink_dutycycle = blink_dutycycle_short;
  }

  delay(10);  // Control the speed of the animation
  blink_timer++;
}
