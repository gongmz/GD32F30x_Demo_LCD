/**
 * @file lv_port_indev_templ.c
 *
 */

/*Copy this file as "lv_port_indev.c" and set this value to "1" to enable content*/
#if 1

/*********************
 *      INCLUDES
 *********************/
#include "lv_port_indev.h"
#include "../../lvgl.h"
#include "gd32f303c_eval.h"
/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void touchpad_init(void);
static void touchpad_read(lv_indev_drv_t * indev_drv, lv_indev_data_t * data);
static bool touchpad_is_pressed(void);
static void touchpad_get_xy(lv_coord_t * x, lv_coord_t * y);

static void mouse_init(void);
static void mouse_read(lv_indev_drv_t * indev_drv, lv_indev_data_t * data);
static bool mouse_is_pressed(void);
static void mouse_get_xy(lv_coord_t * x, lv_coord_t * y);

static void keypad_init(void);
static void keypad_read(lv_indev_drv_t * indev_drv, lv_indev_data_t * data);
static int32_t keypad_get_key(void);

static void encoder_init(void);
static void encoder_read(lv_indev_drv_t * indev_drv, lv_indev_data_t * data);
static void encoder_handler(void);

static void button_init(void);
static void button_read(lv_indev_drv_t * indev_drv, lv_indev_data_t * data);
static int8_t button_get_pressed_id(void);
static bool button_is_pressed(uint8_t id);

/**********************
 *  STATIC VARIABLES
 **********************/
lv_indev_t * indev_touchpad;
lv_indev_t * indev_mouse;
lv_indev_t * indev_keypad;
lv_indev_t * indev_encoder;
lv_indev_t * indev_button;
lv_group_t * indev_group;
static int32_t encoder_diff;
static lv_indev_state_t encoder_state;
static lv_indev_drv_t   indev_drv;
/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/
void menu_init(void)
{
    /*Create a menu object*/
    lv_obj_t * menu = lv_menu_create(lv_scr_act());
    lv_obj_set_size(menu, lv_disp_get_hor_res(NULL), lv_disp_get_ver_res(NULL));
    lv_obj_center(menu);

    lv_obj_t * cont;
    lv_obj_t * label;

    /*Create a sub page*/
    lv_obj_t * sub_page = lv_menu_page_create(menu, NULL);

    cont = lv_menu_cont_create(sub_page);
    label = lv_label_create(cont);
    lv_label_set_text(label, "Hello, I am hiding here");

    /*Create a main page*/
    lv_obj_t * main_page = lv_menu_page_create(menu, NULL);

    cont = lv_menu_cont_create(main_page);
    lv_group_add_obj(lv_group_get_default(), cont);
    label = lv_label_create(cont);
    lv_label_set_text(label, "Query");

    cont = lv_menu_cont_create(main_page);
    lv_group_add_obj(lv_group_get_default(), cont);
    label = lv_label_create(cont);
    lv_label_set_text(label, "Test");

    cont = lv_menu_cont_create(main_page);
    lv_group_add_obj(lv_group_get_default(), cont);
    label = lv_label_create(cont);
    lv_label_set_text(label, "Setup");
    lv_menu_set_load_page_event(menu, cont, sub_page);

    cont = lv_menu_cont_create(main_page);
    lv_group_add_obj(lv_group_get_default(), cont);
    label = lv_label_create(cont);
    lv_label_set_text(label, "Install");

    cont = lv_menu_cont_create(main_page);
    lv_group_add_obj(lv_group_get_default(), cont);
    label = lv_label_create(cont);
    lv_label_set_text(label, "System");

    cont = lv_menu_cont_create(main_page);
    lv_group_add_obj(lv_group_get_default(), cont);
    label = lv_label_create(cont);
    lv_label_set_text(label, "Help");

    lv_menu_set_page(menu, main_page);
}

void lv_port_indev_init(void)
{
    indev_group = lv_group_create();
    lv_group_set_default(indev_group);

    /*Initialize your keypad or keyboard if you have*/
    keypad_init();

    /*Register a keypad input device*/
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_KEYPAD;
    indev_drv.read_cb = keypad_read;
    indev_drv.long_press_time = 1000;
    indev_drv.long_press_repeat_time = 800;
    indev_keypad = lv_indev_drv_register(&indev_drv);

    lv_indev_set_group(indev_keypad, lv_group_get_default());

    menu_init();
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

/*------------------
 * Keypad
 * -----------------*/

/*Initialize your keypad*/
static void keypad_init(void)
{
    /*Your code comes here*/
    gd_eval_key_init(KEY_TAMPER,KEY_MODE_GPIO);
    gd_eval_key_init(KEY_USER,KEY_MODE_GPIO);
    gd_eval_key_init(KEY_WAKEUP,KEY_MODE_GPIO);
}

/*Will be called by the library to read the mouse*/
static void keypad_read(lv_indev_drv_t * indev_drv, lv_indev_data_t * data)
{
    static uint32_t last_key = 0;

    /*Get whether the a key is pressed and save the pressed key*/
    int32_t act_key = keypad_get_key();
    if(act_key != -1) {
        data->state = LV_INDEV_STATE_PR;

        /*Translate the keys to LVGL control characters according to your key definitions*/
        switch(act_key){
            case KEY_TAMPER:
                act_key = LV_KEY_NEXT;
                break;
            case KEY_USER:
                act_key = LV_KEY_PREV;
                break;
            case KEY_WAKEUP:
                act_key = LV_KEY_ENTER;
                break;
        }

        last_key = act_key;
    }
    else {
        data->state = LV_INDEV_STATE_REL;
    }

    data->key = last_key;
}

/*Get the currently being pressed key.  0 if no key is pressed*/
static int32_t keypad_get_key(void)
{
    /*Your code comes here*/
    if(gd_eval_key_state_get(KEY_TAMPER) == 0){
        return KEY_TAMPER;
    }
    else if(gd_eval_key_state_get(KEY_USER) == 0){
        return KEY_USER;
    }
    else if(gd_eval_key_state_get(KEY_WAKEUP) == 0){
        return KEY_WAKEUP;
    }
    return -1;
}

/*------------------
 * Button
 * -----------------*/

/*Initialize your buttons*/
static void button_init(void)
{
    /*Your code comes here*/
}

/*Will be called by the library to read the button*/
static void button_read(lv_indev_drv_t * indev_drv, lv_indev_data_t * data)
{

    static uint8_t last_btn = 0;

    /*Get the pressed button's ID*/
    int8_t btn_act = button_get_pressed_id();

    if(btn_act >= 0) {
        data->state = LV_INDEV_STATE_PR;
        last_btn = btn_act;
    }
    else {
        data->state = LV_INDEV_STATE_REL;
    }

    /*Save the last pressed button's ID*/
    data->btn_id = last_btn;
}

/*Get ID  (0, 1, 2 ..) of the pressed button*/
static int8_t button_get_pressed_id(void)
{
    uint8_t i;

    /*Check to buttons see which is being pressed (assume there are 2 buttons)*/
    for(i = 0; i < 2; i++) {
        /*Return the pressed button's ID*/
        if(button_is_pressed(i)) {
            return i;
        }
    }

    /*No button pressed*/
    return -1;
}

/*Test if `id` button is pressed or not*/
static bool button_is_pressed(uint8_t id)
{

    /*Your code comes here*/

    return false;
}

#else /*Enable this file at the top*/

/*This dummy typedef exists purely to silence -Wpedantic.*/
typedef int keep_pedantic_happy;
#endif
