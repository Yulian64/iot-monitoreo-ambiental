# 🌡 Sistema IoT de Monitoreo Ambiental

Sistema electrónico diseñado para **medir y registrar en tiempo real variables ambientales**, específicamente **temperatura y humedad**, utilizando sensores dedicados.

El sistema muestra la información en una **pantalla LCD**, registra los datos en una **tarjeta SD** y utiliza un **reloj en tiempo real (RTC)** para almacenar mediciones con fecha y hora exactas.

Además, integra un **sistema de control automático** que activa un ventilador cuando la temperatura supera un umbral definido.

---

## 🚀 Características principales

- Medición de **temperatura y humedad**
- Visualización en **pantalla LCD**
- Registro de datos en **tarjeta SD**
- Registro con **fecha y hora mediante módulo RTC**
- Monitoreo en **tiempo real**
- Activación automática de **ventilación**

---

## 🛠 Tecnologías utilizadas

### Hardware

- Microcontrolador (Arduino / ESP)
- Sensores de temperatura y humedad
- Pantalla LCD
- Módulo RTC (Real Time Clock)
- Módulo lector de tarjeta SD
- Ventilador (actuador)
- Fuente de alimentación

### Software

- Arduino IDE
- Programación en C/C++
- Manejo de sensores
- Registro de datos en SD

---

## ⚙️ Funcionamiento del sistema

1. Los sensores miden **temperatura y humedad del ambiente**.
2. Los datos se muestran en la **pantalla LCD**.
3. El módulo **RTC** proporciona fecha y hora exacta.
4. Cada **10 minutos**, el sistema guarda los datos en una **tarjeta SD**.
5. Si la temperatura supera el valor establecido:
   - se activa automáticamente un **ventilador**.

Esto permite **regular el ambiente de forma autónoma**.

---

## 📂 Estructura del proyecto

```
iot-monitoreo-ambiental
│
├── firmware
│   └── monitoreo_ambiental.ino
│
├── images
│   ├── montaje1.jpg
│   ├── montaje2.jpg
│
│
└── README.md
```

---

## 🎯 Aplicaciones

Este sistema puede utilizarse para:

- Monitoreo ambiental
- Agricultura
- Invernaderos
- Control de temperatura en espacios cerrados
- Experimentos de IoT

---

## 👨‍💻 Autor

**Evis Yulian Tovar Peluffo**

Proyecto desarrollado durante prácticas en **Tecnoparque SENA**.
