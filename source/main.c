/*********************************************************************
 *        _       _         _
 *  _ __ | |_  _ | |  __ _ | |__   ___
 * | '__|| __|(_)| | / _` || '_ \ / __|
 * | |   | |_  _ | || (_| || |_) |\__ \
 * |_|    \__|(_)|_| \__,_||_.__/ |___/
 *
 * http://www.rt-labs.com
 * Copyright 2024 rt-labs AB, Sweden.
 * See LICENSE file in the project root for full license information.
 ********************************************************************/

#include "cybsp.h"
#include "cyhal.h"
#include "cy_log.h"

#include "cy_retarget_io.h"

#include <FreeRTOS.h>
#include <task.h>

#include "cy_log.h"
#include "osal_log.h"

#include "copen_demo_app.h"

#include "shell.h"
//#include "filesys.h"
#include <inttypes.h>

#define LED_ON           (false)
#define LED_OFF          (true)

void led_error(void)
{
   cyhal_gpio_write (CYBSP_USER_LED1, LED_OFF);
   cyhal_gpio_write (CYBSP_USER_LED2, LED_OFF);
   cyhal_gpio_write (CYBSP_USER_LED3, LED_OFF);
   	
   for (;;)
   {
       cyhal_gpio_toggle(CYBSP_USER_LED1);
       cyhal_gpio_toggle(CYBSP_USER_LED2);
       cyhal_gpio_toggle(CYBSP_USER_LED3);
       vTaskDelay(pdMS_TO_TICKS(1000));
   }
}

void init_leds (void)
{
   cyhal_gpio_init (
      CYBSP_USER_LED1,
      CYHAL_GPIO_DIR_OUTPUT,
      CYHAL_GPIO_DRIVE_STRONG,
      CYBSP_LED_STATE_OFF);

   cyhal_gpio_init (
      CYBSP_USER_LED2,
      CYHAL_GPIO_DIR_OUTPUT,
      CYHAL_GPIO_DRIVE_STRONG,
      CYBSP_LED_STATE_OFF);

   cyhal_gpio_init (
      CYBSP_USER_LED3,
      CYHAL_GPIO_DIR_OUTPUT,
      CYHAL_GPIO_DRIVE_STRONG,
      CYBSP_LED_STATE_OFF);
      
   /* default leds */
   cyhal_gpio_write (CYBSP_USER_LED1, LED_ON);
   cyhal_gpio_write (CYBSP_USER_LED2, LED_OFF);
   cyhal_gpio_write (CYBSP_USER_LED3, LED_OFF);
}

/* In the default DIGIO sample USER BTN 1 and 2 are mapped to input slot bit
 * 0 and 1.
 */
void init_buttons (void)
{
   cyhal_gpio_init (
      CYBSP_USER_BTN1,
      CYHAL_GPIO_DIR_INPUT,
      CYHAL_GPIO_DRIVE_PULLUP,
      CYBSP_BTN_OFF);

   cyhal_gpio_init (
      CYBSP_USER_BTN2,
      CYHAL_GPIO_DIR_INPUT,
      CYHAL_GPIO_DRIVE_PULLUP,
      CYBSP_BTN_OFF);
}

int app_log_output_callback (
   CY_LOG_FACILITY_T facility,
   CY_LOG_LEVEL_T level,
   char * logmsg)
{
   const char * level_str = "";

   (void)facility;

   switch (level)
   {
   case CY_LOG_OFF:
      /* Don't print */
      return 0;
   case CY_LOG_ERR:
      level_str = "[ERROR]";
      break;
   case CY_LOG_WARNING:
      level_str = "[WARN]";
      break;
   case CY_LOG_NOTICE:
      level_str = "[NOTE]";
      break;
   case CY_LOG_INFO:
      level_str = "[INFO]";
      break;
   case CY_LOG_DEBUG:
   default:
      level_str = "[DEBUG]";
      break;
   }

   return printf ("%7s %s", level_str, logmsg);
}

/*
 * uphy lib log function
 */

void os_log_cy (uint8_t type, const char * fmt, ...)
{
   int cy_log_level;
   char log_buf[256];
   va_list list;

   switch (LOG_LEVEL_GET (type))
   {
   case LOG_LEVEL_VERBOSE:
      cy_log_level = CY_LOG_DEBUG1;
      break;
   case LOG_LEVEL_DEBUG:
      cy_log_level = CY_LOG_DEBUG;
      break;
   case LOG_LEVEL_INFO:
      cy_log_level = CY_LOG_INFO;
      break;
   case LOG_LEVEL_WARNING:
      cy_log_level = CY_LOG_WARNING;
      break;
   case LOG_LEVEL_ERROR:
   case LOG_LEVEL_FATAL:
   default:
      cy_log_level = CY_LOG_ERR;
      break;
   }

   va_start (list, fmt);
   vsnprintf (log_buf, sizeof (log_buf), fmt, list);
   va_end (list);

   cy_log_msg (CYLF_MIDDLEWARE, cy_log_level, "%s", log_buf);
}

static void init_task (void * arg)
{
   /* Initialize logging
    * U-Phy messages are identified as CYLF_MIDDLEWARE */
   cy_log_init (CY_LOG_INFO, app_log_output_callback, NULL);

   /* use custom os_log implementation to route it to CY logs */
   os_log = os_log_cy;

   /* Start uart shell console */
   shell_console_init();

#if 0
   /* Mount filesystem on serial flash (needs to be done in task context) */
   fs_init();
#endif

   init_leds();

   init_buttons();

   start_demo();

   /* task done, delete itself */
   vTaskDelete (NULL);
}

void start_init_task (void)
{
   if (xTaskCreate (init_task, "init_task", 1024*2, NULL, 1, NULL) != pdPASS)
   {
      printf ("init_task failed to start\n");
   }
}

int main (void)
{
   cy_rslt_t result;

   /* Initialize the device and board peripherals */
    result = cybsp_init();
   if (result != CY_RSLT_SUCCESS)
   {
      CY_ASSERT (0);
   }
   
   /* init all subsystems in task context */
   start_init_task();

   /* Enable global interrupts */
   __enable_irq();

   /* Start the FreeRTOS scheduler. */
   vTaskStartScheduler();

   /* Should never get here. */
   CY_ASSERT (0);
}

__attribute__ ((noreturn)) void exit (int __status)
{
   printf ("exit called\n");
   CY_HALT();
   while (1)
      vTaskDelay (1000);
};

