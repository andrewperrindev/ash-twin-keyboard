#pragma once

#define VIAL_KEYBOARD_UID {0xBF, 0xAD, 0xAA, 0xA1, 0x33, 0xD1, 0x3F, 0x18}

#define SERIAL_USART_FULL_DUPLEX
#define SERIAL_USART_TX_PIN GP28
#define SERIAL_USART_RX_PIN GP29
#define SERIAL_USART_PIN_SWAP

#define RGB_MATRIX_SLEEP
#define RGB_MATRIX_MAXIMUM_BRIGHTNESS 100
#define RGB_MATRIX_SOLID_REACTIVE_GRADIENT_MODE

// Tell the half without USB about key presses on the other half, so reactive effects cross the gap.
#define SPLIT_TRANSPORT_MIRROR

// Taps needed to lock a TT() layer.
#define TAPPING_TOGGLE 3
