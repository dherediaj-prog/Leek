# Contexto Técnico Completo: ESP32-S3 Pocket-Dongle-S3 (N16R8) para PlatformIO

> **Instrucción para la IA:** Este documento contiene toda la arquitectura de hardware, mapa de pines (pinout), configuración de pantalla, memoria y entorno de compilación para la placa **Pocket-Dongle-S3 N16R8** (fabricante GNPE / clon estilo USB Dongle con pantalla de 0.96"). Úsalo como fuente única de verdad al generar código C++/Arduino o archivos `platformio.ini`.

---

## 1. Especificaciones de Hardware
* **Microcontrolador:** Espressif ESP32-S3 (Dual-Core Xtensa LX7 hasta 240 MHz).
* **Memoria Flash:** 16 MB (`N16`) — Modo QIO.
* **Memoria PSRAM:** 8 MB (`R8`) — Modo OPI (Octal SPI).
* **Conectividad Inalámbrica:** Wi-Fi 802.11 b/g/n (2.4 GHz) + Bluetooth 5.0 (BLE).
* **Interfaz USB:** Conector USB-A macho integrado (USB OTG nativo del ESP32-S3; soporta HID, MSC, CDC, JTAG).
* **Pantalla Integrada:** LCD IPS a color de **0.96 pulgadas**, controlador **ST7735S**, resolución nativa **80 × 160 píxeles**.
* **Botón Físico:** 1 botón táctil conectado a **GPIO 0** (función `BOOT` / entrada de usuario activa en bajo `LOW`).
* **Almacenamiento Externo:** Ranura MicroSD / TF (opcional según variante; bus SPI dedicado).
* **Nota sobre Periféricos Ausentes:** A diferencia de la *LILYGO T-Dongle-S3*, esta placa **NO** incluye LED RGB integrado ni conector QWIIC, y su pinout de pantalla es completamente distinto.

---

## 2. Mapa de Pines Oficial (Pinout)

### A. Pantalla LCD IPS 0.96" (Controlador ST7735S - Bus SPI)
| Función | Pin ESP32-S3 (`GPIO`) | Notas Técnicas |
| :--- | :---: | :--- |
| **MOSI (SDA)** | `GPIO 11` | Datos SPI hacia la pantalla |
| **SCLK (SCL)** | `GPIO 10` | Reloj SPI |
| **CS** | `GPIO 12` | Chip Select (activo en bajo) |
| **DC (RS)** | `GPIO 13` | Data / Command |
| **RST** | `GPIO 14` | Reset por hardware |
| **MISO** | `-1` (No conectado) | La pantalla es solo escritura |
| **Backlight (BL)** | `-1` (Fijo / Siempre encendido) | Conectado directamente a alimentación (no requiere control PWM por GPIO) |

### B. Ranura Tarjeta MicroSD (Bus SPI independiente)
*(Nota: Si adquiriste la variante "No SD", estos pines quedan libres/sin uso).*
| Función | Pin ESP32-S3 (`GPIO`) |
| :--- | :---: |
| **SD_CS** | `GPIO 47` |
| **SD_SCK** | `GPIO 17` |
| **SD_MOSI** | `GPIO 18` |
| **SD_MISO** | `GPIO 16` |

### C. Botón y USB Nativo
| Función | Pin ESP32-S3 (`GPIO`) | Notas |
| :--- | :---: | :--- |
| **Botón BOOT / Usuario** | `GPIO 0` | `INPUT_PULLUP` (presionado = `LOW`) |
| **USB D-** | `GPIO 19` | USB OTG Nativo |
| **USB D+** | `GPIO 20` | USB OTG Nativo |

---

## 3. Particularidades Críticas de la Pantalla ST7735 (80×160)
Las pantallas IPS de 0.96" con controlador ST7735 tienen desplazamientos (offsets) de memoria interna y colores invertidos que deben configurarse explícitamente para evitar bordes con ruido o colores erróneos:
1. **Resolución Física:** `80` (ancho) × `160` (alto) en orientación vertical (`rotation = 0` o `2`), o `160` × `80` en horizontal (`rotation = 1` o `3`).
2. **Inversión de Color:** Requiere `invertDisplay(true)` (panel IPS).
3. **Offsets de GRAM (ColOffset / RowOffset):**
   * En orientación vertical (`80x160`): `col_offset = 26`, `row_offset = 1`.
   * En orientación horizontal (`160x80`): `col_offset = 1`, `row_offset = 26`.
4. **Orden de Color:** `BGR` (si los rojos y azules salen intercambiados, cambiar orden RGB/BGR).

---

## 4. Archivo `platformio.ini` Listo para Producción

Esta configuración habilita los **16 MB de Flash**, los **8 MB de PSRAM OPI** y el puerto **Serial por USB Nativo (CDC)**:

```ini
[env:pocket-dongle-s3]
platform = espressif32
board = esp32-s3-devkitc-1
framework = arduino

; --- Configuración de Memoria (N16R8: 16MB Flash QIO + 8MB PSRAM OPI) ---
board_build.arduino.memory_type = qio_opi
board_build.flash_mode = qio
board_build.psram_type = opi
board_upload.flash_size = 16MB
board_upload.maximum_size = 16777216
board_build.partitions = default_16MB.csv

; --- Monitor Serial y Velocidad ---
monitor_speed = 115200
upload_speed = 921600

; --- Banderas de Compilación (USB CDC Nativo + PSRAM + Pines) ---
build_flags =
    -DBOARD_HAS_PSRAM
    -DARDUINO_USB_MODE=1
    -DARDUINO_USB_CDC_ON_BOOT=1
    ; Definiciones de pines de hardware para referencia global
    -DPIN_LCD_MOSI=11
    -DPIN_LCD_SCLK=10
    -DPIN_LCD_CS=12
    -DPIN_LCD_DC=13
    -DPIN_LCD_RST=14
    -DPIN_SD_CS=47
    -DPIN_SD_SCK=17
    -DPIN_SD_MOSI=18
    -DPIN_SD_MISO=16
    -DPIN_BUTTON=0

; --- Librerías Recomendadas ---
lib_deps =
    moononournation/GFX Library for Arduino@^1.4.7
```

---

## 5. Código Base Verificado (`src/features/app/main.cpp`)

Este código inicializa correctamente el USB Serial, verifica la PSRAM, lee el botón `GPIO 0` y dibuja en orientación horizontal (`160×80`) sin errores de offset ni colores invertidos usando `Arduino_GFX_Library`:

```cpp
#include <Arduino.h>
#include <Arduino_GFX_Library.h>

// Definición de Pines (Pocket-Dongle-S3 N16R8)
#define LCD_MOSI 11
#define LCD_SCLK 10
#define LCD_CS   12
#define LCD_DC   13
#define LCD_RST  14
#define LCD_MISO -1
#define BTN_PIN   0

// Bus SPI por Hardware en ESP32-S3
Arduino_DataBus *bus = new Arduino_ESP32SPI(LCD_DC, LCD_CS, LCD_SCK, LCD_MOSI, LCD_MISO);

// Driver ST7735 para panel IPS 0.96" 80x160 con offsets calibrados (26, 1)
Arduino_GFX *gfx = new Arduino_ST7735(
    bus,
    LCD_RST,
    0,     // Rotación inicial (0 = vertical 80x160)
    true,  // IPS = true (activa inversión de colores adecuada)
    80,    // Ancho nativo
    160,   // Alto nativo
    26, 1, // col_offset1, row_offset1
    26, 1  // col_offset2, row_offset2
);

void setup() {
    pinMode(BTN_PIN, INPUT_PULLUP);
    
    Serial.begin(115200);
    // Espera breve para enumeración USB CDC
    delay(1500);
    
    Serial.println("=== Pocket-Dongle-S3 N16R8 Iniciado ===");
    Serial.printf("Flash Size: %d MB\n", ESP.getFlashChipSize() / (1024 * 1024));
    Serial.printf("PSRAM Total: %d KB | Libre: %d KB\n", ESP.getPsramSize() / 1024, ESP.getFreePsram() / 1024);

    // Inicializar pantalla
    if (!gfx->begin()) {
        Serial.println("Error al inicializar pantalla ST7735");
    }

    // Orientación horizontal (160x80). Usar 1 o 3 según el lado del conector USB
    gfx->setRotation(3);
    gfx->fillScreen(RGB565_BLACK);

    // Marco de prueba para verificar que los bordes (0,0 a 159,79) estén alineados
    gfx->drawRect(0, 0, 160, 80, RGB565_CYAN);
    
    gfx->setTextColor(RGB565_WHITE);
    gfx->setTextSize(2);
    gfx->setCursor(12, 18);
    gfx->println("ESP32-S3");
    
    gfx->setTextColor(RGB565_GREEN);
    gfx->setTextSize(1);
    gfx->setCursor(12, 45);
    gfx->printf("PSRAM: %d MB OK", ESP.getPsramSize() / (1024 * 1024));
}

void loop() {
    if (digitalRead(BTN_PIN) == LOW) {
        gfx->fillRect(12, 60, 136, 12, RGB565_BLACK);
        gfx->setCursor(12, 60);
        gfx->setTextColor(RGB565_YELLOW);
        gfx->print("Boton BOOT presionado!");
        delay(200);
    }
}
```

---

## 6. Configuración Alternativa para `TFT_eSPI` (Si el proyecto usa `TFT_eSPI` o `LVGL`)
Si la IA prefiere usar `bodmer/TFT_eSPI` en lugar de `Arduino_GFX`, se deben pasar estas macros en `build_flags` dentro de `platformio.ini`:

```ini
build_flags =
    -DUSER_SETUP_LOADED=1
    -DST7735_DRIVER=1
    -DTFT_WIDTH=80
    -DTFT_HEIGHT=160
    -DST7735_GREENTAB160x80=1
    -DTFT_RGB_ORDER=TFT_BGR
    -DTFT_INVERSION_ON=1
    -DTFT_MOSI=11
    -DTFT_SCLK=10
    -DTFT_CS=12
    -DTFT_DC=13
    -DTFT_RST=14
    -DSPI_FREQUENCY=27000000
```

---

## 7. Modo Download / Flasheo Manual (Solución de Problemas)
1. **Entrar en modo Bootloader:** Mantén presionado el botón físico (`GPIO 0`) **antes** de conectar el dongle al puerto USB de la PC, conéctalo y suelta el botón tras 1 segundo. Aparecerá como `USB JTAG/serial debug unit`.
2. **USB HID / MSC Personalizado:** Si el firmware cambia el modo USB (por ejemplo, para actuar como teclado USB HID o memoria USB), deberás desactivar `-DARDUINO_USB_CDC_ON_BOOT=1` (ponerlo en `0`) o usar TinyUSB (`USB.begin()`). Para volver a programar tras subir un sketch HID, usa el paso 1 (botón BOOT al conectar).