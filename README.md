# SensorManager (C++17)

基于现代 C++17 实现的多通道传感器管理系统，用于嵌入式仪器/设备软件开发的面向对象与内存管理实战。

## 核心特性
- **面向对象与多态**：抽象基类 `Sensor` 定义统一接口（纯虚函数 + 虚析构），`TempSensor` / `PressureSensor` 通过 `override` 实现各自告警阈值与单位展示。
- **RAII 与零内存泄漏**：使用 `std::vector<std::unique_ptr<Sensor>>` 配合 `std::make_unique` 和 `std::move` 自动托管多态对象生命周期，全工程 0 手动 `delete`。
- **高效索引**：基于 `std::map<int, Sensor *>` 实现按设备编号 `O(log N)` 查重与快速定位。
- **灵活回调筛选**：通过 `std::function` + Lambda 表达式实现可扩展的自定义过滤打印。
- **数据落盘**：使用 `std::ofstream` 将传感器状态持久化导出为文本报告。

## 目录结构
```text
sensor_manager/
├── sensor.h            # 抽象基类 Sensor 与 TempSensor / PressureSensor 声明
├── sensor.cpp          # 传感器类实现
├── sensor_manager.h    # 管理类 SensorManager 声明
├── sensor_manager.cpp  # 容器管理、回调筛选与文件导出实现
└── main.cpp            # 功能验证主程序
```

## 编译与运行
```bash
g++ -g -Wall -Wextra -std=c++17 main.cpp sensor.cpp sensor_manager.cpp -o sensor_manager
./sensor_manager
```
