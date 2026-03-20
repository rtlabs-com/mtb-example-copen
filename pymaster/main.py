import argparse
import time
import canopen


def main():
    parser = argparse.ArgumentParser(
        description='CANopen master demo - Controls a CANopen slave node by mirroring button inputs to LED outputs',
        epilog='Example: %(prog)s --bustype socketcan --channel can0 --bitrate 250000\n\n'
               'For a list of supported CAN adapters, see:\n'
               'https://canopen.readthedocs.io/en/latest/network.html#canopen.Network.connect',
        formatter_class=argparse.RawDescriptionHelpFormatter
    )
    parser.add_argument('--bustype', required=True,
                        help='CAN bus type (e.g., socketcan, pcan, kvaser)')
    parser.add_argument('--channel', required=True,
                        help='CAN channel (e.g., can0, /dev/pcanusb0)')
    parser.add_argument('--bitrate', type=int, default=250000,
                        help='CAN bitrate (default: 250000)')
    parser.add_argument('--eds', default='../source/slave.eds',
                        help='Path to EDS file (default: ../source/slave.eds)')
    args = parser.parse_args()

    network = canopen.Network()
    node = network.add_node(1, args.eds)

    network.connect(bustype=args.bustype, channel=args.channel, bitrate=args.bitrate)

    node.pdo.read()

    # Configure TPDO1
    node.tpdo[1].clear()
    node.tpdo[1].add_variable("Buttons")
    node.tpdo[1].trans_type = 1
    node.tpdo[1].enabled = True

    # Configure RPDO1
    node.rpdo[1].clear()
    node.rpdo[1].add_variable('Leds')
    node.rpdo[1].enabled = True

    node.pdo.save()

    # Transmit SYNC and RPDO1 every 10 ms
    network.sync.start(0.01)
    node.rpdo[1].start(0.01)

    # Change state to operational
    node.nmt.state = 'OPERATIONAL'

    try:
        print("Master loop running. Press Ctrl+C to exit.")
        spinner = ['|', '/', '-', '\\']
        spin_idx = 0
        last_print_time = 0
        buttons = 0
        last_buttons = None
        while True:
            # Set leds = buttons whenever button state is received
            node.tpdo[1].wait_for_reception()
            buttons = node.tpdo["Buttons"].phys
            node.rpdo[1]["Leds"].phys = buttons

            # Print status every 500ms or when button state changes
            current_time = time.time()
            button_changed = (buttons != last_buttons)
            if current_time - last_print_time >= 0.5 or button_changed:
                print(f"\rButtons: {buttons:08b} {spinner[spin_idx]}", end='', flush=True)
                spin_idx = (spin_idx + 1) % len(spinner)
                last_print_time = current_time
                if button_changed:
                    last_buttons = buttons
    except KeyboardInterrupt:
        print("\nShutting down...")
    finally:
        # Disconnect from CAN bus
        network.sync.stop()
        node.nmt.state = "RESET COMMUNICATION"
        network.disconnect()


if __name__ == "__main__":
    main()
