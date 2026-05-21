# TinyML ESP32 + Wokwi

Небольшая модель (2 входа → 1 выход) для ESP32: обучение в Docker, экспорт в TFLite / C header / MicroPython, прошивка через PlatformIO, проверка в [Wokwi](https://wokwi.com).

Репозиторий: [SaidSun/timy-ml-test](https://github.com/SaidSun/timy-ml-test)

## Git и Docker

| Действие | URL |
|----------|-----|
| `git clone` / `git push` с ПК (SSH) | `git@github.com:SaidSun/timy-ml-test.git` |
| `git clone` в контейнере `init_repo` (HTTPS) | `https://github.com/SaidSun/timy-ml-test.git` |

В [`docker-compose.yml`](docker-compose.yml) по умолчанию задан HTTPS URL для клонирования в Docker.

## Обучение модели (Docker)

### Вариант A — репозиторий уже склонирован

```bash
git clone git@github.com:SaidSun/timy-ml-test.git
cd timy-ml-test
docker compose up --build
```

Сервис `init_repo` увидит `platformio.ini` и пропустит клонирование.

### Вариант B — пустая папка, код подтянется из Git

Скопируйте в пустую папку `docker-compose.yml`, `Dockerfile`, `requirements.txt` (URL репозитория уже в compose по умолчанию). При необходимости переопределите в `.env` из [`.env.example`](.env.example):

```bash
docker compose up --build
```

## Артефакты после train

| Файл | Назначение |
|------|------------|
| `models/model.tflite` | TensorFlow Lite |
| `include/model.h` | C-массив для ArduTFLite / TFLM |
| `micropython/esp32_wokwi/model_weights.py` | веса для MicroPython |

## Сборка прошивки и Wokwi

Локально (нужны PlatformIO и Wokwi extension):

```bash
pio run -e esp32_ardutflite
```

Прошивка копируется в `wokwi/build/`. Симулятор: откройте `wokwi/diagram.json` → **Wokwi: Start Simulator**.

Другие runtime: `esp32_chirale_tflm`, `esp32_raw_tflite`, `esp32_eloquent` — см. `docs/runtime-variants.md`.

## Структура репозитория

```text
train/           — обучение и экспорт
src/             — варианты прошивки ESP32
platformio.ini
wokwi/           — схема симулятора
micropython/     — baseline MicroPython
docs/
docker-compose.yml
Dockerfile
requirements.txt
```

Сгенерированные модели в git не коммитятся (см. `.gitignore`).
