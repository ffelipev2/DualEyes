# 📑 Índice de Documentación - DualEyes Project

Bienvenido al proyecto **DualEyes**. Aquí encontrarás una guía completa de documentación para entender, configurar y ejecutar el proyecto con ESP32-C3 Zero o ESP32-S3 Mini.

## 📚 Documentación Disponible

### 1. **README.md** - COMIENZA AQUÍ 📖
**Archivo:** `README.md`
- ¿Qué es DualEyes?
- Descripción del proyecto
- Características principales
- Cambios y mejoras realizadas
- Pines utilizados en ESP32-C3 Zero
- Configuración para ESP32-S3 Mini
- Instalación paso a paso
- Estructura del proyecto
- Estilos de ojos disponibles
- Solución de problemas básica

👉 **Ideal para:** Entender el proyecto desde cero

---

### 2. **MIGRATION_ESP32S3_GUIDE.md** - Guía de Migración 🔄
**Archivo:** `MIGRATION_ESP32S3_GUIDE.md`
- Comparación de características (ESP32-C3 vs ESP32-S3)
- Paso a paso para migrar de C3 a S3
- Modificaciones necesarias en código
- Configuración de Arduino IDE
- Posibles problemas y soluciones
- Validación post-migración
- Beneficios de migrar

👉 **Ideal para:** Cambiar de ESP32-C3 Zero a ESP32-S3 Mini

---

### 3. **PINOUT_AND_CONNECTIONS.md** - Diagramas de Conexión 🔌
**Archivo:** `PINOUT_AND_CONNECTIONS.md`
- Diagramas ASCII de pines
- Esquemas de conexión física
- Vista detallada de GPIO
- Tabla comparativa de pines
- Circuito simplificado
- Verificación de conexión
- Notas de voltaje y tierra

👉 **Ideal para:** Conectar displays al ESP32 correctamente

---

### 4. **QUICK_REFERENCE.md** - Referencia Rápida ⚡
**Archivo:** `QUICK_REFERENCE.md`
- Configuración rápida de Arduino IDE
- Checklist de configuración
- Troubleshooting rápido (los problemas más comunes)
- Verificación de voltajes
- Archivos clave a editar
- Comandos útiles
- Tips y trucos
- Optimizaciones comunes
- SOS: "Si nada funciona..."

👉 **Ideal para:** Solucionar problemas rápidamente

---

### 5. **CONFIG_ESP32S3MINI_TEMPLATE.h** - Template de Configuración 📋
**Archivo:** `examples/CONFIG_ESP32S3MINI_TEMPLATE.h`
- Configuración de pines para ESP32-S3 Mini
- Instrucciones de uso
- Notas sobre ventajas del S3
- Comentarios detallados

👉 **Ideal para:** Copiar y adaptar a tus proyectos

---

## 🚀 Guía de Inicio Rápido

### Si NUNCA has usado este proyecto:

1. Lee [README.md](#1-readmemd---comienza-aquí-)
2. Luego sigue [PINOUT_AND_CONNECTIONS.md](#3-pinout_and_connectionsmd---diagramas-de-conexión-)
3. Conecta tu hardware
4. Regresa a [README.md](#1-readmemd---comienza-aquí-) para instalación

### Si tienes PROBLEMAS:

1. Ve a [QUICK_REFERENCE.md](#4-quick_referencemd---referencia-rápida-)
2. Busca tu problema en la sección "Troubleshooting Rápido"
3. Si está en ESP32-C3, también consulta [README.md](#1-readmemd---comienza-aquí-)

### Si quieres MIGRAR de C3 a S3:

1. Lee [MIGRATION_ESP32S3_GUIDE.md](#2-migration_esp32s3_guidemd---guía-de-migración-)
2. Sigue los pasos paso a paso
3. Usa [CONFIG_ESP32S3MINI_TEMPLATE.h](#5-config_esp32s3mini_templateh---template-de-configuración-)
4. Consulta [QUICK_REFERENCE.md](#4-quick_referencemd---referencia-rápida-) si algo falla

---

## 📍 Mapa de Contenidos

```
DualEyes/
├── README.md                              [¿QUÉ ES? + INSTALACIÓN]
├── MIGRATION_ESP32S3_GUIDE.md             [MIGRAR C3 → S3]
├── PINOUT_AND_CONNECTIONS.md              [DIAGRAMAS + CONEXIONES]
├── QUICK_REFERENCE.md                     [TROUBLESHOOTING RÁPIDO]
│
├── examples/
│   ├── CONFIG_ESP32S3MINI_TEMPLATE.h      [PLANTILLA S3]
│   ├── 03_Animated_Eye1/
│   │   ├── 03_Animated_Eye1.ino            [CÓDIGO PRINCIPAL]
│   │   ├── config.h                       [PINES C3 ZERO]
│   │   └── eye_functions.ino              [FUNCIONES DEL OJO]
│   │
│   └── 04_Animated_Eye2/                  [VERSIÓN MEJORADA]
│       ├── 04_Animated_Eye2.ino
│       ├── config.h
│       └── ...
│
└── libraries/
    ├── TFT_eSPI/                          [DRIVER DISPLAY]
    │   └── User_Setup.h                   [CONFIGURACIÓN SPI]
    └── Lvgl/                              [INTERFACE GRÁFICA]
```

---

## 🎯 Flujo de Trabajo Típico

### Para Principiante:
```
README.md
    ↓
PINOUT_AND_CONNECTIONS.md
    ↓
Conectar hardware
    ↓
README.md (sección Instalación)
    ↓
Cargar firmware
    ↓
QUICK_REFERENCE.md (si hay problemas)
```

### Para Avanzado/Migración:
```
MIGRATION_ESP32S3_GUIDE.md
    ↓
CONFIG_ESP32S3MINI_TEMPLATE.h
    ↓
Editar config
    ↓
Compilar
    ↓
QUICK_REFERENCE.md (si hay errores)
```

---

## 🔍 Búsqueda Rápida de Temas

| Tema | Archivo |
|------|---------|
| "¿Qué es DualEyes?" | README.md |
| Pines en ESP32-C3 | README.md o PINOUT_AND_CONNECTIONS.md |
| Pines en ESP32-S3 | MIGRATION_ESP32S3_GUIDE.md o PINOUT_AND_CONNECTIONS.md |
| Cambiar de C3 a S3 | MIGRATION_ESP32S3_GUIDE.md |
| Diagrama de conexión | PINOUT_AND_CONNECTIONS.md |
| El display no funciona | QUICK_REFERENCE.md (Troubleshooting) |
| Animación lenta | QUICK_REFERENCE.md (Tips) |
| SPI_FREQUENCY | QUICK_REFERENCE.md (Optimizaciones) |
| Comparar boards | MIGRATION_ESP32S3_GUIDE.md (Tabla 1) |
| Ventajas S3 | MIGRATION_ESP32S3_GUIDE.md (Tabla de beneficios) |
| Instalación rápida | README.md (Sección 🚀) |

---

## 📞 Preguntas Frecuentes Rápidas

**P: ¿Por dónde comienzo?**
R: Lee [README.md](#1-readmemd---comienza-aquí-) primero

**P: ¿Cuál es la diferencia entre C3 y S3?**
R: Busca en [MIGRATION_ESP32S3_GUIDE.md](#2-migration_esp32s3_guidemd---guía-de-migración-) - Tabla 1

**P: ¿Cómo conecto los displays?**
R: Ver [PINOUT_AND_CONNECTIONS.md](#3-pinout_and_connectionsmd---diagramas-de-conexión-)

**P: Mi display está negro, ¿qué hago?**
R: [QUICK_REFERENCE.md](#4-quick_referencemd---referencia-rápida-) - Sección "Display Negro"

**P: ¿Debería cambiar a S3?**
R: Lee "Beneficios" en [MIGRATION_ESP32S3_GUIDE.md](#2-migration_esp32s3_guidemd---guía-de-migración-)

---

## 📋 Cambios Realizados en Esta Versión

**Nueva Documentación Agregada:**
✅ README.md - Documentación completa del proyecto
✅ MIGRATION_ESP32S3_GUIDE.md - Guía de migración C3 → S3
✅ PINOUT_AND_CONNECTIONS.md - Diagramas de conexión detallados
✅ QUICK_REFERENCE.md - Referencia rápida y troubleshooting
✅ CONFIG_ESP32S3MINI_TEMPLATE.h - Template de configuración para S3
✅ Este archivo (INDEX.md)

**Características Documentadas:**
✅ Configuración completa para ESP32-C3 Zero (pines específicos)
✅ Configuración completa para ESP32-S3 Mini (nueva opción)
✅ Instrucciones paso a paso para ambas placas
✅ Diagramas de conexión en ASCII
✅ Troubleshooting común
✅ Tips de optimización

---

## 🔗 Enlaces Rápidos a Secciones

### README.md
- [Descripción del Proyecto](README.md#-descripción-del-proyecto)
- [Pines ESP32-C3 Zero](README.md#-configuración-de-pines---esp32-c3-zero)
- [Pines ESP32-S3 Mini](README.md#-configuración-para-esp32-s3-mini)
- [Instalación](README.md#-instalación-y-uso)
- [Solución de Problemas](README.md#-solución-de-problemas)

### MIGRATION_ESP32S3_GUIDE.md
- [Comparación de Características](MIGRATION_ESP32S3_GUIDE.md#comparación-de-características)
- [Paso a Paso](MIGRATION_ESP32S3_GUIDE.md#paso-a-paso-migración)
- [Problemas y Soluciones](MIGRATION_ESP32S3_GUIDE.md#posibles-problemas-y-soluciones)

### PINOUT_AND_CONNECTIONS.md
- [ESP32-C3 Diagram](PINOUT_AND_CONNECTIONS.md#1-esp32-c3-zero-con-dos-displays-gc9d01)
- [ESP32-S3 Diagram](PINOUT_AND_CONNECTIONS.md#2-esp32-s3-mini-con-dos-displays-gc9d01)
- [Tabla Comparativa](PINOUT_AND_CONNECTIONS.md#3-tabla-comparativa-de-conexiones)

### QUICK_REFERENCE.md
- [Settings Arduino IDE](QUICK_REFERENCE.md#-selección-rápida-de-placa)
- [Troubleshooting](QUICK_REFERENCE.md#-troubleshooting-rápido)
- [Verificación de Voltajes](QUICK_REFERENCE.md#-verificación-de-voltajes)

---

## 🎓 Nivel de Dificultad

| Documento | Nivel | Tiempo |
|-----------|-------|--------|
| README.md | Principiante | 15-20 min |
| PINOUT_AND_CONNECTIONS.md | Principiante | 10-15 min |
| QUICK_REFERENCE.md | Intermedio | 5 min (búsqueda) |
| MIGRATION_ESP32S3_GUIDE.md | Intermedio-Avanzado | 30-45 min |
| CONFIG_ESP32S3MINI_TEMPLATE.h | Avanzado | Referencia |

---

## ✨ Tips Finales

1. **Guarda estos documentos** en favoritos o imprímelos
2. **Empieza por README.md** si es tu primera vez
3. **PINOUT_AND_CONNECTIONS.md** es tu mejor amigo para conectar
4. **QUICK_REFERENCE.md** para solucionar problemas rápido
5. **MIGRATION_ESP32S3_GUIDE.md** si quieres el upgrade a S3

---

## 📝 Información del Proyecto

- **Nombre:** DualEyes - Animated Eye Display
- **Descripción:** Ojos animados en displays circulares GC9D01
- **Placas soportadas:** ESP32-C3 Zero, ESP32-S3 Mini
- **Última actualización:** 2026-06-10
- **Documentación versión:** 1.0

---

## 🙏 ¿Preguntas?

Si después de leer toda esta documentación aún tienes preguntas:

1. Revisa que todos los pines sean exactamente correctos
2. Verifica el voltaje con multímetro
3. Busca tu problema específico en QUICK_REFERENCE.md
4. Prueba el ejemplo más simple: `00_DualEye_Pin_Test`

---

**¡Espero que disfrutes del proyecto DualEyes! 👀**

Última revisión: 2026-06-10
