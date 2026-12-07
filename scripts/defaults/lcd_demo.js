// OLED demo: static screen, then blink GPIO13.
clear();
lcd('HW-364', 0, 0);
lcd('OLED demo', 0, 18);
show();

$u0 = 0;
while ($u0 < 3) {
  $p13 = 255;
  wait(300ms);
  $p13 = 0;
  wait(300ms);
  $u0 = $u0 + 1;
}

lcd('Done', 0, 36);
show();
log('lcd_demo done');
