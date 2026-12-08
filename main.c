/**
 * @file main
 *
 */

/*********************
 *      INCLUDES
 *********************/
#include "lvgl/lvgl.h"
#include "lvgl/examples/lv_examples.h"
#include "lvgl/demos/lv_demos.h"

/*Use the UI exported from the LVGL Editor into ui/ when it is there.
 *Checked here, not in the build, so CMake and Eclipse behave the same.*/
#if defined(__has_include)
#if __has_include("ui/ui.h")
#include "ui/ui.h"
#define HAS_UI 1
#endif
#endif

/*********************
 *      DEFINES
 *********************/
/*The LVGL Editor writes the UI's resolution into lv_conf.h*/
#ifndef UI_HOR_RES
#define UI_HOR_RES 480
#endif
#ifndef UI_VER_RES
#define UI_VER_RES 320
#endif

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static lv_display_t * hal_init(int32_t w, int32_t h);

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *      VARIABLES
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

int main(int argc, char **argv)
{
  /*Initialize LVGL*/
  lv_init();

  /*Initialize the display, and the input devices*/
  hal_init(UI_HOR_RES, UI_VER_RES);

  /*Open a demo or an example*/
  if (argc <= 1) {
#if HAS_UI
    /*Initialize the UI exported from the LVGL Editor. "A:ui" is the path of
     *the file-based assets (images, fonts) relative to the working directory.*/
    ui_init("A:ui");

    /*Load one of your screens, e.g.:
     *    lv_screen_load(screen_1_create());
     */
#else
	/*If not argument if provided just a open a demo or an example.*/
    lv_demo_widgets();
//      lv_example_chart_1();
#endif
  } else {
	/*Process the command line arguments and open the related demo*/
    if (!lv_demos_create(&argv[1], argc - 1)) {
      lv_demos_show_help();
      goto demo_end;
    }
  }

  /*To hide the memory and performance indicators in the corners
   *disable `LV_USE_MEM_MONITOR` and `LV_USE_PERF_MONITOR` in `lv_conf.h`*/

  while(1) {
    /* Periodically call the lv_timer_handler. */
    uint32_t time_until_next = lv_timer_handler();

    if (time_until_next == LV_NO_TIMER_READY) {
      /* Simply sleep for a while. */
      time_until_next = LV_DEF_REFR_PERIOD;
    }

    lv_delay_ms(time_until_next);
  }

demo_end:
  lv_deinit();
  return 0;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

/**
 * Initialize the Hardware Abstraction Layer (HAL) for the LVGL graphics
 * library
 */
static lv_display_t * hal_init(int32_t w, int32_t h)
{
  lv_group_set_default(lv_group_create());

  lv_display_t * disp = lv_sdl_window_create(w, h);

  lv_indev_t * mouse = lv_sdl_mouse_create();
  lv_indev_set_group(mouse, lv_group_get_default());
  lv_indev_set_display(mouse, disp);
  lv_display_set_default(disp);

  LV_IMAGE_DECLARE(mouse_cursor_icon); /*Declare the image file.*/
  lv_obj_t * cursor_obj;
  cursor_obj = lv_image_create(lv_screen_active()); /*Create an image object for the cursor */
  lv_image_set_src(cursor_obj, &mouse_cursor_icon);           /*Set the image source*/
  lv_indev_set_cursor(mouse, cursor_obj);             /*Connect the image  object to the driver*/

  lv_indev_t * mousewheel = lv_sdl_mousewheel_create();
  lv_indev_set_display(mousewheel, disp);

  lv_indev_t * keyboard = lv_sdl_keyboard_create();
  lv_indev_set_display(keyboard, disp);
  lv_indev_set_group(keyboard, lv_group_get_default());

  return disp;
}
