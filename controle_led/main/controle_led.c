#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "esp_log.h"

#define LED_GPIO            GPIO_NUM_41
#define LEDC_MODE           LEDC_LOW_SPEED_MODE
#define LEDC_TIMER          LEDC_TIMER_0
#define LEDC_CHANNEL        LEDC_CHANNEL_0
#define LEDC_DUTY_RES       LEDC_TIMER_10_BIT   // 0..1023
#define LEDC_MAX_DUTY       ((1 << LEDC_DUTY_RES) - 1)
#define LEDC_FREQUENCY_HZ   5000                // 5 kHz (sem flicker visível)

static const char *TAG = "controle_led";

// Modo automático (fade) ou manual (0..100%)
static volatile bool auto_fade = true;
static volatile int target_percent = 0;

static uint32_t set_led_brightness(int percent)
{
    if (percent < 0) percent = 0;
    if (percent > 100) percent = 100;

    // Correção simples (gama ~2.0) para que a intensidade do LED azul pareça linear ao olho
    uint32_t duty = (percent == 100)
                        ? (1U << LEDC_DUTY_RES)
                        : (uint32_t)((percent * percent * LEDC_MAX_DUTY) / 10000);
    ESP_ERROR_CHECK(ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, duty));
    ESP_ERROR_CHECK(ledc_update_duty(LEDC_MODE, LEDC_CHANNEL));
    return duty;
}

static void serial_control_task(void *arg)
{
    setvbuf(stdin, NULL, _IONBF, 0);
    setvbuf(stdout, NULL, _IONBF, 0);

    char buf[32];
    int idx = 0;

    printf("> ");
    fflush(stdout);

    while (1) {
        int c = fgetc(stdin);
        if (c == EOF) {
            vTaskDelay(pdMS_TO_TICKS(30));
            continue;
        }

        if (c == '\b' || c == 0x7f) {
            if (idx > 0) {
                idx--;
                printf("\b \b");
                fflush(stdout);
            }
            continue;
        }

        if (c == '\n' || c == '\r') {
            printf("\r\n");
            fflush(stdout);
            if (idx == 0) {
                printf("> ");
                fflush(stdout);
                continue;
            }
            buf[idx] = '\0';
            idx = 0;

            if (strcasecmp(buf, "auto") == 0 || strcasecmp(buf, "fade") == 0) {
                auto_fade = true;
                ESP_LOGI(TAG, "Modo AUTO (fade) ativado");
            } else {
                char *end = NULL;
                long val = strtol(buf, &end, 10);
                if (end != buf && *end == '\0' && val >= 0 && val <= 100) {
                    auto_fade = false;
                    target_percent = (int)val;
                    uint32_t duty = set_led_brightness(target_percent);
                    ESP_LOGI(TAG, "Brilho manual: %d%% (duty %lu/%u)", target_percent,
                             (unsigned long)duty, (1U << LEDC_DUTY_RES));
                } else {
                    ESP_LOGW(TAG, "Comando inválido '%s'. Digite 0-100 ou 'auto'.", buf);
                }
            }
            printf("> ");
            fflush(stdout);
        } else if (idx < (int)sizeof(buf) - 1 && c >= 32 && c <= 126) {
            buf[idx++] = (char)c;
            putchar(c);
            fflush(stdout);
        }
    }
}

void app_main(void)
{
    // Garante que a GPIO 41 (MTDI/JTAG) esteja liberada como GPIO comum
    gpio_reset_pin(LED_GPIO);

    ledc_timer_config_t ledc_timer = {
        .speed_mode       = LEDC_MODE,
        .duty_resolution  = LEDC_DUTY_RES,
        .timer_num        = LEDC_TIMER,
        .freq_hz          = LEDC_FREQUENCY_HZ,
        .clk_cfg          = LEDC_AUTO_CLK,
    };
    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

    ledc_channel_config_t ledc_channel = {
        .speed_mode     = LEDC_MODE,
        .channel        = LEDC_CHANNEL,
        .timer_sel      = LEDC_TIMER,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = LED_GPIO,
        .duty           = 0,
        .hpoint         = 0,
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel));

    ESP_LOGI(TAG, "Controle PWM do LED azul na GPIO %d iniciado!", LED_GPIO);
    ESP_LOGI(TAG, "Digite 0 a 100 no monitor serial para ajustar o brilho, ou 'auto' para fade.");

    xTaskCreate(serial_control_task, "serial_ctrl", 3072, NULL, 5, NULL);

    int percent = 0;
    int step = 2;

    while (1) {
        if (auto_fade) {
            set_led_brightness(percent);
            percent += step;
            if (percent >= 100) {
                percent = 100;
                step = -2;
            } else if (percent <= 0) {
                percent = 0;
                step = 2;
            }
            vTaskDelay(pdMS_TO_TICKS(25));
        } else {
            vTaskDelay(pdMS_TO_TICKS(100));
        }
    }
}
