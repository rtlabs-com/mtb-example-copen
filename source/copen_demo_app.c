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

#include "cy_retarget_io.h"
#include "cybsp.h"
#include "cyhal.h"
#include "cy_log.h"

/* FreeRTOS header file */
#include <FreeRTOS.h>
#include <event_groups.h>
#include <task.h>

#include <inttypes.h>

#include "slave.h"
#include "slaveinfo.h"
#include "shell.h"

#define MAIN_TASK_NAME       ("can_main")
#define MAIN_TASK_STACK_SIZE (1024*4)
#define MAIN_TASK_PRIORITY   (tskIDLE_PRIORITY + 1)

void shell_print_start_banner (void)
{
   const char DELIMITER_STR[] =
      "----------------------------------------------------------------------";
   /* \x1b[2J\x1b[;H - ANSI ESC sequence for clear screen */
   printf ("\x1b[2J\x1b[;H");
   printf ("\n%s\n", DELIMITER_STR);
   printf (" CANopen Demo\n");
   printf (" Configure example app using this shell. Usage:\n");
   printf ("  'help'       - list of available commands\n");
   printf ("  'help <cmd>' - detailed help\n");
   printf ("  'about'      - for information on this application\n\n");
   printf (" Built : %s\n", __DATE__ " at " __TIME__);
   // add version printf (" U-Phy : %s\n", up_version());
   printf ("%s\n\n", DELIMITER_STR);
}

static void can_demo_task (void * pvParameters)
{
   (void)pvParameters;

#ifdef UNIT_TEST
   return gtest_main(0, NULL);
#endif

   vTaskDelay (1000);

   slave_init ("CAN0", 250000);
   //slaveinfo("CAN0", 1, 100000);

   printf ("Application is running\n");

   for (;;)
   {
      /* Block task for USER_LED_TOGGLE_PERIOD_MS. */
      vTaskDelay (10000);
      cyhal_gpio_toggle (CYBSP_USER_LED);
   }
}

void start_demo (void)
{
   BaseType_t retval;

   retval =  xTaskCreate (
      can_demo_task,
      MAIN_TASK_NAME,
      MAIN_TASK_STACK_SIZE,
      NULL,
      MAIN_TASK_PRIORITY,
      NULL);

   if (retval != pdPASS)
   {
      CY_ASSERT (0);
   }
}

int _cmd_about (int argc, char * argv[])
{
   printf ("\r\nCANopen Demo\r\n\r\n");
   printf ("This user example shows how to implement CANopen\r\n"
           "connectivity using the c-open middleware. \r\n"
           "The application implements ---- FIXME\r\n");
   return 0;
}

const shell_cmd_t cmd_about = {
   .cmd = _cmd_about,
   .name = "about",
   .help_short = "about this application",
   .help_long = "Print information about this application"};

SHELL_CMD (cmd_about);

/* [] END OF FILE */
