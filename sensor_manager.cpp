#include "sensor_manager.h"

bool SensorManager::addSensor(std::unique_ptr<Sensor> sensor)
{
    if (sensor == nullptr)
    {
        return false;
    }
    int id = sensor->getId();
    if (m_index.count(id))
    {
        return false;
    }
    else
    {
        m_index[id] = sensor.get();
        m_sensor.push_back(std::move(sensor));
    }
    return true;
}

Sensor *SensorManager::findById(int id) const
{

    auto it = m_index.find(id);
    if (it != m_index.end())
    {
        return it->second;
    }
    else
        return nullptr;
}

void SensorManager::printAll() const
{
    for (const auto &s : m_sensor)
    {
        std::cout << s->getName() << "的详细信息" << std::endl;
        s->showDetail();
    }
}

void SensorManager::printFiltered(const std::function<bool(const Sensor &)> &filter)
{
    if (!filter)
        return;
    for (const auto &s : m_sensor)
    {
        if (filter(*s) == true)
            s->showDetail();
    }
}

bool SensorManager::saveToFile(const std::string &filename) const
{
    std::ofstream out(filename);
    if (!out.is_open())
        return false;
    for (const auto &s : m_sensor)
    {
        out << s->getType() << " " << s->getId() << " "
            << s->getName() << " " << s->getValue() << "\n";
    }
    return true;
}