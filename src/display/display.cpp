#include "./display.h"

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

#include "../const/features.h"
#if VUESP_SCRIPT
#include "../runner/bytecode/BytecodeService.h"
#endif

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDR 0x3C
#define TEXT_MAX 64

static Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#if VUESP_SCRIPT
static uint16_t valueToUint(const Value& value) {
  if (value.type == VAL_UINT) return (uint16_t)value.uintVal;
  if (value.type == VAL_INT && value.intVal > 0) return (uint16_t)value.intVal;
  return 0;
}

static bool lcdHandler(uint8_t paramCount, const Value* params, Value& result, void*) {
  if (paramCount < 3 || !params || params[0].type != VAL_STRING) return false;

  uint8_t len = params[0].stringVal.len;
  if (len > TEXT_MAX) len = TEXT_MAX;
  char text[TEXT_MAX + 1];
  if (len && params[0].stringVal.data) {
    memcpy(text, params[0].stringVal.data, len);
  }
  text[len] = '\0';

  display.setCursor(valueToUint(params[1]), valueToUint(params[2]));
  display.print(text);

  result.type = VAL_INT;
  result.intVal = 200;
  return true;
}

static bool showHandler(uint8_t, const Value*, Value& result, void*) {
  display.display();
  result.type = VAL_INT;
  result.intVal = 200;
  return true;
}

static bool clearHandler(uint8_t, const Value*, Value& result, void*) {
  display.clearDisplay();
  result.type = VAL_INT;
  result.intVal = 200;
  return true;
}
#endif

void setupDisplay() {
  Wire.begin(14, 12);

  if (display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    display.clearDisplay();
    display.setTextSize(2);
    display.setTextColor(WHITE);
    display.setCursor(0, 0);
    display.print("HW-364");
    display.setCursor(0, 18);
    display.print("Ready!");
    display.display();
  }

#if VUESP_SCRIPT
  bytecodeService.vm().registerFunction(20, lcdHandler);
  bytecodeService.vm().registerFunction(21, showHandler);
  bytecodeService.vm().registerFunction(22, clearHandler);
#endif
}
