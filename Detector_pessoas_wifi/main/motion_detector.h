#ifndef MOTION_DETECTOR_H
#define MOTION_DETECTOR_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "config.h"
#include "filters.h"

typedef struct {
    int8_t  current[CSI_SUBCARRIER_MAX];
    int8_t  previous[CSI_SUBCARRIER_MAX];
    size_t  length;
    bool    has_previous;
} csi_buffer_t;

typedef struct {
    csi_buffer_t csi;
    moving_avg_t energy_avg;
    float        energy;
    float        energy_mean;
    float        threshold;
    size_t       window;
    size_t       motion_events;
    size_t       min_events;
    bool         motion;
} motion_detector_t;

void  motion_detector_init(motion_detector_t *m, size_t window, float threshold, size_t min_events);

void  motion_detector_set_csi(motion_detector_t *m, const int8_t *csi, size_t length, int8_t rssi);

float motion_detector_compute_energy(motion_detector_t *m);

void  motion_detector_update(motion_detector_t *m);

bool  motion_detector_is_motion(const motion_detector_t *m);

#endif
