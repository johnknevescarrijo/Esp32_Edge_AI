#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>

#define WIFI_SSID           "Irany"
#define WIFI_PASSWORD       "jhullyejohn"

#define WIFI_MAX_RETRY      5
#define WIFI_RETRY_DELAY_MS 1000
#define CSI_PING_INTERVAL_MS 25

#define CSI_QUEUE_LEN       64
#define CSI_QUEUE_TIMEOUT_MS 100

#define CSI_BUFFER_SIZE     256
#define CSI_SUBCARRIER_MAX  CSI_BUFFER_SIZE

#define MOTION_WINDOW       16
#define MOTION_THRESHOLD    30.0f
#define MOTION_MIN_EVENTS   3

#define SERIAL_TASK_STACK   4096
#define CSI_TASK_STACK      8192
#define MOTION_TASK_STACK   4096
#define WIFI_TASK_STACK     4096

#define SERIAL_TASK_PRIO    2
#define CSI_TASK_PRIO       5
#define MOTION_TASK_PRIO    4
#define WIFI_TASK_PRIO      3

#define SERIAL_BAUD         115200

#define ENABLE_CSI_DEBUG_LOG 0

#endif
