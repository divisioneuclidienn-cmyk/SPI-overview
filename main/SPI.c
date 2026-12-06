#include <stdio.h>
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "esp_err.h"
#include <string.h>
#include "esp_log.h"
//#include "RadioLib.h"

#define SPI_HOST        SPI3_HOST // VSPI (on esp32)
#define CLK             14
#define MOSI            13
#define MISO            12
#define CS              27

#define CLOCK_SPEED_HZ  (1 * 1000000)

static const char * TAG = "SPI_EXAMPLE";

spi_device_handle_t spi_device1 = NULL;

void SPI_Init(void){
  // 1. Configuration du bus de données SPI
  spi_bus_config_t bus_cfg = {
    .mosi_io_num   = MOSI,
    .miso_io_num   = MISO,
    .sclk_io_num   = CLK,
    .quadwp_io_num = -1,  // 3eme fil (Quad SPI)
    .quadhd_io_num = -1,  // 4eme fil (QUAD SPI)
  };
  ESP_ERROR_CHECK(spi_bus_initialize(SPI_HOST, &bus_cfg, SPI_DMA_CH_AUTO));
  ESP_LOGI(TAG, "SPI bus initialized.");

  // 2. Configuration de l'interface du composant
  spi_device_interface_config_t device_config = {
    // Structure des préambules des trames SPI
    .command_bits     = 0,
    .address_bits     = 0,  
    .dummy_bits       = 0, 

    .clock_speed_hz   = CLOCK_SPEED_HZ,
    .duty_cycle_pos   = 128, // duty cycle du signal d'horloge (128 = 50%)
    .mode             = 0,
    .spics_io_num     = CS,
    .queue_size       = 3,
  };
  ESP_ERROR_CHECK(spi_bus_add_device(SPI_HOST, &device_config, &spi_device1));
  ESP_LOGI(TAG, "SPI device initialized.");
}

void spi_transmit(uint8_t * data, size_t lenght){
  spi_transaction_t t;
  memset(&t, 0, sizeof(t));


  spi_transaction_t spi_transaction = {
    .flags      = 0, 
    .length     = lenght * 8, // EN BITS !!!!!!!!!!!
    .rxlength   = 0,
    .tx_buffer  = data,
    .rx_buffer  = NULL,
  };
  ESP_ERROR_CHECK(spi_device_polling_transmit(spi_device1, &spi_transaction));
}

void app_main(void)
{
  SPI_Init();
  
  char txBuff[32] = "Test !";
  char rxBuff[32] = {0};

  spi_transaction_t t;
  memset(&t, 0, sizeof(t));
  t.length    = strlen(txBuff) * 8;
  t.tx_buffer = txBuff;
  t.rx_buffer = rxBuff;

  ESP_LOGI(TAG, "Sending : %s\n", txBuff);
  ESP_ERROR_CHECK(spi_device_transmit(spi_device1, &t));
  ESP_LOGI(TAG, "Received : %s\n", rxBuff);
}