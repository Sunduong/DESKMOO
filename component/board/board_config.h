#ifndef BOARD_CONFIG_H
#define BOARD_CONFIG_H

#include <stdint.h>
#include "driver/gpio.h"

// ──────────────────────────── Shared SPI Bus Pin Definitions ────────────────────────────
// These pins are SHARED by LCD and SD card on the same SPI2 bus
#define SPI_MOSI_PIN        11     //Channel 2 of Logic Analyzer
#define SPI_MISO_PIN        12     //Channel 5 of Logic Analyzer
#define SPI_SCK_PIN         10      //Channel 0 of Logic Analyzer

// ──────────────────────────── Device CS Pin Definitions ────────────────────────────
#define SPI_LCD_CS_PIN      9       //Channel 1 of Logic Analyzer
#define SPI_SD_CS_PIN       13      //Channel 4 of Logic Analyzer
#define SPI_TOUCH_CS_PIN    14      

// ──────────────────────────── LCD-specific Pins ────────────────────────────
#define SPI_LCD_DC_PIN      8    //Channel 3 of Logic Analyzer
#define LCD_RESET_PIN       7
#define LCD_PANEL_BGR       1      // ST7796U color filter: 0 = RGB, 1 = BGR

// ──────────────────────────── SPI setting ────────────────────────────
// 4092 bytes holds whole RGB565 pixels and is aligned for DMA.
#define CHUNK_SIZE_PER_TRANSACTION  4092
#define SPI_BUS_MAX_TRANSFER_SIZE   (64 * 1024)
#define LCD_QUEUE_SIZE              7
#define LCD_SPI_CLOCK_HZ            (80000000) // 75 ns per cycle; ST7796U 4-wire SPI requires >= 66 ns

// ──────────────────────────── BUTTON setting ────────────────────────────
#define ENCODER_CLK_PIN         4
#define ENCODER_DT_PIN          5
#define ENCODER_SW_PIN          6

#endif //BOARD_CONFIG_H
