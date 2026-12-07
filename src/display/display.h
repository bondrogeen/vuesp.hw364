#ifndef DISPLAY_H
#define DISPLAY_H

// SSD1306 128x64 on the HW-364 board: I2C SDA = GPIO14, SCL = GPIO12.
// Also registers the script functions lcd(), show() and clear().
void setupDisplay();

#endif
