# CANopen Industrial Connectivity Example

This example demonstrates how to enable CANopen connectivity using the **C-Open** middleware on the **Infineon XMC7200 Evaluation Kit (KIT_XMC72_EVK)**.

## About C-Open

This example leverages the [C-Open Middleware](https://github.com/rtlabs-com/mtb-mw-copen/blob/main/README.md), a lightweight, and portable CANopen stack designed for embedded systems.

## Features

- Demonstrates **CANopen integration** on the KIT_XMC72_EVK.
- Uses **C-Open middleware** to manage CANopen communications.
- Provides **reference examples** for evaluation and testing.

## Sample application

The sample application maps Button 1 and Button 2 to TPDO1. LED1 and LED2 are mapped to RPDO1.

The slave.eds file specifies the objects supported by the device. It can be imported into CANopen engineering tools to help configure and manage the network.

**Important:**
The runtime of the C-Open stack library is limited to **2 hours** in the evaluation version.
To obtain the **full version**, please contact your regional sales representative at **Infineon Technologies AG**.

---

## License

Refer to the license information provided in the [C-Open middleware repository](https://github.com/rtlabs-com/mtb-mw-copen/blob/main/README.md).
Ensure compliance with all licensing terms before deployment.

---

## Getting started

### Building and program application using Modus Toolbox

1. Launch **ModusToolbox™ v3.4** or later.
2. Go to **File → New Application**.
3. Select **KIT_XMC72_EVK** as the target board.
4. Under **Getting Started → Industrial Communication**, choose **CANopen Stack**.
5. Click **Finish** to create the project.
6. Build the project by selecting **Project → Build**.
7. Program the application:
   - In the **Quick Panel**, select
     **CANopen Program (KitProg3_MiniProg4)** as the launch target.

### Hardware setup

Connect the board to the CAN bus using the J19 connector.

| CANL   | CANH   | GND    |
|--------|--------|--------|
| J19[1] | J19[2] | J19[3] |

### Python CANopen master

This example contains a Python CANopen master that can be used to control the XMC72EVK. See the [README](pymaster/README.md) for more information.

### Command Line Interface
The Command Line Interface (CLI) is available on the EVK USB serial interface. It is used to launch and control the sample applications.

```
Default UART setting :
    - 115200 baud
    - 8 bits
    - No parity
    - 1 stop bit
```

A list of supported commands are displayed using the help command:

```
----------------------------------------------------------------------
 CANopen Demo
 Configure example app using this shell. Usage:
  'help'       - list of available commands
  'help <cmd>' - detailed help
  'about'      - for information on this application

 Built : Aug 21 2025 at 13:48:18
 Version 2.0.0+release-v0.6.0
----------------------------------------------------------------------

> Please start sample app from command prompt
>

> help
help                 - show help
reboot               - reboot the device
show_heap            - dump heap usage
>

```

## Requirements

- [ModusToolbox&trade;](https://www.infineon.com/modustoolbox) v3.4 or later (tested with v3.4)
- Board support package (BSP) minimum required version for :
   - KIT_XMC72_EVK: v1.0.0
- Programming language: C

## Supported toolchains (make variable 'TOOLCHAIN')

- GNU Arm&reg; Embedded Compiler v11.3.1 (`GCC_ARM`) - Default value of `TOOLCHAIN`

## Supported kits (make variable 'TARGET')

- [XMC7200 Evaluation Kit](https://www.infineon.com/KIT_XMC72_EVK) (`KIT_XMC72_EVK`)
