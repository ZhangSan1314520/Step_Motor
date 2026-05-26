#pragma once

#include "FreeRTOS.h"
#include "timers.h"

#include "HAL_System.hpp"

#ifndef JOY_MODULE_INSTANCE_MAX_NUM
#define JOY_MODULE_INSTANCE_MAX_NUM 2
#endif

typedef enum
{
    JOY_KEY_1,
    JOY_KEY_2,
    JOY_KEY_3,
    JOY_KEY_4,
    JOY_KEY_5,
    JOY_KEY_6,
    JOY_KEY_7,
    JOY_KEY_8,
    JOY_KEY_9,
    JOY_KEY_10,
    JOY_KEY_11,
    JOY_KEY_12,
    JOY_KEY_UP,
    JOY_KEY_DOWN,
    JOY_KEY_LEFT,
    JOY_KEY_RIGHT,
} JOY_KEY_TYPE;

typedef enum
{
    JOY_KEY_RELEASED,
    JOY_KEY_PRESSED,
} JOY_KEY_STATE;

typedef struct
{
    uint8_t joy_id;
    bool active;
    uint32_t last_update_time;
} joy_info_t;

typedef struct
{
    float x;      // X轴, 范围: [-1.0, 1.0]
    float y;      // Y轴, 范围: [-1.0, 1.0]
    float z;      // Z轴, 范围: [-1.0, 1.0]
    float rz;     // RZ轴, 范围: [-1.0, 1.0]
    uint16_t key; // 按键
} joy_data_t;

class Joy_Module
{
private:
    static Joy_Module *_joy_list[JOY_MODULE_INSTANCE_MAX_NUM];
    static int _joy_count;

    static void _timer_joy_check(TimerHandle_t xTimer);

    TimerHandle_t _timer_joy_check_handle;

    char _name[16];
    uint16_t _timeout_ms;

    joy_info_t _info;
    joy_data_t _data;

public:
    static Joy_Module *get_joy_module(int index);

    bool init(const char *name = "Joy", uint16_t timeout_ms = 1000);
    void update(joy_data_t joy_data);
    bool is_active(void) { return _info.active; };

    joy_info_t &get_info(void) { return _info; };
    joy_data_t &get_data(void) { return _data; };

    uint8_t get_id(void) { return _info.joy_id; };
    char* get_name(void) { return _name; };

    float get_x(void) { return _data.x; };
    float get_y(void) { return _data.y; };
    float get_z(void) { return _data.z; };
    float get_rz(void) { return _data.rz; };
    JOY_KEY_STATE get_key(JOY_KEY_TYPE key_type)
    {
        return (_data.key & (1 << (uint8_t)key_type)) ? JOY_KEY_PRESSED : JOY_KEY_RELEASED;
    };
};