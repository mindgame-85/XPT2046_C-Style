#pragma once

#include <arduino.h>
#include <SPI.h>


typedef struct {
    SPIClass    SPI_class;

    uint32_t    spi_frequency;
    uint8_t     spi_bit_order = MSBFIRST;
    uint8_t     spi_mode;

    uint8_t     pin_cs;

    uint8_t     rotation = 0;
    uint16_t    screen_width = 480;
    uint16_t    screen_height = 320;

    uint16_t    x_raw_min = 240;
    uint16_t    x_raw_max = 3850;
    uint16_t    y_raw_min = 180;
    uint16_t    y_raw_max = 3850;

    uint16_t    last_x;
    uint16_t    last_y;
    uint16_t    last_z;
} XPT2046;


bool xpt2046_read(XPT2046* device, uint16_t* x, uint16_t* y, uint16_t* z);
