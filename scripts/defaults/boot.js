// Auto-start: draw the boot screen and load the input handlers.
clear();
lcd('HW-364', 0, 0);
lcd('Vuesp', 0, 18);
show();
log('boot', $info.firmware);
call('gpio_events');
