# Diagramas de Conexión y Pinout

## 1. ESP32-C3 Zero con Dos Displays GC9D01

### Vista de Pines ESP32-C3 Zero

```
                    ┌─────────────────────────────┐
                    │    ESP32-C3 Zero (RISC-V)   │
                    │                             │
                    │   +5V  GND  RST  GPIO5V     │
                    │                             │
         UART TX ◄──┤ GPIO21         GPIO20       │
         UART RX ──►│ GPIO20         GPIO19       │
                    │                             │
      Joystick Y ◄──┤ GPIO0 (ADC)    GPIO18 (ADC)│──► Joystick X
                    │                             │
      Light Sen ◄───┤ GPIO1 (ADC)    GPIO8 (DC)  │──► Display DC
                    │                             │
    Wink Left ◄─────┤ GPIO2          GPIO7 (MOSI)│──► SPI MOSI
                    │                             │
    Wink Right◄─────┤ GPIO3          GPIO6 (SCLK)│──► SPI SCLK
                    │                             │
    Blink Button◄───┤ GPIO4 (CS2)    GPIO5 (CS1) │──► Display 1 CS
                    │                             │
      BL Eye 2 ◄────┤ GPIO9          GPIO10(BL1) │──► BL Eye 1
                    │                             │
      RST Eye 2◄────┤ GPIO1          GPIO3 (RST1)│──► Reset Eye 1
                    │                             │
       GND (-)◄─────┤ GND            GND         │──► GND (-)
                    │                             │
                    │   3V3 (VCC)    VCC         │
                    └─────────────────────────────┘

SPI Compartido (MOSI GPIO7, SCLK GPIO6)
```

### Diagrama Físico de Conexión

```
                    ┌──────────────────┐
                    │   GC9D01 Eye 1   │
                    │  (240x240 Round)  │
                    │                  │
                    │ GND    VCC(3.3V) │
                    │ CS  GPIO5        │
                    │ DC  GPIO8        │
                    │ SDA GPIO7(MOSI)  │
                    │ SCL GPIO6(SCLK)  │
                    │ RST GPIO3        │
                    │ BL  GPIO10       │
                    └──────────────────┘
                            ▲
                            │ (SPI Bus)
                            │
                    ┌───────┴────────┐
                    │                │
              ESP32-C3 Zero         GC9D01 Eye 2
             (Puerto USB)           (240x240 Round)
                    │                │
                    │                │
                 (SPI)             (SPI)
                    │                │
                    │ Shared MOSI    │
                    │ Shared SCLK    │
                    │ GPIO4(CS2)     │
                    │ GPIO1(RST2)    │
                    │ GPIO9(BL2)     │
                    └────────────────┘

PINES UTILIZADOS EN ESP32-C3:
├─ SPI (Shared)
│  ├─ GPIO7  : MOSI (Master Out, Slave In)
│  ├─ GPIO6  : SCLK (Serial Clock)
│  └─ GPIO13 : MISO (Master In, Slave Out) - Opcional
│
├─ Display 1
│  ├─ GPIO5  : CS (Chip Select)
│  ├─ GPIO3  : RST (Reset)
│  ├─ GPIO10 : BL (Backlight)
│
├─ Display 2
│  ├─ GPIO4  : CS (Chip Select)
│  ├─ GPIO1  : RST (Reset)
│  ├─ GPIO9  : BL (Backlight)
│
├─ DC (Ambos displays)
│  └─ GPIO8  : DC (Data/Command)
│
├─ Opcionales (Entrada)
│  ├─ GPIO0  : Botón Blink
│  ├─ GPIO18 : Joystick X (ADC)
│  ├─ GPIO2  : Joystick Y (ADC)
│  └─ GPIO1  : Light Sensor (ADC)
│
└─ Alimentación
   ├─ 3.3V   : VCC (Displays y sensores)
   └─ GND    : Ground común
```

---

## 2. ESP32-S3 Mini con Dos Displays GC9D01

### Vista de Pines ESP32-S3 Mini

```
                    ┌──────────────────────────────┐
                    │    ESP32-S3 Mini (Dual Core) │
                    │      240MHz, 8MB PSRAM       │
                    │                              │
            USB ───>│ USB D+  D-                   │
                    │                              │
    Joystick X ◄────┤ GPIO1(ADC)  GPIO11(MOSI)   │──► SPI MOSI
    Joystick Y ◄────┤ GPIO2(ADC)  GPIO12(SCLK)   │──► SPI SCLK
    Light Sensor◄───┤ GPIO3(ADC)  GPIO13(MISO)   │──► SPI MISO
                    │                              │
    Wink Left ◄─────┤ GPIO14      GPIO10(CS1)    │──► Display 1 CS
    Wink Right◄─────┤ GPIO15      GPIO9(CS2)     │──► Display 2 CS
                    │                              │
    Blink Button◄───┤ GPIO0       GPIO8(DC)      │──► Display DC
                    │                              │
    RST Eye 1 ◄─────┤ GPIO6       GPIO7(RST2)    │──► RST Eye 2
                    │                              │
    BL Eye 1 ◄──────┤ GPIO45      GPIO46(BL2)    │──► BL Eye 2
                    │                              │
       GND (-)◄─────┤ GND         GND             │──► GND (-)
                    │                              │
                    │   3V3 (VCC) VCC             │
                    └──────────────────────────────┘

SPI Compartido (MOSI GPIO11, SCLK GPIO12)
PSRAM: 8MB para buffering de gráficos
```

### Diagrama Físico de Conexión

```
                    ┌──────────────────┐
                    │   GC9D01 Eye 1   │
                    │  (240x240 Round)  │
                    │                  │
                    │ GND    VCC(3.3V) │
                    │ CS  GPIO10       │
                    │ DC  GPIO8        │
                    │ SDA GPIO11(MOSI) │
                    │ SCL GPIO12(SCLK) │
                    │ RST GPIO6        │
                    │ BL  GPIO45       │
                    └──────────────────┘
                            ▲
                            │ (SPI Bus)
                            │
                    ┌───────┴────────┐
                    │                │
              ESP32-S3 Mini        GC9D01 Eye 2
           (USB Tipo-C)            (240x240 Round)
                    │                │
                    │                │
                 (SPI)             (SPI)
                    │                │
                    │ Shared MOSI    │
                    │ Shared SCLK    │
                    │ GPIO9(CS2)     │
                    │ GPIO7(RST2)    │
                    │ GPIO46(BL2)    │
                    └────────────────┘

VENTAJAS SOBRE C3:
✓ 50% más rápido (240 MHz vs 160 MHz)
✓ 2 núcleos (mejor multitarea)
✓ Más GPIO disponibles (45 vs 22)
✓ PSRAM integrado (mejor gráficos)
✓ Mejor SPI (hasta 80 MHz)

PINES UTILIZADOS EN ESP32-S3:
├─ SPI (Shared)
│  ├─ GPIO11 : MOSI (Master Out, Slave In)
│  ├─ GPIO12 : SCLK (Serial Clock)
│  └─ GPIO13 : MISO (Master In, Slave Out) - Opcional
│
├─ Display 1
│  ├─ GPIO10 : CS (Chip Select)
│  ├─ GPIO6  : RST (Reset)
│  ├─ GPIO45 : BL (Backlight)
│
├─ Display 2
│  ├─ GPIO9  : CS (Chip Select)
│  ├─ GPIO7  : RST (Reset)
│  ├─ GPIO46 : BL (Backlight)
│
├─ DC (Ambos displays)
│  └─ GPIO8  : DC (Data/Command)
│
├─ Periféricos Adicionales (más opciones)
│  ├─ GPIO0  : Botón Blink
│  ├─ GPIO1  : Joystick X (ADC)
│  ├─ GPIO2  : Joystick Y (ADC)
│  ├─ GPIO3  : Light Sensor (ADC)
│  ├─ GPIO14 : Wink Left Button
│  └─ GPIO15 : Wink Right Button
│
└─ Alimentación
   ├─ 3.3V   : VCC (Displays y sensores)
   └─ GND    : Ground común
```

---

## 3. Tabla Comparativa de Conexiones

| Función | ESP32-C3 Zero | ESP32-S3 Mini | Velocidad |
|---------|---------------|---------------|-----------|
| **MOSI (SPI)** | GPIO 7 | GPIO 11 | Datos |
| **SCLK (SPI)** | GPIO 6 | GPIO 12 | Clock |
| **MISO (SPI)** | GPIO 13 | GPIO 13 | ← (opcional) |
| **CS Eye 1** | GPIO 5 | GPIO 10 | Low activo |
| **CS Eye 2** | GPIO 4 | GPIO 9 | Low activo |
| **DC** | GPIO 8 | GPIO 8 | 0=Cmd, 1=Data |
| **RST Eye 1** | GPIO 3 | GPIO 6 | Low = Reset |
| **RST Eye 2** | GPIO 1 | GPIO 7 | Low = Reset |
| **BL Eye 1** | GPIO 10 | GPIO 45 | PWM/ON |
| **BL Eye 2** | GPIO 9 | GPIO 46 | PWM/ON |

---

## 4. Circuito Simplificado (Single Display)

Para probar con UN SOLO display:

```
GC9D01 Circular Display
(240x240 pixels, 1.28")

        ┌──────────────────┐
        │  VCC (+3.3V)     │◄─────────────────┐
        │  GND             │◄─────────────────┤
        │                  │                  │
        │  CS   ◄──────────┼──── GPIO CS      │
        │  DC   ◄──────────┼──── GPIO DC      │
        │  SDA  ◄──────────┼──── GPIO MOSI    │ ESP32
        │  SCL  ◄──────────┼──── GPIO SCLK    │
        │  RST  ◄──────────┼──── GPIO RST     │
        │  BL   ◄──────────┼──── GPIO BL      │
        │                  │                  │
        └──────────────────┘                  │
                                          (USB)
                                       (Power)
                                            │
                                            └─── PC/Charger
```

---

## 5. Pinout Detallado - ESP32-C3 Zero

```
                        USB PORT
                        ┌───────────────────┐
                        │ USB D+ D- 5V GND  │
                        │ 3V3       RST     │
                        └───────────────────┘
                                 │
         ┌────────────────────────┼────────────────────────┐
         │                        │                        │
    LEFT │  GPIO21               GPIO3  RST Eye 2          │ RIGHT
    SIDE │  GPIO20               GPIO1  BL Eye 2           │ SIDE
         │  GND                  GPIO5  CS Eye 1           │
         │  3V3                  GPIO6  SCLK (SPI)         │
         │  GPIO0                GPIO7  MOSI (SPI)         │
         │  GPIO1  Light Sensor  GPIO8  DC                 │
         │  GPIO2  Joystick Y    GPIO9  BL Eye 1           │
         │  GPIO3  Wink Left     GPIO10 BL Eye 1           │
         │  GPIO4  CS Eye 2      GPIO13 (MISO)             │
         │                                                 │
         │  GND                  GND                       │
         │  5V                   3V3                       │
         └────────────────────────┬────────────────────────┘
                                  │
                        ┌─────────┴─────────┐
                        │   ESP32-C3 CORE   │
                        │   160 MHz, 1 Core │
                        │   400 KB RAM      │
                        └───────────────────┘
```

---

## 6. Pinout Detallado - ESP32-S3 Mini

```
                      USB-C PORT
                      ┌──────────────┐
                      │ USB D+ D- GND│
                      │ 5V           │
                      └──────────────┘
                              │
      ┌──────────────────────┬┴┬──────────────────────┐
      │                      │ │                      │
 LEFT │  GPIO1              │ │  GPIO46  BL Eye 2     │ RIGHT
 SIDE │  GPIO2              │ │  GPIO45  BL Eye 1     │ SIDE
      │  GPIO3              │ │  GPIO44  (disponible) │
      │  GPIO8  DC          │ │  GPIO43  (disponible) │
      │  GPIO9  CS Eye 2    │ │  GPIO42  (disponible) │
      │  GPIO10 CS Eye 1    │ │  GPIO41  (disponible) │
      │  GPIO11 MOSI (SPI)  │ │  GPIO40  (disponible) │
      │  GPIO12 SCLK (SPI)  │ │  GPIO39  (disponible) │
      │  GPIO13 MISO        │ │  GPIO38  (disponible) │
      │  GPIO6  RST Eye 1   │ │  GPIO37  (disponible) │
      │  GPIO7  RST Eye 2   │ │  GPIO36  (disponible) │
      │  GPIO14 Wink Left   │ │  GPIO35  (disponible) │
      │  GPIO15 Wink Right  │ │  GPIO34  (disponible) │
      │  GPIO0  Blink Btn   │ │  GND                  │
      │  GND                │ │  3V3                  │
      │  5V                 │ │  VBUS (USB Power)     │
      └─────────────────────┴─┴──────────────────────┘
                        │
              ┌─────────┴──────────┐
              │   ESP32-S3 DUAL    │
              │   240 MHz, 2 Cores │
              │   512 KB RAM       │
              │   8 MB PSRAM       │
              └────────────────────┘
```

---

## 7. Notas Importantes

### Voltaje
- **VCC del Display**: 3.3V SOLAMENTE (NO 5V)
- **ESP32**: 3.3V lógico en GPIO
- **USB**: 5V pero con regulador interno

### Tierra (GND)
- **Conectar GND del ESP32 con GND del Display** (CRÍTICO)
- **Usar un GND común** si hay fuentes de alimentación separadas

### SPI
- **MOSI**: Master Out Slave In (Datos ESP32 → Display)
- **SCLK**: Serial Clock (Sincronización)
- **MISO**: Master In Slave Out (Datos Display → ESP32) - Opcional

### CS (Chip Select)
- Debe ser **LOW** cuando se comunica con ese display
- **Cada display necesita su propio pin CS**

### RST (Reset)
- **LOW** = Reset activo
- Normalmente **HIGH** después de inicialización

### BL (Backlight)
- Puede ser PWM para control de brillo
- Conectado a GPIO con salida digital

---

## Verificación de Conexión

Después de conectar todo, verifica:

1. ✅ **Voltaje**: Mide 3.3V entre VCC y GND
2. ✅ **No cortocircuitos**: Verifica que no haya cables sueltos tocando pines
3. ✅ **Tierra común**: GND del ESP32 conectado a GND del display
4. ✅ **SPI correcta**: MOSI, SCLK y CS en los pines correctos
5. ✅ **Poder**: ESP32 tiene alimentación USB/5V

Si todo está bien, carga el firmware y los displays deberían mostrar los ojos animados.

---

**Última actualización:** 2026-06-10
