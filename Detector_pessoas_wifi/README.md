# WiFi Motion Detector - ESP32-S3 CSI

Detector de movimento baseado em **WiFi CSI** (Channel State Information) usando uma placa **ESP32-S3 N16R8** e um roteador Wi-Fi comum. Sem PIR, sem câmeras — apenas sinais Wi-Fi.

## Estrutura

```
Detector_pessoas_wifi/
├── main/                 # Firmware (ESP-IDF, C17, FreeRTOS)
├── python/               # Logger, plot, dataset, live monitor
├── docs/                  # Documentacao adicional
├── datasets/              # CSVs gerados
├── images/                # Figuras para docs
├── sdkconfig.defaults     # Config. ESP32-S3
├── AGENTS.md              # Especificacao do projeto
└── CMakeLists.txt
```

## Firmware

### Compilar / gravar

```bash
idf.py set-target esp32s3
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor
```

### Configuracao

Edite `main/config.h` para configurar SSID/senha, thresold de movimento e tamanhos das tasks/prioridades.

### Protocolo serial

Linha de dados no formato:

```
timestamp,rssi,energy,energy_mean,motion
```

Exemplo:

```
12555,-46,12.45,11.20,0
12575,-48,61.30,15.40,1
```

## Python

### Requisitos

```bash
cd python
pip install -r requirements.txt
```

### Logger (CSV em tempo real)

```bash
python python/logger.py --port /dev/ttyUSB0
```

### Plot ao vivo

```bash
python python/plot.py --port /dev/ttyUSB0
```

### Live Monitor (dashboard)

```bash
python python/live_monitor.py --port /dev/ttyUSB0
```

### Gerar dataset para IA

```bash
python python/dataset.py --input datasets/ --out datasets/dataset.npz --window 16 --stride 8
```

## Arquitetura

```
WiFi -> CSI Callback -> Queue -> Processing Task -> Filters -> Energy -> Motion Detection -> Serial
```

## Roadmap

- [x] Fase 1 - WiFi + captura CSI
- [x] Fase 2 - Energia + deteccao de movimento
- [x] Fase 3 - Visualizacao em Python
- [x] Fase 4 - Salvamento de datasets
- [ ] Fase 5 - Treino de IA
- [ ] Fase 6 - TinyML (TFLite Micro no ESP32-S3)

Veja `AGENTS.md` para a especificacao completa.
