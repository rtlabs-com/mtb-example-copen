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
#include <stdlib.h>

#include "slave.h"
#include "master.h"
#include "shell.h"

#include "version.h"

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
   printf (" Version %s\n", CO_VERSION);
   printf ("%s\n\n", DELIMITER_STR);
}

void start_demo (void)
{
}

static void master_entry (void * arg)
{
   int bitrate = (int)arg;
   master_init ("CAN0", bitrate);
}

int _cmd_master (int argc, char * argv[])
{
   BaseType_t retval;

   if (argc != 2)
   {
      shell_usage (argv[0], "wrong number of arguments");
      return -1;
   }

   int bitrate = strtoul (argv[1], NULL, 0);

   retval = xTaskCreate (
      master_entry,
      MAIN_TASK_NAME,
      MAIN_TASK_STACK_SIZE,
      (void *)bitrate,
      MAIN_TASK_PRIORITY,
      NULL);

   CY_ASSERT (retval == pdPASS);
   return 0;
}

const shell_cmd_t cmd_master = {
   .cmd = _cmd_master,
   .name = "master",
   .help_short = "Start CANopen master",
   .help_long =
   "master <bitrate>\n"
   "\n"
   "Start an example CANopen master with the given bitrate\n"
   "\r\n"
   "This application acts as the NMT (Network Management) master and SYNC\r\n"
   "message producer. The master node's PDO (Process Data Object) mapping\r\n"
   "is configured for peer-to-peer communication with a slave node\r\n"
   "operating at Node ID 1 (the default configuration). The PDO mapping\r\n"
   "establishes a cross-connected relationship where the master's TPDO1\r\n"
   "targets the slave's RPDO1, while the master's RPDO1 receives data from\r\n"
   "the slave's TPDO1.\r\n"
};

SHELL_CMD (cmd_master);

static void slave_entry (void * arg)
{
   int bitrate = (int)arg;
   slave_init ("CAN0", bitrate);
}

int _cmd_slave (int argc, char * argv[])
{
   BaseType_t retval;

   if (argc != 2)
   {
      shell_usage (argv[0], "wrong number of arguments");
      return -1;
   }

   int bitrate = strtoul (argv[1], NULL, 0);

   retval = xTaskCreate (
      slave_entry,
      MAIN_TASK_NAME,
      MAIN_TASK_STACK_SIZE,
      (void *)bitrate,
      MAIN_TASK_PRIORITY,
      NULL);

   CY_ASSERT (retval == pdPASS);
   return 0;
}

const shell_cmd_t cmd_slave = {
   .cmd = _cmd_slave,
   .name = "slave",
   .help_short = "Start CANopen slave",
   .help_long =
   "slave <bitrate>\n"
   "\n"
   "Start an example CANopen slave with the given bitrate\n"
   "\r\n"
   "This application sets up TPDO1 (Transmit Process Data Object 1) to\r\n"
   "publish the real-time state of two local input buttons (USER_BTN1 and\r\n"
   "USER_BTN2). Additionally it configures RPDO1 (Receive Process Data\r\n"
   "Object 1) to receive state for the two local LEDs (LED1 and LED2).\r\n"
};

SHELL_CMD (cmd_slave);

int _cmd_about (int argc, char * argv[])
{
   printf (
      "CANopen sample\r\n"
      "\r\n"
      "This example demonstrates how to enable CANopen connectivity using the\r\n"
      "C-Open middleware on the Infineon XMC7200 Evaluation Kit\r\n"
      "\r\n"
      "This application can be started in slave or master modes.\r\n"
      "When two boards running this example in different modes are connected\r\n"
      "on the same CANopen network, they establish a bidirectional control\r\n"
      "relationship. This configuration enables each board to remotely\r\n"
      "control the LEDs on its counterpart by pressing its local buttons.\r\n"
      "\r\n"
      "Type\r\n"
      "\r\n"
      "  help slave\r\n"
      "  help master\r\n"
      "\r\n"
      "to see help for the different modes.\r\n"
   );
   return 0;
}

const shell_cmd_t cmd_about = {
   .cmd = _cmd_about,
   .name = "about",
   .help_short = "about this application",
   .help_long = "Print information about this application"};

SHELL_CMD (cmd_about);

/* [] END OF FILE */
