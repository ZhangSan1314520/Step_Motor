#include "Joy_Module.hpp"

#include "string.h"                                    // 提供 memset / strncpy / strlen 等内存字符串操作函数

/* ====================== 静态成员定义 ====================== */
// 所有 Joy_Module 实例的指针数组（静态，全局共享）
Joy_Module *Joy_Module::_joy_list[] = {};
// 当前已注册的摇杆实例数量
int Joy_Module::_joy_count = 0;


/* ====================== 获取指定索引的实例 ====================== */
// @index: 实例索引（从 0 开始）
// @return: 对应实例的指针；越界时返回 NULL
Joy_Module *Joy_Module::get_joy_module(int index)
{
    // 索引越界检查，防止数组越界访问
    if (index < 0 || index >= _joy_count)
        return NULL;

    // 返回对应位置的实例指针
    return _joy_list[index];
}


/* ====================== 初始化 ====================== */
// 初始化摇杆模块，注册到全局列表，并启动超时检测定时器
// @name:       摇杆名称字符串（用于调试识别）
// @timeout_ms: 超时时间（毫秒），超过此时间未更新则标记为不活跃
// @return: true = 初始化成功；false = 实例数量已满或 name 为空
bool Joy_Module::init(const char *name, uint16_t timeout_ms)
{
    // 检查实例数量是否已达上限（防止数组溢出）
    if (_joy_count >= JOY_MODULE_INSTANCE_MAX_NUM)
        return false;
    // 检查名称指针是否有效
    if (name == NULL)
        return false;

    // 清空名称缓冲区，防止残留数据
    memset(_name, 0, sizeof(_name));
    // 安全复制名称（最多写 sizeof(_name)-1 字节，末尾自动保留 '\0'）
    strncpy(_name, name, sizeof(_name) - 1);
    // 保存超时阈值
    _timeout_ms = timeout_ms;

    // 初始化摇杆信息结构体
    _info.joy_id = _joy_count;                         // 分配当前计数值作为唯一 ID
    _info.last_update_time = 0;                        // 上次更新时间归零
    _info.active = false;                              // 初始为不活跃状态

    // 清空摇杆数据结构体（所有轴归零、所有按键置为未按下）
    memset(&_data, 0, sizeof(_data));

    // 将本实例注册到全局列表，并将计数 +1
    _joy_list[_joy_count++] = this;

    // 创建 FreeRTOS 软件定时器（500ms 周期，自动重载，用于定期检测超时）
    // 参数: 定时器名、周期、是否自动重载、定时器ID、回调函数
    _timer_joy_check_handle = xTimerCreate("timer_joy_check", pdMS_TO_TICKS(500), pdTRUE, NULL, _timer_joy_check);
    // 启动定时器，等待最多 1000 个 tick（若调度器未启动则在启动后自动开始）
    xTimerStart(_timer_joy_check_handle, 1000);

    return true;
}


/* ====================== 更新摇杆数据 ====================== */
// 由外部协议解析模块调用，将最新摇杆数据写入内部缓存，并刷新活跃状态
// @joy_data: 摇杆数据结构体（轴值、按键状态等）
void Joy_Module::update(joy_data_t joy_data)
{
    // 更新摇杆数据缓存（整体赋值）
    _data = joy_data;
    // 记录本次更新的系统时间戳（用于后续超时判断）
    _info.last_update_time = HAL_System::get_tick_ms();
    // 标记摇杆为活跃状态（表示最近有数据到来）
    _info.active = true;
}


/* ====================== 超时检测定时器回调 ====================== */
// 每 500ms 由 FreeRTOS 定时器自动调用
// 遍历所有已注册摇杆，若距上次更新超过 timeout_ms 则标记为不活跃
// @xTimer: FreeRTOS 定时器句柄（本回调中未使用）
void Joy_Module::_timer_joy_check(TimerHandle_t xTimer)
{
    // 遍历所有已注册的摇杆实例
    for (int i = 0; i < _joy_count; i++)
    {
        Joy_Module *joy = _joy_list[i];              // 取出当前索引的实例指针
        if (joy == NULL)                             // 空指针保护，跳过无效实例
            continue;

        // 获取当前系统时间戳（毫秒）
        uint32_t current_time = HAL_System::get_tick_ms();
        // 判断距上次更新是否超过超时阈值（注意：均为 uint32_t，自动处理溢出）
        if (current_time - joy->_info.last_update_time > joy->_timeout_ms)
        {
            joy->_info.active = false;               // 超时：标记摇杆为不活跃（断线/丢包）
        }
    }
}