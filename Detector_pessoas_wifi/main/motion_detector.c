#include "motion_detector.h"
#include <string.h>
#include <math.h>

void motion_detector_init(motion_detector_t *m, size_t window, float threshold, size_t min_events) {
    if (m == NULL) {
        return;
    }
    memset(m, 0, sizeof(*m));
    m->threshold  = threshold;
    m->window     = window;
    m->min_events = min_events;
    filters_moving_avg_init(&m->energy_avg, window);
}

void motion_detector_set_csi(motion_detector_t *m, const int8_t *csi, size_t length, int8_t rssi) {
    (void)rssi;
    if (m == NULL || csi == NULL || length < 2) {
        return;
    }

    if (length > CSI_SUBCARRIER_MAX) {
        length = CSI_SUBCARRIER_MAX;
    }

    if (m->csi.has_previous && m->csi.length == length) {
        memcpy(m->csi.previous, m->csi.current, sizeof(int8_t) * length);
        memcpy(m->csi.current, csi, sizeof(int8_t) * length);
    } else {
        memcpy(m->csi.previous, csi, sizeof(int8_t) * length);
        memcpy(m->csi.current, csi, sizeof(int8_t) * length);
        m->csi.length       = length;
        m->csi.has_previous = true;
    }
}

float motion_detector_compute_energy(motion_detector_t *m) {
    if (m == NULL || !m->csi.has_previous || m->csi.length < 2) {
        return 0.0f;
    }

    float energy = 0.0f;
    for (size_t i = 0; i + 1 < m->csi.length; i += 2) {
        float c_imag = (float)m->csi.current[i];
        float c_real = (float)m->csi.current[i + 1];
        float p_imag = (float)m->csi.previous[i];
        float p_real = (float)m->csi.previous[i + 1];

        float amp_curr = sqrtf(c_imag * c_imag + c_real * c_real);
        float amp_prev = sqrtf(p_imag * p_imag + p_real * p_real);
        energy += fabsf(amp_curr - amp_prev);
    }

    return energy;
}

void motion_detector_update(motion_detector_t *m) {
    if (m == NULL) {
        return;
    }

    m->energy = motion_detector_compute_energy(m);
    m->energy_mean = filters_moving_avg_update(&m->energy_avg, m->energy);

    if (m->energy_mean > m->threshold) {
        if (m->motion_events < m->min_events) {
            m->motion_events++;
        }
        if (m->motion_events >= m->min_events) {
            m->motion = true;
        }
    } else {
        if (m->motion_events > 0) {
            m->motion_events--;
        }
        if (m->motion_events < m->min_events) {
            m->motion = false;
        }
    }
}

bool motion_detector_is_motion(const motion_detector_t *m) {
    if (m == NULL) {
        return false;
    }
    return m->motion;
}
