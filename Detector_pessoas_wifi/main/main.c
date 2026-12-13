#include "config.h"
#include "wifi_manager.h"
#include "csi_receiver.h"
#include "motion_detector.h"
#include "serial_protocol.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"

static const char *TAG = "main";

static QueueHandle_t s_csi_queue = NULL;
static motion_detector_t s_detector;

static void csi_processing_task(void *arg) {
    csi_packet_t packet;
    motion_detector_init(&s_detector, MOTION_WINDOW, MOTION_THRESHOLD, MOTION_MIN_EVENTS);

    while (1) {
        if (xQueueReceive(s_csi_queue, &packet, pdMS_TO_TICKS(CSI_QUEUE_TIMEOUT_MS)) == pdTRUE) {
            motion_detector_set_csi(&s_detector, packet.csi, packet.length, packet.rssi);
            motion_detector_update(&s_detector);
            bool motion = motion_detector_is_motion(&s_detector);
            serial_protocol_send(packet.timestamp_ms, packet.rssi, s_detector.energy, s_detector.energy_mean, motion);
        }
    }
}

static void create_queue(void) {
    s_csi_queue = xQueueCreate(CSI_QUEUE_LEN, sizeof(csi_packet_t));
    if (s_csi_queue == NULL) {
        ESP_LOGE(TAG, "Erro ao criar fila CSI");
        esp_restart();
    }
}

static void create_tasks(void) {
    BaseType_t r = xTaskCreate(csi_processing_task, "csi_task", CSI_TASK_STACK, NULL, CSI_TASK_PRIO, NULL);
    if (r != pdPASS) {
        ESP_LOGE(TAG, "Erro ao criar csi_task");
    }
}

void app_main(void) {
    serial_protocol_init();
    wifi_manager_init();

    create_queue();
    csi_receiver_init(s_csi_queue);

    wifi_manager_start();
    ESP_LOGI(TAG, "WiFi conectado, iniciando captura CSI");

    csi_receiver_start();
    create_tasks();

    ESP_LOGI(TAG, "Sistema iniciado");
}
