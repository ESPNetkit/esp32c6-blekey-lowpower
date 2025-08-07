#!/bin/bash
# ESP32C6-WROOM-1 BLEKey项目环境设置脚本
# 创建时间：2025年8月7日

echo "=== ESP32C6-WROOM-1 BLEKey项目环境配置 ==="

# 设置项目根目录
PROJECT_ROOT="/Users/rjwang/esp/esp32c6_lowpower_blekey"
ESP_IDF_PATH="$PROJECT_ROOT/tmp/esp-idf-v5.5"

# 检查ESP-IDF目录是否存在
if [ ! -d "$ESP_IDF_PATH" ]; then
    echo "❌ 错误：ESP-IDF目录不存在：$ESP_IDF_PATH"
    exit 1
fi

# 切换到项目目录
cd "$PROJECT_ROOT"
echo "📁 切换到项目目录：$PROJECT_ROOT"

# 设置ESP-IDF环境
echo "🔧 设置ESP-IDF环境..."
source "$ESP_IDF_PATH/export.sh"

# 验证环境设置
echo "✅ 环境验证："
echo "   - ESP-IDF版本：$(idf.py --version)"
echo "   - Python版本：$(python --version)"
echo "   - 工具链：$(which riscv32-esp-elf-gcc)"

# 检查工具链版本
echo "   - GCC版本：$(riscv32-esp-elf-gcc --version | head -n 1)"

echo ""
echo "🎉 环境配置完成！可以开始开发ESP32-C6项目了。"
echo ""
echo "💡 常用命令："
echo "   - 设置目标芯片：idf.py set-target esp32c6"
echo "   - 编译项目：idf.py build"
echo "   - 烧录程序：idf.py flash"
echo "   - 查看串口输出：idf.py monitor"
echo "   - 完整流程：idf.py build flash monitor"
