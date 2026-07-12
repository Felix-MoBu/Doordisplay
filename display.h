#pragma once
#include <LovyanGFX.hpp>


class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_GC9A01 _panel;
  lgfx::Bus_SPI _bus;

public:
  LGFX(void) {
    {  // SPI Bus config
      auto cfg = _bus.config();

      cfg.spi_host = SPI3_HOST;  // ESP32-S3 FSPI
      cfg.spi_mode = 0;
      cfg.freq_write = 40000000;
      cfg.freq_read = 16000000;

      cfg.pin_sclk = 10;
      cfg.pin_mosi = 11;
      cfg.pin_miso = 12;
      cfg.pin_dc = 8;

      _bus.config(cfg);
      _panel.setBus(&_bus);
    }

    {  // Panel config
      auto cfg = _panel.config();

      cfg.pin_cs = 9;
      cfg.pin_rst = 14;
      cfg.pin_busy = -1;

      cfg.panel_width = 240;
      cfg.panel_height = 240;

      cfg.offset_x = 0;
      cfg.offset_y = 0;

      cfg.invert = true;       // Set `true` if colors are inverted
      cfg.rgb_order = false;   // RGB or BGR order
      cfg.dlen_16bit = false;  // Use 8-bit mode


      _panel.config(cfg);
    }

    setPanel(&_panel);
  }
};