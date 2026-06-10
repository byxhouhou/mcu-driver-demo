# Embedded Interview Drivers

## 项目目的

本项目用 C 整理 UART、SPI、I2C、CAN 常见工程写法和面试知识点。代码分为可在 PC GCC 上测试的 `core/` 与依赖 STM32 HAL 风格接口的 `drivers/`。

## 目录分层

```text
core/       纯 C 核心逻辑，不包含 HAL 类型
drivers/    HAL 硬件适配、中断回调和硬件事务
tests/      PC GCC 最小单元测试
docs/       面试复习文档
```

运行核心测试与驱动层语法检查：

```sh
make test
make check-drivers
```

## 模块列表

| 模块 | 代码内容 | 复习重点 |
|---|---|---|
| UART | ISR 接收、环形缓冲区、协议帧解析 | 中断最小化、生产者/消费者、粘包与半包 |
| SPI | Flash ID/读取/页写、DMA 框架 | 全双工、模式、CS 时序、DMA |
| I2C | 寄存器读写、Bus Recovery | ACK、Repeated Start、开漏与总线恢复 |
| CAN | 过滤、标准/扩展帧、RX 队列 | 仲裁、位时序、错误状态 |

`drivers/include/mcu_hal_compat.h` 只提供最小 HAL 类型和原型。真实工程应使用芯片厂商 HAL 头文件替换它。

## 推荐学习顺序

1. UART：理解中断和前台任务如何解耦。
2. SPI：掌握同步总线、Flash 命令和 DMA。
3. I2C：理解开漏、ACK、Repeated Start 和异常恢复。
4. CAN：最后学习仲裁、位时序、过滤和错误管理。
5. 阅读 `docs/interview_questions.md`，用代码细节支撑口头回答。

## 移植到真实 STM32 工程

1. 将 `core/` 和 `drivers/` 加入工程，并配置对应 include 路径。
2. 用 `stm32xx_hal.h` 替换 `drivers/include/mcu_hal_compat.h`；不同系列的 CAN 可能是 bxCAN 或 FDCAN。
3. 在 `HAL_UART_RxCpltCallback`、`HAL_SPI_TxRxCpltCallback`、`HAL_SPI_ErrorCallback`、`HAL_CAN_RxFifo0MsgPendingCallback` 中调用对应模块 ISR 函数，并按句柄区分实例。
4. 实现 SPI CS GPIO 回调和 I2C Recovery GPIO/延时回调。
5. 根据器件手册调整 SPI Flash 地址宽度、页大小、Busy 位和命令。
6. 根据 APB 时钟、目标波特率和采样点配置 CAN Prescaler、SJW、BS1、BS2。
7. 在 RTOS 中用信号量/事件替代 DMA 完成的忙等待，并评估 ISR 与任务之间的内存屏障和临界区。

## 后续计划

- UART 空闲线 + DMA 双缓冲接收
- SPI/I2C DMA 与 FreeRTOS 同步封装
- CAN/FDCAN 统一适配与 Bus-Off 自动恢复
- BootLoader 升级协议与 Flash 分区
- HardFault 寄存器抓取、栈回溯和故障持久化

## 说明

本仓库示例可做语法编译，但链接时需要真实 HAL 实现。示例中的超时基于 `HAL_GetTick()`；若在关中断区或 Tick 停止的低功耗状态调用，需要改用可靠时基。
