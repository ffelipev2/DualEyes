# Quick Reference - Referencia Rápida

## 🔧 Selección Rápida de Placa

### Arduino IDE Settings

**Para ESP32-C3 Zero:**
```
Board: ESP32C3 Dev Module
Upload Speed: 921600
Flash Size: 4MB
Partition Scheme: Default 4MB with spiffs
```

**Para ESP32-S3 Mini:**
```
Board: ESP32-S3 Mini
Upload Speed: 921600
Flash Size: 16MB (o 8MB según el módulo)
Partition Scheme: Huge APP (3MB No OTA)
PSRAM: OPI PSRAM
Core Debug Level: None
```

---

## 📌 Checklist de Configuración

### Antes de Compilar

- [ ] Seleccioné la placa correcta en Arduino IDE
- [ ] El puerto COM es el correcto
- [ ] Tengo el archivo config.h o config_s3mini.h en el directorio del sketch
- [ ] Los pines en el archivo .ino coinciden con mi config.h

### Después de Cargar

- [ ] La placa se reconoce (Arduino IDE muestra "Done uploading")
- [ ] El display se enciende (backlight activado)
- [ ] Los ojos aparecen en los displays
- [ ] Las animaciones son suaves (no pixeladas)

---

## 🐛 Troubleshooting Rápido

### Problema: Display Negro (No encendido)

**Verifica:**
1. ¿Está el backlight conectado? → Mide voltaje en GPIO del BL
2. ¿Los pines SPI están correctos? → Verifica en config.h
3. ¿El CS está en el pin correcto? → Compara con tabla en README
4. ¿Hay cortocircuito? → Revisa visualmente las conexiones

**Soluciona:**
```
1. Prueba ejecutar: examples/00_DualEye_Pin_Test
2. Si sale "OK" para los pines = Hardware está bien
3. Si sale error = Pin incorrecto o falta conexión
```

### Problema: Display Muestra Basura/Ruido Visual

**Verifica:**
1. SPI_FREQUENCY muy alta → Baja a 20 MHz temporalmente
2. Cables SPI sueltos o largos → Hazlos cortos y directos
3. Cable USB interfiriendo → Aleja o usa cable de mejor calidad

**Soluciona:**
En `libraries/TFT_eSPI/User_Setup.h`:
```cpp
#define SPI_FREQUENCY 20000000  // Baja temporalmente
```

### Problema: Animación Muy Lenta

**Para ESP32-C3 Zero:**
```cpp
// En el archivo .ino
int frameTime = 50;  // Baja de 70 a 50
```

**Para ESP32-S3 Mini (debería ser RÁPIDO):**
```cpp
// En User_Setup.h
#define SPI_FREQUENCY 80000000  // Sube a 80 MHz (S3 aguanta)

// En config_s3mini.h
// Asegúrate que PSRAM está activado en IDE
```

### Problema: "Port Not Found" o "Timed Out"

**Windows:**
1. Instala CH340 driver: https://www.wch-ic.com/downloads/CH341SER_ZIP.html
2. Reinicia Arduino IDE
3. Reconecta la placa
4. Intenta diferentes puertos en Tools > Port

**Linux/Mac:**
```bash
# Linux - Agregar permisos:
sudo usermod -a -G dialout $USER
# Luego reinicia

# Mac - Intenta:
ls /dev/tty.* # Ver puertos disponibles
```

### Problema: Compilación Falla - "undefined reference"

**Verifica:**
```cpp
// En el .ino - Una de estas líneas debe estar DESCOMENTADA:
#include "config.h"           // Para ESP32-C3
// #include "config_s3mini.h" // Para ESP32-S3

// NO ambas descomentadas
// NO ninguna descomentada
```

### Problema: ERROR: "Partition scheme 3MB No OTA is not a part of board ESP32C3"

**Soluciona:**
1. Selecciona `Tools > Partition Scheme > Default 4MB with spiffs`
2. ESTE error es normal para C3 (S3 sí acepta particiones grandes)

---

## 🔌 Verificación de Voltajes

Cómo medir con multímetro (modo DC):

```
Medición                ESP32-C3    ESP32-S3    Notas
─────────────────────────────────────────────────────
3V3 → GND              ~3.3V       ~3.3V       Power supply OK?
GPIO → GND (LOW)       ~0V         ~0V         GPIO está LOW
GPIO → GND (HIGH)      ~3.3V       ~3.3V       GPIO está HIGH
VCC Display → GND      ~3.3V       ~3.3V       ⚠️ CRÍTICO
BL pin → GND           ~0-3.3V     ~0-3.3V     Varía con PWM
```

---

## 📚 Archivos Clave

| Archivo | Propósito | Editar si... |
|---------|----------|---------------|
| `config.h` | Pines del display | Cambias placas o conectas diferente |
| `.ino` principal | Framerate y comportamiento | Cambias pines de CS, RST, BL |
| `User_Setup.h` | Configuración TFT_eSPI | Cambias frecuencia SPI o placa |
| `data/*.h` | Diseño de iris | Quieres otro estilo de ojo |
| `user.cpp` | Lógica personalizada | Quieres comportamiento custom |

---

## 🎯 Comandos Útiles en Arduino IDE

```
Ctrl+Shift+M  → Serial Monitor (para ver mensajes)
Ctrl+U        → Upload (cargar código)
Ctrl+Shift+L  → Mostrar línea en editor
F2            → Go to definition
```

---

## 💡 Tips y Trucos

### 1. Debugging con Serial Monitor

Agrega esto al setup():
```cpp
void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("=== Iniciando DualEyes ===");
  Serial.print("Board: ESP32-C3 or ESP32-S3");
  Serial.print("Config: NUM_EYES = ");
  Serial.println(NUM_EYES);
}
```

### 2. Ver Mensajes de Arranque

En Arduino IDE:
- Abre `Tools > Serial Monitor`
- Selecciona velocidad: `115200 baud`
- Presiona Reset en la placa
- Deberías ver mensajes

### 3. Forzar Reset

- Mantén presionado el botón RESET en la placa
- Suelta después de 1 segundo
- Placa se reinicia

### 4. Entrar en Modo DFU (si no se carga)

Para ESP32-C3:
```
1. Presiona y mantén BOOT (GPIO9)
2. Presiona Reset momentáneamente
3. Suelta BOOT
4. Intenta cargar nuevo firmware
```

### 5. Ver Velocidad SPI Actual

En Serial Monitor, el debug muestra:
```
SPI freq: 20MHz o 40MHz o 80MHz
```

---

## 📊 Comparación Rápida

```
                 ESP32-C3 Zero  │  ESP32-S3 Mini
────────────────────────────────┼─────────────────
Precio            $$ barato      │  $$$ más caro
Velocidad         160 MHz        │  240 MHz ⭐
RAM               400 KB         │  512 KB ⭐
PSRAM             No             │  8 MB ⭐
GPIO              22             │  45 ⭐
ADC               8              │  Muchos ⭐
Tamaño            Muy pequeño ⭐ │  Pequeño
Poder GPU         Limitado       │  Mejor ⭐
Mejor para        Proyectos lite │  Proyectos complejos ⭐
```

⭐ = Ventaja

---

## ⚡ Optimizaciones Comunes

### Para mejor rendimiento en ESP32-C3:

```cpp
// En User_Setup.h
#define SPI_FREQUENCY 40000000  // Aumenta a 40 MHz (máximo para C3)

// En el .ino
int frameTime = 50;              // Reduce de 70 a 50ms
#define BUFFER_SIZE 512          // Reduce buffer si faltan recursos
```

### Para mejor rendimiento en ESP32-S3:

```cpp
// En User_Setup.h
#define SPI_FREQUENCY 80000000  // Máximo recomendado para S3

// En Arduino IDE
// PSRAM: OPI PSRAM (activado)

// En el .ino
int frameTime = 30;  // Pueden ser más rápidas
```

---

## 🎨 Cambiar Estilo de Ojo Rápidamente

En `config.h`, comenta/descomenta:

```cpp
// Actual (descomentado)
#include "data/defaultEye.h"

// Quieres cambiar? Descomenta uno de estos:
// #include "data/dragonEye.h"
// #include "data/catEye.h"
// #include "data/owlEye.h"
```

Luego: Compile & Upload

---

## 🔐 Seguridad y Prevención de Daños

⚠️ **NUNCA:**
- Conectes más de 3.3V al GPIO
- Dejes GND desconectado
- Soldes en caliente
- Toques la placa mientras está encendida

✅ **SIEMPRE:**
- Desconecta USB antes de cambiar conexiones
- Usa cables cortos para SPI
- Verifica voltajes antes de encender
- Usa un protector de sobrevoltaje si experimentas

---

## 📞 Si nada funciona...

**Paso 1:** Lee el mensaje de error exacto
**Paso 2:** Busca aquí en este documento
**Paso 3:** Verifica pines en config.h vs conexiones reales
**Paso 4:** Resetea la placa: presiona botón RESET
**Paso 5:** Intenta cargar el ejemplo más simple: `00_DualEye_Pin_Test`

Si aún no funciona:
- Toma fotos de tus conexiones
- Anota exactamente qué pasa
- Consulta los archivos de log de Arduino IDE

---

## 📖 Archivos de Documentación

En el proyecto encontrarás:
- `README.md` - Guía completa
- `MIGRATION_ESP32S3_GUIDE.md` - Cómo migrar de C3 a S3
- `PINOUT_AND_CONNECTIONS.md` - Diagramas de conexión
- `QUICK_REFERENCE.md` - Este archivo

**Última actualización:** 2026-06-10
