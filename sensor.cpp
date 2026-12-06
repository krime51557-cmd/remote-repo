#include "sensor.h"

Sensor::Sensor(int id, const std::string &name, float val) : m_id(id), m_name(name), m_value(val)
{
    std::cout << "Sensor有参构造" << std::endl;
}

int Sensor::getId() const
{
    return m_id;
}

std::string Sensor::getName() const
{
    return m_name;
}

float Sensor::getValue() const
{
    return m_value;
}

void Sensor::setValue(float val)
{
    m_value = val;
}

TempSensor::TempSensor(int id, const std::string &name, float val) : Sensor(id, name, val)
{
}

TempSensor::~TempSensor()
{
    std::cout << "TempSensor析构" << std::endl;
};

bool TempSensor::isAlarm() const
{
    if (m_value > 30.0f || m_value < 10.0f)
    {
        return true;
    }
    else
        return false;
}

void TempSensor::showDetail() const
{
    std::cout << "温度：" << m_value << std::endl;
    if (isAlarm())
    {
        std::cout << "[温度警告]" << std::endl;
    }
    else
        std::cout << "[温度正常]" << std::endl;
}

std::string TempSensor::getType() const
{
    return "温度";
}

PressureSensor::PressureSensor(int id, const std::string &name, float val) : Sensor(id, name, val)
{
}

PressureSensor::~PressureSensor()
{
    std::cout << "PressureSensor析构" << std::endl;
};

bool PressureSensor::isAlarm() const
{
    std::cout << "气压：" << m_value << std::endl;
    if (m_value > 100.0f)
    {
        return true;
    }
    else
        return false;
}

void PressureSensor::showDetail() const
{
    if (isAlarm())
    {
        std::cout << "[气压警告]" << std::endl;
    }
    else
        std::cout << "[气压正常]" << std::endl;
}

std::string PressureSensor::getType() const
{
    return "气压";
}