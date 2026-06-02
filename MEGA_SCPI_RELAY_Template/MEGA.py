# MEGA.py

import pyvisa
import time
from pyvisa.constants import Parity, StopBits, ControlFlow

idn = 'arduino_MEGA_R1'

def find_MEGA():
    global MEGA
    rm = pyvisa.ResourceManager()
    resources = rm.list_resources()

    for res in resources:
        try:
            MEGA = rm.open_resource(res)
            # Only configure if it's a serial device (ASRL = serial port)
            if "ASRL" not in res:
                MEGA.close()
                continue

            MEGA.baud_rate = 115200
            MEGA.data_bits = 8
            MEGA.stop_bits = StopBits.one
            MEGA.parity = Parity.none
            MEGA.flow_control = ControlFlow.none
            MEGA.timeout = 2000
            MEGA.write_termination = '\n'
            MEGA.read_termination = '\n'

            time.sleep(2)  # Allow Arduino reset
            response = MEGA.query('*idn')
            # print("Searching for MEGA " + response)

            if response.strip() == idn:
                # print("Found " + response)
                return res # 🎯 Return the VISA address if match

        except Exception as e:
            pass
    return None  # ❌ Not found

# find_MEGA()

def close_MEGA():
    global MEGA
    MEGA.close()

def MEGA_Relay_State(relay_number, relay_state):
    global MEGA
    MEGA.write(f'relay,{relay_number},{relay_state}')

def MEGA_Relay_State_all_off(): # quick way to shut off relays
    global MEGA
    MEGA.write('allOff')
