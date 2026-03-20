/*********************************************************************
 *        _       _         _
 *  _ __ | |_  _ | |  __ _ | |__   ___
 * | '__|| __|(_)| | / _` || '_ \ / __|
 * | |   | |_  _ | || (_| || |_) |\__ \
 * |_|    \__|(_)|_| \__,_||_.__/ |___/
 *
 * www.rt-labs.com
 * Copyright 2017 rt-labs AB, Sweden.
 *
 * This software is dual-licensed under GPLv3 and a commercial
 * license. See the file LICENSE.md distributed with this software for
 * full license information.
 ********************************************************************/

#include "cyhal.h"
#include "cybsp.h"

#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "co_api.h"
#include "co_obj.h"

#include "osal.h"

/* This example contains the application logic to control the leds of
   a remote board using local buttons, and vice-versa.

   The example configures two PDO:s
   - 0x181 - 8-bit TPDO, contains button state
   - 0x201 - 8-bit RPDO, contains led state
*/

/* Default node ID for this sample */
#define DEFAULT_NODE_ID 1      /* NOTE: master sample assumes this node id is 1 */

static char mfr_device_name[] = "CANopen sample slave";
static char mfr_hw_version[]  = "1.0";
static char mfr_sw_version[]  = "1.0";

typedef struct processdata
{
   uint8_t buttons;             /* 8-bit TPDO */
   uint8_t leds;                /* 8-bit RPDO */
} processdata_t;

static processdata_t processdata;
static os_sem_t * sync_sem;

/* Entry descriptor for Device type (1000h) */
static const co_entry_t OD1000[] = {
   {0x00, OD_RO, DTYPE_UNSIGNED32, 32, 0x12345678, NULL},
};

/* Entry descriptor for Manufacturer device name (1008h) */
static const co_entry_t OD1008[] = {
   {0x00, OD_RO, DTYPE_VISIBLE_STRING, 8 * sizeof (mfr_device_name), 0, mfr_device_name},
};

/* Entry descriptor for Manufacturer hardware version (1009h) */
static const co_entry_t OD1009[] = {
   {0x00, OD_RO, DTYPE_VISIBLE_STRING, 8 * sizeof (mfr_hw_version), 0, mfr_hw_version},
};

/* Entry descriptor for Manufacturer software version (100Ah) */
static const co_entry_t OD100A[] = {
   {0x00, OD_RO, DTYPE_VISIBLE_STRING, 8 * sizeof (mfr_sw_version), 0, mfr_sw_version},
};

/* Entry descriptor for Identity object (1018h) */
static const co_entry_t OD1018[] = {
   {0x00, OD_RO, DTYPE_UNSIGNED8, 8, 4, NULL},
   {0x01, OD_RO, DTYPE_UNSIGNED32, 32, 1, NULL},
   {0x02, OD_RO, DTYPE_UNSIGNED32, 32, 2, NULL},
   {0x03, OD_RO, DTYPE_UNSIGNED32, 32, 3, NULL},
   {0x04, OD_RO, DTYPE_UNSIGNED32, 32, 4, NULL},
};

/* Entry descriptor for 8-bit input (2000h) */
static const co_entry_t OD2000[] = {
   {0x00, OD_NOTIFY | OD_RW | OD_RPDO | OD_TRANSIENT, DTYPE_UNSIGNED8, 8, 0, &processdata.leds},
};

/* Entry descriptor for sample 8-bit output (2001h) */
static const co_entry_t OD2001[] = {
   {0x00, OD_RO | OD_TPDO, DTYPE_UNSIGNED8, 8, 0, &processdata.buttons},
};

/* Object dictionary for the slave. Note that some objects are defined
   and handled by the stack. */
static const co_obj_t od[] = {
   // clang-format off
   {0x1000, OTYPE_VAR,    0,               OD1000, NULL},
   {0x1001, OTYPE_VAR,    0,               OD1001, co_od1001_fn},
   {0x1003, OTYPE_ARRAY,  MAX_ERRORS,      OD1003, co_od1003_fn},
   {0x1005, OTYPE_VAR,    0,               OD1005, co_od1005_fn},
   {0x1006, OTYPE_VAR,    0,               OD1006, co_od1006_fn},
   {0x1007, OTYPE_VAR,    0,               OD1007, co_od1007_fn},
   {0x1008, OTYPE_VAR,    0,               OD1008, NULL},
   {0x1009, OTYPE_VAR,    0,               OD1009, NULL},
   {0x100A, OTYPE_VAR,    0,               OD100A, NULL},
   {0x100C, OTYPE_VAR,    0,               OD100C, co_od100C_fn},
   {0x100D, OTYPE_VAR,    0,               OD100D, co_od100D_fn},
   {0x1010, OTYPE_ARRAY,  4,               OD1010, co_od1010_fn},
   {0x1011, OTYPE_ARRAY,  4,               OD1011, co_od1011_fn},
   {0x1014, OTYPE_VAR,    0,               OD1014, co_od1014_fn},
   {0x1015, OTYPE_VAR,    0,               OD1015, co_od1015_fn},
   {0x1016, OTYPE_ARRAY,  MAX_HEARTBEATS,  OD1016, co_od1016_fn},
   {0x1017, OTYPE_VAR,    0,               OD1017, co_od1017_fn},
   {0x1018, OTYPE_RECORD, 4,               OD1018, NULL},
   {0x1019, OTYPE_VAR,    0,               OD1019, co_od1019_fn},
   {0x1020, OTYPE_ARRAY,  2,               OD1020, co_od1020_fn},
   {0x1028, OTYPE_ARRAY,  MAX_EMCY_COBIDS, OD1028, co_od1028_fn},
   {0x1029, OTYPE_ARRAY,  1,               OD1029, co_od1029_fn},
   {0x1400, OTYPE_RECORD, 5,               OD1400, co_od1400_fn},
   {0x1600, OTYPE_RECORD, MAX_PDO_ENTRIES, OD1600, co_od1600_fn},
   {0x1800, OTYPE_RECORD, 6,               OD1800, co_od1800_fn},
   {0x1A00, OTYPE_RECORD, MAX_PDO_ENTRIES, OD1A00, co_od1A00_fn},
   {0x2000, OTYPE_VAR,    0,               OD2000, NULL},
   {0x2001, OTYPE_VAR,    0,               OD2001, NULL},
   {0},
   // clang-format on
};

/* Default values to be set when the NMT state INIT is entered */
static const co_default_t od_defaults[] = {
   {0x1400, 1, 0x200 + DEFAULT_NODE_ID}, /* Setup 1 RPDO */
   {0x1600, 0, 0x01},                    /* One mapping */
   {0x1600, 1, 0x20000008},              /* Map 2000h to RPDO (8 bits) */
   {0x1800, 1, 0x180 + DEFAULT_NODE_ID}, /* Setup 1 TPDO */
   {0x1A00, 0, 0x01},                    /* One mapping */
   {0x1A00, 1, 0x20010008},              /* Map 2001h to TPDO (8 bits) */
   {0x2000, 0, 0x0},                     /* Default value for leds */
   {0x2001, 0, 0x0},                     /* Default value for buttons */
   {0}};

/* Called when NMT command Reset node is received */
static void cb_reset (co_net_t * net)
{
   /* Optionally reset hardware */
   NVIC_SystemReset();
}

/* Called when SYNC is received */
static void cb_sync (co_net_t * net)
{
   /* Signal SYNC semaphore */
   os_sem_signal (sync_sem);
}

/* Called when RPDO is received (if OD_NOTIFY is set) */
static void cb_notify (co_net_t * net, uint16_t index, uint8_t subindex)
{
}

int slave_init (const char * canif, int bitrate)
{
   co_cfg_t cfg = {
      .node      = DEFAULT_NODE_ID,
      .bitrate   = bitrate,
      .od        = od,
      .defaults  = od_defaults,
      .cb_reset  = cb_reset,
      .cb_sync   = cb_sync,
      .cb_notify = cb_notify,
   };

   printf ("CANopen slave node:%d @ %d bps\n", cfg.node, bitrate);

   sync_sem = os_sem_create (0);

   /* Initialise and start stack */
   co_net_t * net = co_init (canif, &cfg);
   if (net == NULL)
   {
      printf ("Init failed\n");
      return -1;
   }

   /* Initialise client */
   co_client_t * client = co_client_init (net);
   if (client == NULL)
   {
      printf ("Client init failed\n");
      return -1;
   }

   for (;;)
   {
      /* Wait for SYNC */
      os_sem_wait (sync_sem, OS_WAIT_FOREVER);

      processdata.buttons =
         (cyhal_gpio_read (CYBSP_USER_BTN1) ? 0 : 0x01) |
         (cyhal_gpio_read (CYBSP_USER_BTN2) ? 0 : 0x02);

      cyhal_gpio_write (CYBSP_USER_LED1, (processdata.leds & 0x01) == 0);
      cyhal_gpio_write (CYBSP_USER_LED2, (processdata.leds & 0x02) == 0);

   }

   return 0;
}
