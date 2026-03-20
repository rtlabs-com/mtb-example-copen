import canopen


def main():

    network = canopen.Network()
    node = network.add_node(1, '../source/slave.eds')

    # This assumes socketcan. See
    # https://canopen.readthedocs.io/en/latest/network.html#canopen.Network.connect
    # for a list of supported CAN adapters
    network.connect(bustype='socketcan', channel='can0')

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
        while True:
            # Set leds = buttons whenever button state is received
            node.tpdo[1].wait_for_reception()
            buttons = node.tpdo["Buttons"].phys
            node.rpdo[1]["Leds"].phys = buttons
    except KeyboardInterrupt:
        print("\nShutting down...")
    finally:
        # Disconnect from CAN bus
        network.sync.stop()
        node.nmt.state = "RESET"
        network.disconnect()


if __name__ == "__main__":
    main()
