# Guía de Migración: ESP32-C3 Zero → ESP32-S3 Mini

## Comparación de Características

| Característica | ESP32-C3 Zero | ESP32-S3 Mini |
|---|---|---|
| **Velocidad** | 160 MHz | 240 MHz ⭐ |
| **Núcleos** | 1 | 2 ⭐ |
| **GPIO disponibles** | 22 | 45 ⭐ |
| **RAM** | 400 KB | 512 KB ⭐ |
| **PSRAM** | No | Hasta 8 MB ⭐ |
| **Conectividad** | WiFi + BLE | WiFi + BLE + BT 5.0 ⭐ |
| **SPI dedicado** | Sí | Sí (+ más opciones) ⭐ |
| **ADC pins** | Limitados | Muchos más ⭐ |
| **Flash** | Depende del módulo | Depende del módulo |

⭐ = Mejor rendimiento

## Paso a Paso: Migración

### Paso 1: Preparar el Hardware

**Conexiones ESP32-C3 Zero (Original):**
```
GC9D01 Display 1          GC9D01 Display 2
     |                          |
     +---> CS (GPIO 5)    CS (GPIO 4) <---+
     +---> DC (GPIO 8)    DC (GPIO 8) <---+
     +---> RST (GPIO 3)   RST (GPIO 1) <--+
     +---> BL (GPIO 10)   BL (GPIO 9) <---+
     |
MOSI (GPIO 7), SCLK (GPIO 6) [SPI compartido]
```

**Conexiones ESP32-S3 Mini (Nueva):**
```
GC9D01 Display 1          GC9D01 Display 2
     |                          |
     +---> CS (GPIO 10)   CS (GPIO 9) <---+
     +---> DC (GPIO 8)    DC (GPIO 8) <---+
     +---> RST (GPIO 6)   RST (GPIO 7) <---+
     +---> BL (GPIO 45)   BL (GPIO 46) <--+
     |
MOSI (GPIO 11), SCLK (GPIO 12) [SPI compartido]
```

### Paso 2: Descargar la Configuración

1. Descarga el archivo `CONFIG_ESP32S3MINI_TEMPLATE.h` desde la carpeta `examples/`
2. Cópialo a tu ejemplo (ej: `examples/03_Animated_Eye1/`)
3. Renómbralo a `config_s3mini.h` (opcional, pero recomendado)

### Paso 3: Modificar el Sketch Principal

**En tu archivo .ino (ej: `03_Animated_Eye1.ino`):**

**Cambio 1: Incluir la configuración correcta**
```cpp
// Comentar la configuración actual:
// #include "config.h"

// Descomenta la configuración para ESP32-S3 Mini:
#include "config_s3mini.h"
```

**Cambio 2: Actualizar los pines en el .ino**

Busca estas líneas y actualízalas:
```cpp
// ANTES (ESP32-C3 Zero):
#define device_A_CS  6
#define device_B_CS  2
#define BL1 1
#define BL2 3

// DESPUÉS (ESP32-S3 Mini):
#define device_A_CS  10
#define device_B_CS  9
#define BL1 45
#define BL2 46
#define RST1 6
#define RST2 7
```

### Paso 4: Configurar Arduino IDE

1. **Seleccionar la placa:**
   - `Tools > Board > esp32 > ESP32-S3 Mini`

2. **Configurar opciones de compilación:**
   - Flash Size: `16MB` (o la que tenga tu módulo)
   - PSRAM: `OPI PSRAM` (si disponible)
   - Core Debug Level: `None`

3. **Puerto COM:**
   - Selecciona el puerto correcto (probablemente diferente)

### Paso 5: Verificar User_Setup.h

En `libraries/TFT_eSPI/User_Setup.h`, asegúrate de que los pines SPI sean correctos:

```cpp
// Para ESP32-S3 Mini, verifica:
#define TFT_MOSI 11
#define TFT_SCLK 12
#define TFT_MISO 13
```

Si el archivo tiene configuración para ESP32-C3, necesitas actualizar estos valores.

### Paso 6: Compilar y Cargar

1. Haz clic en "Verify" (✓) para compilar
2. Si la compilación es exitosa, conecta la placa y haz clic en "Upload"
3. Abre el Serial Monitor para ver mensajes de depuración

## Configuraciones Adicionales para ESP32-S3 Mini

### Activar Joystick (Nueva Opción)

ESP32-S3 tiene más pines ADC disponibles, perfectos para joystick:

En `config_s3mini.h`, descomenta:
```cpp
#define JOYSTICK_X_PIN 1  // GPIO1 (ADC1_CH0)
#define JOYSTICK_Y_PIN 2  // GPIO2 (ADC1_CH1)
```

### Activar Sensor de Luz

Perfecto para reacciones del iris:
```cpp
#define LIGHT_PIN 3  // GPIO3 (ADC1_CH2)
```

### Botones de Guiño Individual

Con más pines disponibles:
```cpp
#define LH_WINK_PIN 14  // Botón para ojo izquierdo
#define RH_WINK_PIN 15  // Botón para ojo derecho
```

## Posibles Problemas y Soluciones

### Problema: "Board not found" o "Port not available"

**Solución:**
- Instala el driver CH340 desde https://www.wch-ic.com/downloads/CH341SER_ZIP.html
- Reinicia Arduino IDE
- Reconecta la placa USB

### Problema: Error de compilación "undefined reference to..."

**Solución:**
- Asegúrate de que has comentado la línea `#include "config.h"`
- Verifica que `config_s3mini.h` está en el mismo directorio
- Limpiar caché: `Sketch > Clean` (si existe)

### Problema: El display permanece en blanco

**Solución:**
1. Verifica todas las conexiones (especialmente CS y RST)
2. Aumenta `SPI_FREQUENCY` gradualmente en User_Setup.h
3. Comprueba que los pines DC estén correctos
4. Prueba ejecutar el ejemplo `00_DualEye_Pin_Test` para diagnosticar

### Problema: Animación muy lenta

**Solución:**
ESP32-S3 debería ser MÁS rápido. Si es lento:
- Asegúrate de que PSRAM está habilitado en IDE
- Aumenta `SPI_FREQUENCY` a 40 MHz o 80 MHz
- Reduce `frameTime` en el sketch (prueba con 50 en lugar de 70)

### Problema: Compilación falla por falta de memoria

**Solución:**
ESP32-S3 tiene más memoria, pero si persiste:
- En IDE, aumenta la partición: `Tools > Partition Scheme > Huge APP`
- Desactiva PSRAM si no lo necesitas

## Tabla de Referencia Rápida

### Mapeo de Pines

| Función | ESP32-C3 Zero | ESP32-S3 Mini | Notas |
|---|---|---|---|
| MOSI | 7 | 11 | Datos SPI hacia display |
| SCLK | 6 | 12 | Reloj SPI |
| MISO | 2 | 13 | Datos desde display |
| CS Eye 1 | 5 | 10 | Chip select |
| CS Eye 2 | 4 | 9 | Chip select |
| DC | 8 | 8 | **Igual en ambas** ✓ |
| RST Eye 1 | 3 | 6 | Reset |
| RST Eye 2 | 1 | 7 | Reset |
| BL1 | 10 | 45 | Backlight |
| BL2 | 9 | 46 | Backlight |

### Pines ADC Recomendados (ESP32-S3)

| Periférico | GPIO | ADC Channel |
|---|---|---|
| Joystick X | 1 | ADC1_CH0 |
| Joystick Y | 2 | ADC1_CH1 |
| Light Sensor | 3 | ADC1_CH2 |
| (Disponible) | 4 | ADC1_CH3 |
| (Disponible) | 5 | ADC1_CH4 |
| (Disponible) | 14 | ADC2_CH5 |

## Validación Post-Migración

Después de migrar, verifica:

1. ✅ La compilación no tiene errores
2. ✅ Los ojos aparecen en ambos displays
3. ✅ Las animaciones son suaves
4. ✅ El parpadeo funciona
5. ✅ (Opcional) Joystick responde si está conectado
6. ✅ Backlight se enciende/apaga
7. ✅ No hay ruido visual en los displays

## Beneficios después de Migrar

- 🚀 **50% más rápido** - Mejor rendimiento de animaciones
- 💾 **Más memoria** - PSRAM permite gráficos más complejos
- 🎮 **Más periféricos** - Más GPIO para sensores y botones
- 🔧 **Mejor compatibilidad** - ESP32-S3 es más nuevo y mejor soportado
- ⚡ **Mejor SPI** - Velocidades más altas posibles (hasta 80 MHz)

## Contacto y Soporte

Si encuentras problemas durante la migración:
1. Revisa la sección "Problemas y Soluciones" arriba
2. Verifica los pines en config_s3mini.h
3. Consulta la documentación oficial:
   - [ESP32-S3 Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/)
   - [TFT_eSPI GitHub](https://github.com/Bodmer/TFT_eSPI)

---

**Última actualización:** 2026-06-10
