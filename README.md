# DualEyes - Animated Eye Display Project

## 📖 Descripción del Proyecto

**DualEyes** es un proyecto que controla ojos animados realistas en displays circulares GC9D01 (240x240px). Utiliza placas ESP32 para generar animaciones fluidas de ojos con seguimiento de movimiento, parpadeo automático y múltiples estilos de iris personalizables.

### Características principales:
- 🎨 Múltiples diseños de ojos (humano, dragón, gato, búho, etc.)
- 👀 Seguimiento de movimiento con joystick o movimiento automático
- 👁️ Reacción del iris a luz (sensor de fotocélula opcional)
- 💫 Animaciones de parpadeo automático
- 🖥️ Soporte para 1 o 2 displays simultáneamente
- 🎯 Configuración flexible por pines

## 🔧 Cambios y Mejoras Realizadas

### Optimizaciones Implementadas:
1. **Soporte mejorado para ESP32-C3 Zero** - Configuración de pines optimizada para la placa con recursos limitados
2. **Separación modular del código** - Archivos de configuración (`config.h`) independientes para cada ejemplo
3. **Múltiples ejemplos funcionales**:
   - `03_Animated_Eye1` - Implementación básica con ojos animados
   - `04_Animated_Eye2` - Versión mejorada con frames optimizados
   - `05_Animated_Eye12` - Soporte para dos ojos simultáneamente
   - `06_Image_Display` - Visualización de imágenes en displays
   - `07_Clock` - Aplicación reloj con interfaz LVGL

4. **Librería TFT_eSPI integrada** - Driver optimizado para displays GC9D01
5. **Librería LVGL incluida** - Para interfaces gráficas complejas

## 🔌 Configuración de Pines - ESP32-C3 Zero

### Conexión del Display GC9D01

| Función | Pin ESP32-C3 | Descripción |
|---------|-------------|-------------|
| **MOSI (SPI)** | GPIO 7 | Datos hacia el display |
| **MISO (SPI)** | GPIO 2 | Datos desde el display (no usado típicamente) |
| **SCK (SPI)** | GPIO 6 | Reloj SPI |
| **CS Eye 1** | GPIO 5 | Chip Select - Ojo izquierdo |
| **CS Eye 2** | GPIO 4 | Chip Select - Ojo derecho |
| **DC (Data/Command)** | GPIO 8 | Selector de datos/comando |
| **RST Eye 1** | GPIO 3 | Reset - Ojo izquierdo |
| **RST Eye 2** | GPIO 1 | Reset - Ojo derecho |
| **BL1 (Backlight 1)** | GPIO 10 | Iluminación - Ojo 1 |
| **BL2 (Backlight 2)** | GPIO 9 | Iluminación - Ojo 2 |

### Pines de Control Opcionales

| Función | Pin Recomendado | Descripción |
|---------|---------------|-------------|
| **Blink Button** | GPIO 0 | Botón de parpadeo manual |
| **Joystick X** | GPIO ADC0 (pin 2) | Joystick horizontal (analógico) |
| **Joystick Y** | GPIO ADC1 (pin 3) | Joystick vertical (analógico) |
| **Light Sensor** | GPIO ADC2 | Sensor de luz para iris |
| **Left Wink** | GPIO 11 | Botón de guiño ojo izquierdo |
| **Right Wink** | GPIO 12 | Botón de guiño ojo derecho |

## 🌐 Configuración para ESP32-S3 Mini

### Diferencias principales del ESP32-S3 Mini:

El **ESP32-S3 Mini** tiene ventajas significativas sobre el C3:
- ✅ Más pines GPIO disponibles (45 vs 22)
- ✅ Mayor velocidad de reloj (240 MHz vs 160 MHz)
- ✅ Más memoria (8MB PSRAM típicamente)
- ✅ Mejor para gráficos y animaciones complejas

### Configuración de Pines para ESP32-S3 Mini

| Función | Pin ESP32-S3 Mini | Descripción |
|---------|-------------------|-------------|
| **MOSI (SPI)** | GPIO 11 | Datos hacia el display |
| **MISO (SPI)** | GPIO 13 | Datos desde el display |
| **SCK (SPI)** | GPIO 12 | Reloj SPI |
| **CS Eye 1** | GPIO 10 | Chip Select - Ojo izquierdo |
| **CS Eye 2** | GPIO 9 | Chip Select - Ojo derecho |
| **DC (Data/Command)** | GPIO 8 | Selector de datos/comando |
| **RST Eye 1** | GPIO 6 | Reset - Ojo izquierdo |
| **RST Eye 2** | GPIO 7 | Reset - Ojo derecho |
| **BL1 (Backlight 1)** | GPIO 45 | Iluminación - Ojo 1 |
| **BL2 (Backlight 2)** | GPIO 46 | Iluminación - Ojo 2 |

### Configurar el proyecto para ESP32-S3 Mini

1. **En Arduino IDE:**
   - Selecciona: `Tools > Board > esp32 > ESP32-S3 Mini`
   - Selecciona el puerto COM correcto

2. **Modificar el archivo `config.h`:**
   ```cpp
   // Para ESP32-S3 Mini - Descomenta esta sección
   // #define TFT1_CS  10         // TFT 1 chip select pin
   // #define TFT2_CS  9          // TFT 2 chip select pin
   // #define DISPLAY_BACKLIGHT  45 // Pin para backlight
   ```

3. **Modificar el archivo principal (.ino) - Ajusta SPI:**
   ```cpp
   #define device_A_CS  10
   #define device_B_CS  9
   #define BL1 45
   #define BL2 46
   #define RST1 6
   #define RST2 7
   ```

4. **En `libraries/TFT_eSPI/User_Setup.h`:**
   Asegúrate de que los pines SPI coincidan:
   ```cpp
   #define TFT_MOSI 11
   #define TFT_SCLK 12
   #define TFT_MISO 13
   ```

## 🚀 Instalación y Uso

### Requisitos:
- Arduino IDE 1.8.13 o superior
- Board: ESP32 (v2.0.0 o superior)
- Librerías:
  - TFT_eSPI (incluida en `libraries/`)
  - LVGL (incluida en `libraries/`)

### Pasos de instalación:

1. **Clonar o descargar el proyecto:**
   ```bash
   git clone <URL-del-repositorio>
   cd DualEyes
   ```

2. **Copiar librerías (si es necesario):**
   Las librerías ya están en la carpeta `libraries/`

3. **Abrir el ejemplo:**
   - Abre Arduino IDE
   - Ve a `File > Open` y selecciona uno de los ejemplos:
     - `examples/03_Animated_Eye1/03_Animated_Eye1.ino`
     - `examples/04_Animated_Eye2/04_Animated_Eye2.ino`

4. **Configurar pines:**
   - Edita el archivo `config.h` en el mismo directorio del sketch
   - Ajusta los valores según tus conexiones

5. **Cargar el firmware:**
   - Click en "Upload"
   - Espera a que se complete

## 📁 Estructura del Proyecto

```
DualEyes/
├── README.md                           # Este archivo
├── examples/
│   ├── gc9d01_direct.h                # Driver directo para GC9D01
│   ├── 00_DualEye_Pin_Test/           # Test de pines
│   ├── 01_Text_and_Number_Display/    # Ejemplo básico
│   ├── 03_Animated_Eye1/              # Ojos animados - Versión 1
│   │   ├── config.h                   # Configuración de pines
│   │   ├── eye_functions.ino          # Funciones del ojo
│   │   ├── EYEA.h / EYEB.h            # Datos de iris
│   │   ├── user.cpp                   # Comportamiento personalizado
│   │   └── data/                      # Diseños de ojos
│   ├── 04_Animated_Eye2/              # Ojos animados - Versión 2
│   ├── 05_Animated_Eye12/             # Dos ojos
│   ├── 06_Image_Display/              # Visualización de imágenes
│   └── 07_Clock/                      # Reloj con LVGL
└── libraries/
    ├── TFT_eSPI/                      # Driver para displays SPI
    └── Lvgl/                          # LVGL para interfaces gráficas
```

## 🎨 Diseños de Ojos Disponibles

Modifica la línea en `config.h` para cambiar el estilo:
- `defaultEye.h` - Ojo humano realista (por defecto)
- `dragonEye.h` - Ojo de dragón con pupila en hendidura
- `catEye.h` - Ojo de gato
- `owlEye.h` - Ojo de búho
- `noScleraEye.h` - Solo iris grande
- `goatEye.h` - Ojo de cabra
- `newtEye.h` - Ojo de tritón
- `terminatorEye.h` - Efecto Terminator
- `naugaEye.h` - Ojo googly
- `doeEye.h` - Ojo de cierva

## ⚙️ Configuración Avanzada

### En `config.h`:

- `TFT_COUNT` - Número de displays (1 o 2)
- `NUM_EYES` - Número de ojos a mostrar (1 o 2)
- `TRACKING` - Seguimiento de párpado con movimiento
- `AUTOBLINK` - Parpadeo automático
- `IRIS_MIN/MAX` - Rango de tamaño del iris
- `SYMMETRICAL_EYELID` - Párpado simétrico (para ojo único)

### Control de entrada:
- Descomenta `JOYSTICK_X_PIN` y `JOYSTICK_Y_PIN` para joystick
- Descomenta `LIGHT_PIN` para sensor de luz
- Configura botones de parpadeo en `BLINK_PIN`

## 🐛 Solución de Problemas

### Display no muestra nada:
- Verifica los pines de conexión SPI
- Comprueba que el pin CS sea correcto
- Intenta ajustar la velocidad SPI en `User_Setup.h`

### Memoria insuficiente (ESP32-C3):
- Desactiva `USE_EYE_B_FRAMES` en el .ino
- Reduce `BUFFER_SIZE` en el .ino

### Animación lenta:
- Aumenta `SPI_FREQUENCY` en `User_Setup.h`
- Reduce `frameTime` en el .ino

## 📝 Licencia

Este proyecto utiliza librerías de terceros. Consulta los archivos de licencia en cada carpeta de librerías.

## 🔗 Referencias

- [TFT_eSPI Library](https://github.com/Bodmer/TFT_eSPI)
- [LVGL Graphics Library](https://github.com/lvgl/lvgl)
- [GC9D01 Display Datasheet](https://www.waveshare.com/wiki/1.28inch_Round_LCD)
- [ESP32-C3 Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32c3/)
- [ESP32-S3 Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/)

## 👨‍💻 Autor

Proyecto de ojos animados - DualEyes

**Última actualización:** 2026-06-10
