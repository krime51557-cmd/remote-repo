#include <iostream>
#include <memory>
#include "sensor.h"
#include "sensor_manager.h"
// 创建 SensorManager mgr;
// 用 std::make_unique 加入 4 个传感器：
// TempSensor(101, "腔体温度", 35.2f)（告警）
// TempSensor(102, "环境温度", 24.5f)（正常）
// PressureSensor(201, "真空压力", 120.5f)（告警）
// PressureSensor(202, "管道压力", 85.0f)（正常）
// 故意再加一个重复编号 101，验证 addSensor 返回 false
// 调用 mgr.printAll() 打印全部
// 用 mgr.findById(101) 找到 101 号，判空后调 setValue(25.0f) 解除告警
// 用 2 个 Lambda 调 mgr.printFiltered(...)：
// Lambda 1：筛所有告警传感器 → 预期只输出 201
// Lambda 2：捕获 float min_v = 50.0f;，筛读数 > min_v → 预期输出 201、202
// 调用 mgr.saveToFile("sensors_report.txt") 保存结果，检查文件

int main()
{
    SensorManager mgr;
    mgr.addSensor(std::make_unique<TempSensor>(101, "腔体温度", 35.2f));
    mgr.addSensor(std::make_unique<TempSensor>(102, "环境温度", 24.5f));
    mgr.addSensor(std::make_unique<PressureSensor>(201, "真空压力", 120.5f));
    mgr.addSensor(std::make_unique<PressureSensor>(202, "管道压力", 85.0f));
    mgr.addSensor(std::make_unique<TempSensor>(101, "管道压力", 85.0f));
    mgr.printAll();
    if (mgr.findById(101) != nullptr)
    {
        mgr.findById(101)->setValue(25.0f);
    }
    mgr.printFiltered([](const Sensor &s){return s.isAlarm();});
    float min_v = 50.0f;
    mgr.printFiltered([min_v](const Sensor &s){if(s.getValue() > min_v) return true;else return false;});
    mgr.saveToFile("Sensor_report.txt");

    return 0;
}
