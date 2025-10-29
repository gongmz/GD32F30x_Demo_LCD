/*!
    \file    main.c
    \brief   EXMC LCD demo

    \version 2025-08-20, V3.0.2, demo for GD32F30x
*/

/*
    Copyright (c) 2025, GigaDevice Semiconductor Inc.

    Redistribution and use in source and binary forms, with or without modification, 
are permitted provided that the following conditions are met:

    1. Redistributions of source code must retain the above copyright notice, this 
       list of conditions and the following disclaimer.
    2. Redistributions in binary form must reproduce the above copyright notice, 
       this list of conditions and the following disclaimer in the documentation 
       and/or other materials provided with the distribution.
    3. Neither the name of the copyright holder nor the names of its contributors 
       may be used to endorse or promote products derived from this software without 
       specific prior written permission.

    THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" 
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED 
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. 
IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, 
INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT 
NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR 
PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, 
WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) 
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY 
OF SUCH DAMAGE.
*/

#include "gd32f30x.h"
#include <stdio.h>
#include "gd32f303c_eval.h"
#include "gd32f303c_lcd_eval.h"
#include "touch_panel.h"
#include "picture.h"
#include "systick.h"
#include <stdio.h>

#include "lvgl.h"
#include "lv_port_disp.h"
#include "lv_port_indev.h"

#include "MultiTimer.h"
uint16_t a1=20;
uint16_t a2=120;
uint16_t a3=220;
uint16_t b1=10;
uint16_t b2=100;
uint16_t b3=200;
extern uint16_t device_code;
uint8_t error_string[]="Please press the button!";
extern uint16_t touch_ad_x,touch_ad_y;
char_format_struct char_format;

static struct
{
    MultiTimer app_timer;
    lv_obj_t * table;
} app_ctx;


/* turn on the LED according the pressed button */
void turn_on_led(uint8_t button_id);
/* get the touch area */
void get_touch_area(uint16_t x,uint16_t y,uint16_t *num_array);
/* find the position of max value in array */
uint8_t find_max(uint16_t* num_array);
/* change the picture of LED */
void change_picture(uint8_t button_id);

static void app_timer_callback(MultiTimer* timer, void* userData)
{
    static uint16_t count = 0;
    char buf[10];

    

    /*Fill the first column*/
    lv_table_set_cell_value(app_ctx.table, 0, 0, "Name");
    lv_table_set_cell_value(app_ctx.table, 1, 0, "Apple");
    lv_table_set_cell_value(app_ctx.table, 2, 0, "Banana");
    lv_table_set_cell_value(app_ctx.table, 3, 0, "Lemon");
    lv_table_set_cell_value(app_ctx.table, 4, 0, "Grape");

    count++;
    snprintf(buf, sizeof(buf), "%lu", count);
    /*Fill the second column*/
    lv_table_set_cell_value(app_ctx.table, 0, 1, buf);
    lv_table_set_cell_value(app_ctx.table, 1, 1, buf);
    lv_table_set_cell_value(app_ctx.table, 2, 1, buf);
    lv_table_set_cell_value(app_ctx.table, 3, 1, buf);
    lv_table_set_cell_value(app_ctx.table, 4, 1, buf);

    /*Set a smaller height to the table. It'll make it scrollable*/
    lv_obj_set_height(app_ctx.table, 200);
    lv_obj_center(app_ctx.table);
    MultiTimerStart(&app_ctx.app_timer, 1000, app_timer_callback, NULL);
}
/*!
    \brief      main function
    \param[in]  none
    \param[out] none
    \retval     none
*/
int main(void)
{
    /* initialize LEDs */
    gd_eval_led_init(LED2);
    gd_eval_led_init(LED3);
    gd_eval_led_init(LED4);
    gd_eval_led_init(LED5);
    
    /* configure systick */
    systick_config();
    /* configure EVAL_COM1 */
    gd_eval_com_init(EVAL_COM1);
    printf("GD32F30x EXMC LCD demo\r\n");

    MultiTimerInstall(sys_tick_read);

    /* configure the EXMC access mode */
    exmc_lcd_init();

    /* configure the GPIO of SPI touch panel */
    touch_panel_gpio_configure();

    delay_1ms(50);  

    /* LVGL init */
    lv_init();
    lv_port_disp_init();
    lv_port_indev_init();

    app_ctx.table = lv_table_create(lv_scr_act());
    MultiTimerStart(&app_ctx.app_timer, 1000, app_timer_callback, NULL);
    
    while(1)
    {
        MultiTimerYield();
        lv_task_handler();
    }
}

/*!
    \brief      find the position of max value in array
    \param[in]  none
    \param[out] none
    \retval     the position of max value in num_array array
*/
uint8_t find_max(uint16_t* num_array)
{
    int id;
    id=0;
    if(num_array[id]<num_array[1]){
        id=1;
    }
    if(num_array[id]<num_array[2]){
        id=2;
    }
    if(num_array[id]<num_array[3]){
        id=3;
    }
    if(num_array[id]==0){
        id=4;
    }
    return id;
}

/*!
    \brief      get the touch area
    \param[in]  x: the row-coordinate
    \param[in]  y: the column-coordinate
    \param[out] num_array: touch area array pointer
    \retval     none
*/
void get_touch_area(uint16_t x,uint16_t y,uint16_t *num_array)
{
      if((x<a1+70)&&(x>a1+30)&&(y>b1+30)&&(y<b1+70)){
          num_array[0]++;
      }else if((x<a2+70)&&(x>a2+30)&&(y>b1+30)&&(y<b1+70)){
          num_array[1]++;
      }else if((x<a1+70)&&(x>a1+30)&&(y>b2+30)&&(y<b2+70)){
          num_array[2]++;
      }else if((x<a2+70)&&(x>a2+30)&&(y>b2+30)&&(y<b2+70)){
          num_array[3]++;
      }
}

/*!
    \brief      change the picture of LED
    \param[in]  button_id: the id of button you just pressed
    \param[out] none
    \retval     none
*/
void change_picture(uint8_t button_id)
{
    uint8_t len_s;
    uint8_t *str;
    uint16_t i;
    
    /* draw picture on LCD screen */
    lcd_picture_draw(a1+30,b1+40,a1+30+40-1,b1+40+40-1,(uint16_t *)(image_off + BMP_HEADSIZE));
    lcd_picture_draw(a2+30,b1+40,a2+30+40-1,b1+40+40-1,(uint16_t *)(image_off + BMP_HEADSIZE));
    lcd_picture_draw(a1+30,b2+40,a1+30+40-1,b2+40+40-1,(uint16_t *)(image_off + BMP_HEADSIZE));
    lcd_picture_draw(a2+30,b2+40,a2+30+40-1,b2+40+40-1,(uint16_t *)(image_off + BMP_HEADSIZE));
    /* draw character on LCD screen */
    len_s=sizeof(error_string)-1;
    str = error_string;
    
    char_format.char_color = WHITE;
    for (i = 0; i < len_s; i++){
        lcd_char_display((30+8*i), 190, *str++, char_format);
    }
    
    switch(button_id){
        case 0:
            lcd_picture_draw(a1+30,b1+40,a1+30+40-1,b1+40+40-1,(uint16_t *)(image_on + BMP_HEADSIZE));
            break;
        case 1:
            lcd_picture_draw(a2+30,b1+40,a2+30+40-1,b1+40+40-1,(uint16_t *)(image_on + BMP_HEADSIZE));
            break;
        case 2:
            lcd_picture_draw(a1+30,b2+40,a1+30+40-1,b2+40+40-1,(uint16_t *)(image_on + BMP_HEADSIZE));
            break;
        case 3:
            lcd_picture_draw(a2+30,b2+40,a2+30+40-1,b2+40+40-1,(uint16_t *)(image_on + BMP_HEADSIZE));
            break;
        default:
            str = error_string;
            char_format.char_color = RED;
            for (i = 0; i < len_s; i++){
                lcd_char_display((30+8*i), 190, *str++, char_format);
            }
            break;
    }
}

/*!
    \brief      turn on the LED according the pressed button
    \param[in]  button_id: the id of button you just pressed
    \param[out] none
    \retval     none
*/
void turn_on_led(uint8_t button_id)
{
    /* firstly,turn off all the LEDs */
    gd_eval_led_off(LED2);
    gd_eval_led_off(LED3);
    gd_eval_led_off(LED4);
    gd_eval_led_off(LED5);
    
    switch(button_id){
        case 0:
            gd_eval_led_on(LED2);  /*!< turn on LED2 only */
            break;
        case 1:
            gd_eval_led_on(LED3);  /*!< turn on LED3 only */
            break;
        case 2:
            gd_eval_led_on(LED4);  /*!< turn on LED4 only */
            break;
        case 3:
            gd_eval_led_on(LED5);  /*!< turn on LED5 only */
            break;
        default:
            /* turn on all the LEDs */ 
            gd_eval_led_on(LED2);
            gd_eval_led_on(LED3);
            gd_eval_led_on(LED4);
            gd_eval_led_on(LED5);
            break;
    }
}

/* retarget the C library printf function to the USART */
int putchar(int ch)
{
    usart_data_transmit(EVAL_COM1, (uint8_t)ch);
    while(RESET == usart_flag_get(EVAL_COM1, USART_FLAG_TBE));
    return ch;
}

