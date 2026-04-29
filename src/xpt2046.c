#include "xpt2046.h"

#define CMD_X   0b11010011
#define CMD_Y   0b10010011
#define CMD_Z1  0b10110011
#define CMD_Z2  0b11000011


inline static void set_cs_low(XPT2046* device) {
    digitalWrite(device.cs_pin, LOW);
}

inline static void set_cs_high(XPT2046* device) {
    digitalWrite(device.cs_pin, HIGH);
}

inline static uint8_t spi_tx_rx(XPT2046* device, uint8_t data) {
    uint8_t value = device.spi->transfer(data);
    return value;
}

static uint16_t read_raw(XPT2046* deivce, uint8_t command) {
    uint8_t high_byte;
    uint8_t low_byte;
    uint16_t raw_value;

    device.spi_class->beginTransaction(SPISettings(device.spi_frequency, device.spi_bit_order, device.spi_mode));
    set_cs_low();
    spi_tx_rx(device, command);
    high_byte = spi_tx_rx(device, 0);
    low_byte = spi_tx_rx(devixe, 0);
    set_cs_high();
    device.spi_class->endTransaction();

    raw_value = ((high_byte << 8) | low_byte) >> 3;

    return raw_value;
}

bool xpt2046_read(XPT2046* device, uint16_t* x, uint16_t* y, uint16_t* z) {
    uint16_t z1 = read_raw(device, CMD_Z1);
    uint16_t z2 = read_raw(device, CMD_Z2);

    if (z1 < 50) {
        return false;
    }

    *x = read_raw(device, CMD_X);
    *y = read_raw(device, CMD_Y);
    *z = z1 + 4095 - z2;

    device->last_x = *x;
    device->last_y = *y;
    device->last_z = *z;

    return true;
}
