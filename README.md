# vuesp.hw364

![HW-364A / HW-364B](github/images/hw364/board.svg)

OLED-дисплей HW-364, функции `lcd`, `show`, `clear` и управление выводами. Прошивка **6.8.1**, web **6.8.2**.

Проект собран на базе шаблона [Vuesp](https://github.com/bondrogeen/vuesp): прошивка PlatformIO + web UI на Vue 3 и `vuesp-components`.

![Dashboard](github/images/screen/dashboard.webp)

## Документация

Подробное описание платы, распиновка, схема I2C, примеры скриптов и ограничения — в [DOCS.md](./DOCS.md).

## Плата и окружение

- PlatformIO env: `esp8266`
- Прошивка: `platformio.ini`
- Web UI: `vue/`
- Файловая система: LittleFS, веб-сборка попадает в `data/www`

## Сборка

```bash
cd vue
npm ci
npm run build-web
```

Полная сборка (web + прошивка):

```bash
cd vue
npm run build
```

Либо отдельно:

```bash
~/.platformio/penv/bin/pio run
~/.platformio/penv/bin/pio run -t buildfs
```

## Возможности

- локальный веб-интерфейс без облака;
- Wi-Fi AP+STA: точка доступа `vuesp.hw364-<ID>` и домашняя сеть одновременно;
- dashboard с GPIO4/5, PWM GPIO13 и ADC GPIO17;
- служебные порты GPIO12/14 заняты I2C-дисплеем;
- скрипты на bytecode с `lcd()`, `show()` и `clear()`;
- обновление прошивки и файловой системы через веб-интерфейс.

## CI

GitHub Actions собирает web UI, прошивку и LittleFS для указанных env, запускает тесты скриптов и публикует артефакты в релиз при пуше тега.

## Репозиторий

<https://github.com/bondrogeen/vuesp.hw364>
