#pragma once

#include <cstdint>

#include <esp_lvgl_port.h>

class lvgl_lock {
public:
    explicit lvgl_lock(uint32_t timeout_ms = 0) : m_locked(lvgl_port_lock(timeout_ms)) {}
    ~lvgl_lock() { if (m_locked) lvgl_port_unlock(); }

    lvgl_lock(const lvgl_lock&) = delete;
    lvgl_lock& operator=(const lvgl_lock&) = delete;

public:
    bool is_locked() const {
        return m_locked;
    }

private:
    bool m_locked;
};