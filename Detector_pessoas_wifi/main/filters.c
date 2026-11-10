#include "filters.h"
#include <stdlib.h>
#include <string.h>

static int float_cmp(const void *a, const void *b) {
    float fa = *(const float *)a;
    float fb = *(const float *)b;
    return (fa > fb) - (fa < fb);
}

void filters_moving_avg_init(moving_avg_t *f, size_t window) {
    if (window == 0) window = 1;
    if (window > FILTERS_MAX_WINDOW) window = FILTERS_MAX_WINDOW;
    memset(f->buffer, 0, sizeof(f->buffer));
    f->size  = window;
    f->idx   = 0;
    f->count = 0;
}

float filters_moving_avg_update(moving_avg_t *f, float value) {
    f->buffer[f->idx] = value;
    f->idx = (f->idx + 1) % f->size;
    if (f->count < f->size) f->count++;

    float sum = 0.0f;
    for (size_t i = 0; i < f->count; i++) {
        sum += f->buffer[i];
    }
    return sum / (float)f->count;
}

void filters_exp_avg_init(exp_avg_t *f, float alpha) {
    if (alpha < 0.0f) alpha = 0.0f;
    if (alpha > 1.0f) alpha = 1.0f;
    f->alpha       = alpha;
    f->prev        = 0.0f;
    f->initialized = false;
}

float filters_exp_avg_update(exp_avg_t *f, float value) {
    if (!f->initialized) {
        f->prev = value;
        f->initialized = true;
        return value;
    }
    f->prev = f->alpha * value + (1.0f - f->alpha) * f->prev;
    return f->prev;
}

void filters_lowpass_init(lowpass_t *f, float alpha) {
    if (alpha < 0.0f) alpha = 0.0f;
    if (alpha > 1.0f) alpha = 1.0f;
    f->alpha       = alpha;
    f->prev        = 0.0f;
    f->initialized = false;
}

float filters_lowpass_update(lowpass_t *f, float value) {
    if (!f->initialized) {
        f->prev = value;
        f->initialized = true;
        return value;
    }
    f->prev = f->alpha * value + (1.0f - f->alpha) * f->prev;
    return f->prev;
}

void filters_median_init(median_t *f, size_t window) {
    if (window == 0) window = 1;
    if (window > FILTERS_MAX_WINDOW) window = FILTERS_MAX_WINDOW;
    memset(f->buffer, 0, sizeof(f->buffer));
    f->size  = window;
    f->count = 0;
    f->idx   = 0;
}

float filters_median_update(median_t *f, float value) {
    f->buffer[f->idx] = value;
    f->idx = (f->idx + 1) % f->size;
    if (f->count < f->size) f->count++;

    float tmp[FILTERS_MAX_WINDOW];
    memcpy(tmp, f->buffer, sizeof(float) * f->count);
    qsort(tmp, f->count, sizeof(float), float_cmp);

    if (f->count % 2 == 1) {
        return tmp[f->count / 2];
    }
    return (tmp[f->count / 2 - 1] + tmp[f->count / 2]) * 0.5f;
}
