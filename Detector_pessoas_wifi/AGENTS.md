# AGENTS.md

# WiFi Motion Detector - ESP32-S3 CSI

## Objetivo

Este projeto implementa um detector de movimento utilizando apenas sinais Wi-Fi (CSI - Channel State Information) em uma ESP32-S3.

O sistema deve ser modular, escalável e servir como base para futuras pesquisas em:

- WiFi Sensing
- Device-Free Localization
- Human Activity Recognition (HAR)
- Edge AI
- TinyML
- Indoor Positioning

---

# Hardware

## Microcontrolador

ESP32-S3 N16R8

- 16 MB Flash
- 8 MB PSRAM

## Infraestrutura

- Roteador Wi-Fi existente
- Apenas uma ESP32-S3
- Comunicação Serial USB

Não utilizar sensores PIR.

Não utilizar câmera.

Toda detecção deve ocorrer apenas através do CSI do Wi-Fi.

---

# Stack

Firmware:

- ESP-IDF
- C17
- FreeRTOS
- ESP WiFi Driver

PC

- Python 3.12+
- matplotlib
- numpy
- pandas
- pyserial

---

# Estrutura do Projeto

```
wifi-motion-detector/

├── main/
│   ├── main.c
│   ├── wifi_manager.c
│   ├── wifi_manager.h
│   ├── csi_receiver.c
│   ├── csi_receiver.h
│   ├── motion_detector.c
│   ├── motion_detector.h
│   ├── filters.c
│   ├── filters.h
│   ├── serial_protocol.c
│   ├── serial_protocol.h
│   ├── config.h
│   └── CMakeLists.txt
│
├── python/
│   ├── plot.py
│   ├── logger.py
│   ├── dataset.py
│   ├── live_monitor.py
│   └── requirements.txt
│
├── docs/
│
├── datasets/
│
├── images/
│
├── sdkconfig.defaults
├── README.md
├── AGENTS.md
└── CMakeLists.txt
```

---

# Arquitetura

```
                WiFi Router
                     │
                     │
          Pacotes IEEE 802.11
                     │
                     ▼
             ESP32 WiFi Driver
                     │
                     ▼
             CSI RX Callback
                     │
                     ▼
              FreeRTOS Queue
                     │
                     ▼
             CSI Processing Task
                     │
      ┌──────────────┼──────────────┐
      │              │              │
      ▼              ▼              ▼
   Filtering      Statistics     Logging
      │              │              │
      └──────────────┼──────────────┘
                     ▼
             Motion Detector
                     │
          ┌──────────┴──────────┐
          ▼                     ▼
      Serial Output         Future MQTT
```

---

# Responsabilidades

## main.c

Responsável apenas pela inicialização.

Nunca implementar lógica de processamento aqui.

---

## wifi_manager

Responsável por:

- iniciar Wi-Fi
- conectar no AP
- reconectar automaticamente
- eventos do Wi-Fi

Não processar CSI aqui.

---

## csi_receiver

Responsável apenas por:

- configurar CSI
- registrar callback
- copiar dados
- enviar para Queue

A callback deve ser extremamente rápida.

Nunca realizar cálculos pesados dentro da callback.

---

## motion_detector

Responsável por:

- receber pacotes CSI
- calcular energia
- detectar movimento
- gerar eventos

Toda lógica de decisão pertence aqui.

---

## filters

Responsável pelos filtros digitais.

Implementar:

- média móvel
- média exponencial
- passa-baixa
- mediana

Não acessar hardware.

---

## serial_protocol

Responsável apenas pela comunicação Serial.

Formato padrão:

```
timestamp,rssi,energy,motion
```

Exemplo

```
12555,-46,12,0
12565,-47,15,0
12575,-48,61,1
12585,-49,70,1
```

---

# Fluxo

```
WiFi

↓

CSI Callback

↓

Queue

↓

Processing Task

↓

Filters

↓

Energy

↓

Motion Detection

↓

Serial
```

---

# Pipeline de Processamento

Para cada pacote recebido:

1. Receber CSI
2. Copiar buffer
3. Aplicar filtro
4. Calcular energia
5. Atualizar média móvel
6. Comparar com limiar
7. Detectar movimento
8. Enviar resultado

---

# Algoritmo Inicial

Energia:

```
Energy = Σ |CSI(i) - CSI_anterior(i)|
```

Depois:

```
MovingAverage(energy)
```

Se:

```
Energy > Threshold
```

então:

```
Motion = TRUE
```

---

# Roadmap

## Fase 1

- Conectar Wi-Fi
- Capturar CSI
- Mostrar RSSI

---

## Fase 2

- Calcular energia
- Detectar movimento
- Enviar Serial

---

## Fase 3

- Visualização em Python
- Plot em tempo real

---

## Fase 4

- Salvar datasets

CSV

```
timestamp
RSSI
CSI
Energy
Motion
```

---

## Fase 5

Treinar IA

Possíveis modelos

- Random Forest
- SVM
- MLP
- CNN 1D

---

## Fase 6

TinyML

Converter modelo

```
TensorFlow

↓

TFLite

↓

ESP32-S3
```

---

# Regras de Código

## Geral

Sempre usar:

- funções pequenas
- nomes descritivos
- comentários apenas quando necessário

Evitar funções maiores que 100 linhas.

---

## Memória

Nunca alocar memória dentro da callback CSI.

Preferir:

- buffers estáticos
- filas FreeRTOS
- PSRAM quando necessário

---

## FreeRTOS

Separar em Tasks:

- WiFi Task
- CSI Task
- Motion Task
- Serial Task

Nunca bloquear uma task com processamento pesado.

---

## Logging

Usar

```
ESP_LOGI
ESP_LOGW
ESP_LOGE
```

Nunca usar printf diretamente.

---

# Python

Ferramentas

## logger.py

Salvar CSV.

## plot.py

Mostrar gráfico ao vivo.

## dataset.py

Criar datasets para IA.

## live_monitor.py

Dashboard em tempo real.

---

# Futuras Melhorias

- MQTT
- Home Assistant
- ESP-NOW
- BLE
- OTA
- Dashboard Web
- TensorFlow Lite Micro
- ESP-DL
- Respiração
- Reconhecimento de gestos
- Detecção de quedas
- Classificação de atividades humanas

---

# Objetivo Final

Construir um sistema completo de WiFi Sensing utilizando apenas:

- 1 ESP32-S3
- 1 roteador Wi-Fi

Capaz de detectar movimento e servir como plataforma para pesquisa em Edge AI e CSI.