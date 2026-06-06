# STM32F103 LED Control Project

基于 STM32F103 标准外设库的 LED 控制工程，包含以下功能模块：

## 功能概述
| 功能 | 说明 | 连接引脚 |
|------|------|----------|
| LED控制 | 通过继电器控制LED开关 | PC5 (LED), PB0 (继电器) |
| 蜂鸣器 | 蜂鸣器控制 | PA7 |
| 人体红外 | HC-SR501人体感应开关 | PA2 |
| DHT11 | 温湿度检测 | PC3 |
| OLED | 0.96寸 I2C OLED显示屏 | PB6 (SCL), PB7 (SDA) |
| USART | 蓝牙/WIFI远程控制 | PA9 (TX), PA10 (RX) |

## 控制命令
| 命令 | 效果 |
|------|------|
|  | LED 开启 |
|  | LED 关闭 |

## 硬件引脚定义
- **PC5** - LED (推挽输出)
- **PA7** - 蜂鸣器 (推挽输出)
- **PB0** - 继电器 (推挽输出)
- **PA2** - HC-SR501 红外感应 (浮空输入)
- **PC3** - DHT11 数据 (开漏输出/IPU)
- **PB6** - OLED SCL (推挽输出)
- **PB7** - OLED SDA (开漏输出/浮空输入)
- **PA9**  - USART1 TX (复用推挽输出)
- **PA10** - USART1 RX (浮空输入)

## 工程结构
`
STM32_LED_Project/
├── user/                 # 用户代码
│   ├── main.c            # 主函数
│   ├── stm32f10x_conf.h  # 库配置文件
│   ├── stm32f10x_it.h    # 中断头文件
│   └── stm32f10x_it.c    # 中断服务程序
├── Hardware/             # 硬件驱动
│   ├── GPIO/
│   │   ├── bsp_gpio.c/h  # GPIO初始化
│   ├── OLED/
│   │   ├── oled.c/h      # OLED显示屏驱动
│   ├── delay.c/h         # 延时函数
│   ├── hc_sr501.c/h      # 人体红外感应
│   ├── relay.c/h         # 继电器驱动
│   ├── dht11.c/h         # DHT11温湿度
│   ├── bsp_usart.c/h     # 串口通信
│   └── OLEDFont.h        # 字模表
├── startup/              # 启动文件
│   └── startup_stm32f10x_md.s
├── system/               # 系统文件
│   └── system_stm32f10x.c
└── driver/               # 标准外设库
    ├── inc/              # 头文件 (stm32f10x_*.h, misc.h)
    └── src/              # 源文件 (stm32f10x_*.c, misc.c)
`

## Keil MDK 工程配置步骤
1. 打开 STM32_LED_Project.uvprojx 文件
2. 在 Options for Target 中配置：
   - Device: STM32F103R
   - Output: 勾选 Create HEX File
   - C/C++ -> Include Paths: 添加所有 *.h 所在目录
   - Debug: 选择对应的调试器 (ST-Link/J-Link)
   - Utilities: 选择对应的下载器
3. 编译并下载

## 注意事项
- 工程使用标准外设库 v3.5
- 系统时钟默认72MHz (HSI/PLL)
- USART1波特率 9600bps, 8N1
- OLED 使用软件模拟 I2C 通信
- DHT11 DATA 引脚: PC3
- OLEDFont.h 中的字模数据需要替换为实际汉字字模

## 字模生成
使用 PCtoLCD2002 生成 16x16 汉字字模：
- 点阵大小: 16x16
- 取模方式: 纵向取模
- 字节顺序: 阴码
- 扫描方式: 逐列式
- 数据顺序: 低位在前
