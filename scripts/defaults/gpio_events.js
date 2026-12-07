// GPIO examples: click toggles GPIO12, long press toggles GPIO13.
// Events come from ports with "isButton" enabled in the GPIO page.

on('btn_c', (gpio, value) => {
  $p12 = $p12 ? 0 : 1;
  log('btn_c', gpio, value, $p12);
});

on('btn_l', (gpio, value) => {
  $p13 = $p13 ? 0 : 255;
  log('btn_l', gpio, value, $p13);
});

on('btn_r', (gpio, value) => {
  log('btn_r', gpio, value);
});
