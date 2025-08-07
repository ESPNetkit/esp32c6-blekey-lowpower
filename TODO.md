# ESP32C6-WROOM-1 BLEKey低功耗项目 - 详细TODO

## 项目概述
基于ESP32C6-WROOM-1开发板的低功耗BLE扫描设备项目。使用LP Core实现按键/定时器唤醒，唤醒后进行BLE扫描检查特定设备，然后重新进入深度睡眠。

**关键参数**：
- 定时器唤醒周期：30秒
- BLE扫描周期：5秒
- 目标平台：ESP32C6-WROOM-1
- ESP-IDF版本：v5.5（当前可用）

## 阶段一：环境搭建与基础项目创建 ✅

### 1.1 ESP-IDF环境验证与配置 ✅
- [x] 验证ESP-IDF v5.5安装完整性
- [x] 设置ESP-IDF环境变量 (`export.sh`)
- [x] 验证ESP32-C6工具链可用性
- [x] 测试基础编译功能 (`idf.py build`)
- [x] **交付物**：能够成功编译ESP32-C6项目的开发环境, 可以调用source ./setup_env.sh来完成编译环境的设置

### 1.2 示例代码验证与测试 ✅
- [x] 测试LP Core GPIO唤醒示例
  - ✅ 编译成功：`examples/system/ulp/lp_core/gpio_wakeup/`
  - ✅ 项目配置为ESP32-C6目标芯片
  - ✅ 验证GPIO2按键唤醒功能设计
  - ✅ 硬件测试成功：程序正常启动，进入深度睡眠，等待GPIO2唤醒
- [x] 测试LP Core定时器中断示例
  - ✅ 编译成功：`examples/system/ulp/lp_core/lp_timer_interrupt/`
  - ✅ 项目配置为ESP32-C6目标芯片
  - ✅ 验证定时器中断（每500ms）功能设计
  - ✅ 硬件测试成功：中断计数正常递增，定时器工作正常
- [x] 测试BLE Central扫描示例
  - ✅ 编译成功：`examples/bluetooth/nimble/blecent/`
  - ✅ 项目配置为ESP32-C6目标芯片
  - ✅ 验证BLE扫描和连接功能设计
  - ✅ 硬件测试成功：BLE主机任务启动，扩展发现过程开始，MAC地址识别正常
- [x] **交付物**：✅ 所有参考示例均编译且硬件测试成功，ESP32-C6完全兼容性确认

### 1.3 基础项目结构创建 ✅
- [x] 在工作目录创建项目文件夹结构
- [x] 从LP Core GPIO唤醒示例复制基础代码
  - 源路径：`tmp/esp-idf-v5.5/examples/system/ulp/lp_core/gpio_wakeup/`
  - 目标路径：`src/` 
- [x] 从LP Core定时器中断示例复制定时器代码
  - 源路径：`tmp/esp-idf-v5.5/examples/system/ulp/lp_core/lp_timer_interrupt/`
- [x] 合并两个示例：实现GPIO和定时器双重唤醒源
- [x] 验证合并后的代码可以正常编译和运行
- [x] 设置项目CMakeLists.txt和Kconfig配置
- [x] **交付物**：✅ 可编译运行的基础LP Core项目骨架
  - ✅ 项目结构：`src/main/main.c`（主程序）+ `src/main/ulp/main.c`（LP Core程序）
  - ✅ 编译成功：生成`esp32c6_blekey_lowpower.bin`（大小：0x2c180字节）
  - ✅ 双重唤醒源：GPIO2按键唤醒 + 30秒定时器唤醒
  - ✅ 完整README文档：功能说明、编译指南、调试信息

### 1.4 硬件连接验证
- [ ] 连接ESP32C6-WROOM-1开发板到开发环境
- [ ] 验证USB连接和串口通信
- [ ] 测试GPIO2按键连接（外接按键或使用杜邦线模拟）
- [ ] 验证板载Boot按键（GPIO9）功能
- [ ] 测试板载RGB LED（GPIO8）指示功能
- [ ] 检查32kHz晶振是否正常工作
- [ ] **交付物**：硬件连接正确，所有外设功能验证通过

## 阶段二：LP Core核心功能实现 [未开始]

### 2.1 LP Core GPIO唤醒功能
- [ ] 配置GPIO引脚用于按键输入
  - 使用GPIO2（与示例保持一致，支持LP Core）
  - 配置为输入模式，启用内部上拉
  - 设置下降沿中断触发
- [ ] 实现GPIO中断唤醒机制
- [ ] 添加按键防抖处理
- [ ] 测试按键唤醒功能
- [ ] **交付物**：按键按下能够唤醒主CPU的LP Core程序

### 2.2 LP Core定时器唤醒功能  
- [ ] 配置LP定时器30秒周期中断
- [ ] 实现定时器中断处理函数
- [ ] 集成定时器和GPIO双唤醒源
- [ ] 测试定时器唤醒功能
- [ ] **交付物**：每30秒自动唤醒主CPU的LP Core程序

### 2.3 LP Core与主CPU通信
- [ ] 设计LP Core到主CPU的唤醒原因传递机制
- [ ] 实现唤醒源识别（按键 vs 定时器）
- [ ] 添加状态共享内存区域
- [ ] **交付物**：主CPU能识别唤醒来源的通信机制

## 阶段三：BLE扫描功能实现 [未开始]

### 3.1 BLE Central基础功能
- [ ] 从BLE Central示例复制BLE初始化代码
  - 源路径：`tmp/esp-idf-v5.5/examples/bluetooth/nimble/blecent/`
- [ ] 配置NimBLE协议栈
- [ ] 实现BLE控制器初始化
- [ ] 测试基础BLE功能启动
- [ ] **交付物**：能够启动BLE功能的主程序

### 3.2 BLE扫描功能实现
- [ ] 实现被动BLE扫描功能
- [ ] 配置扫描参数（5秒扫描窗口）
- [ ] 添加设备过滤机制（按设备名称/MAC/服务UUID）
- [ ] 实现扫描结果处理和存储
- [ ] **交付物**：能够扫描并识别特定BLE设备的功能

### 3.3 目标设备检测逻辑
- [ ] 定义目标BLE设备识别规则
  - 设备名称匹配
  - MAC地址匹配  
  - 服务UUID匹配
  - RSSI阈值判断
- [ ] 实现设备检测算法
- [ ] 添加检测结果日志输出
- [ ] **交付物**：可配置的目标设备检测系统

## 阶段四：电源管理与睡眠功能 [未开始]

### 4.1 深度睡眠配置
- [ ] 从Power Save示例学习睡眠配置
  - 源路径：`tmp/esp-idf-v5.5/examples/bluetooth/nimble/power_save/`
- [ ] 配置ESP32-C6深度睡眠模式
- [ ] 设置唤醒源（LP Core）
- [ ] 实现睡眠前的资源清理
- [ ] **交付物**：可靠的深度睡眠进入/退出机制

### 4.2 电源管理优化
- [ ] 配置32kHz晶振作为低功耗时钟源
- [ ] 优化BLE扫描功耗
- [ ] 实现快速启动机制
- [ ] 添加功耗测量点
- [ ] **交付物**：优化后的低功耗系统（目标<50uA睡眠电流）

## 阶段五：系统集成与状态机 [未开始]

### 5.1 主状态机设计
- [ ] 设计系统状态机
  - DEEP_SLEEP：深度睡眠状态
  - WAKE_UP：唤醒初始化状态  
  - BLE_SCAN：BLE扫描状态
  - DEVICE_CHECK：设备检查状态
  - RESULT_OUTPUT：结果输出状态
- [ ] 实现状态转换逻辑
- [ ] 添加状态持久化机制
- [ ] **交付物**：完整的系统状态机

### 5.2 错误处理与恢复
- [ ] 实现BLE初始化失败处理
- [ ] 添加扫描超时处理
- [ ] 实现看门狗机制
- [ ] 添加系统复位恢复功能
- [ ] **交付物**：健壮的错误处理系统

## 阶段六：配置化与用户接口 [未开始]

### 6.1 配置管理系统
- [ ] 设计配置参数结构
  - 扫描周期配置
  - 目标设备配置
  - 睡眠周期配置
  - GPIO引脚配置
- [ ] 实现NVS配置存储
- [ ] 添加配置验证机制
- [ ] **交付物**：灵活的配置管理系统

### 6.2 调试与监控接口
- [ ] 实现串口调试接口
- [ ] 添加运行状态LED指示
- [ ] 实现远程配置功能（可选）
- [ ] 添加统计信息收集
- [ ] **交付物**：完整的调试和监控系统

## 阶段七：测试与优化 [未开始]

### 7.1 功能测试
- [ ] 单元测试：各模块独立测试
- [ ] 集成测试：完整流程测试
- [ ] 压力测试：长时间运行测试
- [ ] 边界测试：异常情况测试
- [ ] **交付物**：完整的测试报告

### 7.2 性能优化
- [ ] 功耗优化测试
- [ ] 启动时间优化
- [ ] 内存使用优化
- [ ] 代码大小优化
- [ ] **交付物**：性能优化报告

## 阶段八：文档与部署 [未开始]

### 8.1 技术文档
- [ ] API文档
- [ ] 用户使用手册
- [ ] 硬件连接指南
- [ ] 故障排除指南
- [ ] **交付物**：完整的技术文档

### 8.2 项目交付
- [ ] 代码整理与注释完善
- [ ] 构建脚本优化
- [ ] 示例配置文件
- [ ] 演示程序
- [ ] **交付物**：可交付的完整项目

## 关键技术参考

### ESP-IDF示例参考路径
- LP Core GPIO唤醒：`tmp/esp-idf-v5.5/examples/system/ulp/lp_core/gpio_wakeup/`
- LP Core定时器：`tmp/esp-idf-v5.5/examples/system/ulp/lp_core/lp_timer_interrupt/`
- BLE Central：`tmp/esp-idf-v5.5/examples/bluetooth/nimble/blecent/`
- BLE功耗管理：`tmp/esp-idf-v5.5/examples/bluetooth/nimble/power_save/`

### 示例验证状态 ✅
- [x] GPIO唤醒示例：✅ 硬件验证通过 - 深度睡眠和GPIO2唤醒功能正常
- [x] 定时器中断示例：✅ 硬件验证通过 - 500ms定时器中断计数正常
- [x] BLE Central示例：✅ 硬件验证通过 - BLE初始化成功，扫描功能启动
- [ ] BLE功耗示例：未验证

### ESP32-C6-DevKitC-1详细硬件信息
**开发板版本**：ESP32-C6-DevKitC-1 v1.2
**模块**：ESP32-C6-WROOM-1（8MB SPI Flash）
**官方文档**：https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32c6/esp32-c6-devkitc-1/user_guide.html

**GPIO引脚配置**：
```
J1引脚排列（左侧）：
- Pin 12: GPIO2 (LP_GPIO2, LP_UART_RTSN, ADC1_CH2)
- Pin 9:  GPIO8 (板载RGB LED)
- Pin 7:  GPIO0 (LP_GPIO0, LP_UART_DTRN, ADC1_CH0)

J3引脚排列（右侧）：
- Pin 11: GPIO9 (Boot按键连接，Strapping Pin)
```

**电源管理**：
- 深度睡眠电流：34uA（理论值）
- J5跳线：用于电流测量
- 支持3.3V和5V供电

### 硬件要求
- ESP32C6-WROOM-1开发板（ESP32-C6-DevKitC-1）
- 外部32kHz晶振（用于低功耗时钟）
- USB-A to USB-C线缆（用于编程和调试）
- 调试串口连接
- 电流测量设备（用于功耗验证）

### ESP32-C6-DevKitC-1 GPIO信息
**开发板按键**：
- Boot按键：连接到GPIO9（Strapping Pin，内部上拉）
- Reset按键：连接到EN/RST引脚

**可用GPIO引脚**：
- **GPIO0-GPIO23**：通用IO引脚
- **推荐按键GPIO**：GPIO2（LP_GPIO2，支持LP Core唤醒，示例中使用）
- **RGB LED**：GPIO8（板载WS2812 RGB LED）
- **其他LP GPIO**：GPIO0-GPIO7（支持LP Core低功耗模式）

**按键连接推荐**：
- 项目按键：GPIO2（与示例保持一致，支持LP Core唤醒）
- 按键电路：按键一端接GPIO2，另一端接GND，内部使用上拉电阻
- 唤醒模式：下降沿触发（按键按下时）

### 预期性能指标
- 深度睡眠电流：<50uA（ESP32-C6规格：34uA）
- 唤醒时间：<100ms
- BLE扫描周期：5秒
- 定时器周期：30秒
- 系统稳定性：7x24小时连续运行

## 备注
- 所有代码应包含详细注释
- 每个阶段完成后需要进行代码审查
- 关键功能需要有单元测试覆盖
- 性能指标需要在实际硬件上验证
- 文档应当实时更新，保持与代码同步

---
**创建时间**：2025年8月7日  
**ESP-IDF版本**：v5.5  
**目标平台**：ESP32C6-WROOM-1  
**项目负责人**：待分配  
**预计完成时间**：待评估
