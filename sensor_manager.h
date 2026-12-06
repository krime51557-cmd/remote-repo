#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <map>
#include <functional>
#include <fstream>
#include "sensor.h"

class SensorManager
{
private:
    std::vector<std::unique_ptr<Sensor>> m_sensor;
    std::map<int, Sensor *> m_index;
public:
    bool addSensor(std::unique_ptr<Sensor> sensor);
    Sensor *findById(int id) const;
    void printAll() const;
    void printFiltered(const std::function<bool(const Sensor &)> &filter);
    bool saveToFile(const std::string &filename) const;
};