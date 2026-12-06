# SensorManager 施工规格清单（W1 硬验收）

## 目录结构
```text
sensor_manager/
├── sensor.h            // 抽象父类 Sensor + 子类 TempSensor / PressureSensor 声明
├── sensor.cpp          // 上述类成员函数实现
├── sensor_manager.h    // 管理类 SensorManager 声明
├── sensor_manager.cpp  // 管理类实现
└── main.cpp            // 测试主流程（全工程 0 行 delete）
```

---

## 模块 A：`sensor.h` / `sensor.cpp`
- **抽象父类 `Sensor`**
  - `protected`：`int m_id;`、`std::string m_name;`、`float m_value;`
  - 有参构造（`const std::string &name` + 初始化列表）
  - 虚析构：`virtual ~Sensor() = default;`
  - 普通接口：`getId() const`、`getName() const`、`getValue() const`、`setValue(float v)`
  - 3 个纯虚函数（`= 0`）：
    - `virtual std::string getType() const = 0;`（返回 `"TEMP"` 或 `"PRESSURE"`）
    - `virtual bool isAlarm() const = 0;`
    - `virtual void showDetail() const = 0;`
- **两个子类**（`public` 继承 `Sensor`，重写全加 `override`）
  - `TempSensor`：`> 30.0f || < 10.0f` 告警，单位 `℃`
  - `PressureSensor`：`> 100.0f` 告警，单位 `kPa`

---

## 模块 B：`sensor_manager.h` / `sensor_manager.cpp`
- **`private` 成员**：
  - `std::vector<std::unique_ptr<Sensor>> m_sensors;`
  - `std::map<int, Sensor *> m_index;`
- **`public` 5 个方法**：
  1. `bool addSensor(std::unique_ptr<Sensor> sensor)`
     - 判空、用 `m_index.count(id)` 查重（已存在返回 `false`）
     - 记录 `m_index[id] = sensor.get();`
     - 移交 `m_sensors.push_back(std::move(sensor));`，返回 `true`
  2. `Sensor *findById(int id) const`
     - 用 `auto it = m_index.find(id);` 查找，找到返回 `it->second`，找不到返回 `nullptr`
  3. `void printAll() const`
     - 范围 `for (const auto &s : m_sensors)` 依次调用 `s->showDetail()`
  4. `void printFiltered(const std::function<bool(const Sensor &)> &filter) const`（需 `#include <functional>`）
     - 判空 `if (!filter) return;` 后遍历 `m_sensors`，`filter(*s)` 为 `true` 时调用 `s->showDetail()`
  5. `bool saveToFile(const std::string &filename) const`（需 `#include <fstream>`）
     - `std::ofstream out(filename);`（`if (!out.is_open()) return false;`）
     - 逐行写入：`类型 编号 名称 读数`，成功返回 `true`

---

## 模块 C：`main.cpp` 验收测试
1. 创建 `SensorManager mgr;`
2. 用 `std::make_unique` 加入 4 个传感器：
   - `TempSensor(101, "腔体温度", 35.2f)`（告警）
   - `TempSensor(102, "环境温度", 24.5f)`（正常）
   - `PressureSensor(201, "真空压力", 120.5f)`（告警）
   - `PressureSensor(202, "管道压力", 85.0f)`（正常）
   - 故意再加一个重复编号 `101`，验证 `addSensor` 返回 `false`
3. 调用 `mgr.printAll()` 打印全部
4. 用 `mgr.findById(101)` 找到 101 号，判空后调 `setValue(25.0f)` 解除告警
5. 用 **2 个 Lambda** 调 `mgr.printFiltered(...)`：
   - Lambda 1：筛所有告警传感器 → 预期只输出 **`201`**
   - Lambda 2：捕获 `float min_v = 50.0f;`，筛读数 `> min_v` → 预期输出 **`201`、`202`**
6. 调用 `mgr.saveToFile("sensors_report.txt")` 保存结果，检查文件

---

## 编译与运行命令（终端进入 `sensor_manager` 目录执行）
```powershell
g++ -g -Wall -Wextra -std=c++17 -finput-charset=UTF-8 -fexec-charset=UTF-8 main.cpp sensor.cpp sensor_manager.cpp -o sensor_manager.exe; .\sensor_manager.exe
```
