---
applyTo: '**'
---

# 总体要求
- 模块一般暴露 xx_init 和 xx_update 方法，如果需要暴露实例，保持使用 `#pragma once` 来创建 .h，来确保模块单例。
- 与模块自身有关的 private 变量在 .c/.cpp 内部定义即可，不在 .h 中定义即不会暴露。
- 引脚使用宏定义，`#define PIN_XXX`，不使用变量，不在 .h 中定义。常量偏爱 define 而非变量。
- 偏爱 C++ 新特性，如 lambda、std::vector。
- 不要 Overengineering！不要 Overengineering！不要 Overengineering！保持代码实现简短简单。如果可能，减少代码的更改。
- 英文注释。

