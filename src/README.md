# ESP32C6 BLEKey 低功耗项目

基于ESP32C6-WROOM-1开发板的低功耗BLE扫描设备项目。使用LP Core实现按键/定时器唤醒，唤醒后进行BLE扫描检查特定设备，然后重新进入深度睡眠。

## 项目特性

- **双重唤醒源**：GPIO2按键唤醒 + 30秒定时器唤醒
- **LP Core集成**：集成了GPIO唤醒和定时器功能
- **深度睡眠功耗**：目标<50uA睡眠电流
- **快速唤醒**：<100ms唤醒时间
- **模块化设计**：为后续BLE功能预留接口

## 硬件要求

- ESP32C6-WROOM-1开发板（ESP32-C6-DevKitC-1）
- 外部按键连接到GPIO2（可选，可使用杜邦线模拟）
- USB-A to USB-C线缆（用于编程和调试）
- 串口调试工具

## 项目结构

```
src/
├── CMakeLists.txt              # 项目根CMakeLists
├── sdkconfig.defaults          # 默认配置
├── main/
│   ├── CMakeLists.txt         # 主组件CMakeLists
│   ├── main.c                 # 主程序文件
│   └── ulp/
│       └── main.c             # LP Core程序
└── build/                     # 编译输出目录
```

## 关键参数

- **定时器唤醒周期**：30秒
- **BLE扫描周期**：5秒（后续实现）
- **唤醒GPIO**：GPIO2（支持LP Core）
- **目标平台**：ESP32C6-WROOM-1
- **ESP-IDF版本**：v5.5

## 编译和烧录

### 1. 环境准备

```bash
# 切换到项目根目录
cd /path/to/esp32c6_lowpower_blekey

# 设置ESP-IDF环境
source ./setup_env.sh
```

### 2. 编译项目

```bash
cd src
idf.py set-target esp32c6
idf.py build
```

### 3. 烧录程序

```bash
# 替换 PORT 为实际的串口设备
idf.py -p PORT flash

# 查看串口输出
idf.py -p PORT monitor
```

### 4. 完整流程

```bash
idf.py build flash monitor
```

## 功能说明

### 主程序功能 (main.c)

1. **系统初始化**：
   - 延迟1秒等待USB-Serial-JTAG重连
   - 配置GPIO2为输入，启用内部上拉
   - 设置下降沿中断触发

2. **唤醒原因检测**：
   - 识别唤醒来源（首次启动、LP Core唤醒）
   - 显示详细的唤醒原因信息

3. **LP Core管理**：
   - 初次启动时加载LP Core程序
   - 配置双重唤醒源（GPIO + 定时器）

4. **业务逻辑预留**：
   - ULP唤醒后的BLE扫描逻辑占位
   - 5秒扫描周期模拟

5. **睡眠管理**：
   - 进入深度睡眠前的资源清理
   - 启用ULP唤醒源

### LP Core程序功能 (ulp/main.c)

1. **GPIO监控**：
   - 检测GPIO2电平状态
   - 按键按下时立即唤醒主CPU

2. **定时器功能**：
   - 30秒周期性中断
   - 自动重新设置下次唤醒时间

3. **唤醒原因追踪**：
   - 记录GPIO唤醒计数
   - 记录定时器唤醒计数
   - 设置唤醒原因标志

4. **中断处理**：
   - 定时器中断服务程序
   - 中断状态清理

## 硬件连接

### GPIO配置

- **GPIO2**：按键输入（LP Core支持）
  - 按键一端接GPIO2
  - 按键另一端接GND
  - 内部上拉电阻已启用
  - 下降沿触发唤醒

- **GPIO8**：板载RGB LED（可用于状态指示）
- **GPIO9**：板载Boot按键
- **EN/RST**：复位按键

### 电源管理

- 支持USB和外部5V/3.3V供电
- J5跳线可用于电流测量
- 深度睡眠模式下最低功耗<50uA

## 调试信息

程序启动后会输出详细的调试信息：

```
ESP32C6 BLEKey Low Power Project Starting...
Configuration: GPIO2 button wakeup, 30-second timer wakeup
Wakeup was not caused by deep sleep: 0
Not a ULP wakeup, initializing LP Core program...
LP Core configured with GPIO and Timer wakeup sources
LP Core program initialized successfully
Entering deep sleep mode...
Wakeup sources: GPIO2 button press OR 30-second timer
```

## 性能指标

- **深度睡眠电流**：<50uA（目标）
- **唤醒时间**：<100ms
- **系统稳定性**：7x24小时连续运行
- **BLE扫描周期**：5秒（后续实现）
- **定时器精度**：±100ms（30秒周期）

## 已完成功能

- ✅ ESP-IDF v5.5环境配置
- ✅ ESP32-C6目标芯片设置
- ✅ LP Core GPIO唤醒功能
- ✅ LP Core定时器唤醒功能
- ✅ 双重唤醒源集成
- ✅ 深度睡眠管理
- ✅ 唤醒原因检测
- ✅ 项目编译和烧录验证

## 待实现功能

- [ ] BLE Central扫描功能
- [ ] 目标设备检测逻辑
- [ ] NVS配置管理
- [ ] 功耗优化
- [ ] 错误处理和恢复
- [ ] LED状态指示
- [ ] 远程配置接口

## 故障排除

### 编译错误

1. **找不到ESP-IDF**：
   ```bash
   source ./setup_env.sh
   ```

2. **目标芯片不正确**：
   ```bash
   idf.py set-target esp32c6
   ```

3. **ULP编译失败**：
   检查`main/ulp/main.c`文件是否存在

### 运行问题

1. **无法唤醒**：
   - 检查GPIO2连接
   - 确认按键接地良好
   - 验证30秒定时器功能

2. **功耗过高**：
   - 检查外设配置
   - 验证深度睡眠设置
   - 测量J5跳线电流

## 开发参考

### ESP-IDF示例

- LP Core GPIO唤醒：`examples/system/ulp/lp_core/gpio_wakeup/`
- LP Core定时器：`examples/system/ulp/lp_core/lp_timer_interrupt/`
- BLE Central：`examples/bluetooth/nimble/blecent/`

### 文档链接

- [ESP32-C6技术参考手册](https://www.espressif.com/sites/default/files/documentation/esp32-c6_technical_reference_manual_en.pdf)
- [ESP32-C6-DevKitC-1用户指南](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32c6/esp32-c6-devkitc-1/user_guide.html)
- [ESP-IDF编程指南](https://docs.espressif.com/projects/esp-idf/en/v5.5/)

## 版本信息

- **创建时间**：2025年8月7日
- **ESP-IDF版本**：v5.5
- **项目版本**：v1.0-基础框架
- **最后更新**：阶段1.3完成 - 基础项目结构创建
