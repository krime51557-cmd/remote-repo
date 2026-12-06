#pragma once
#include <iostream>
#include <string>

class Sensor
{
protected:
    int m_id;
    std::string m_name;
    float m_value;

public:
    Sensor(int id, const std::string &name, float val);
    virtual ~Sensor() = default;
    int getId() const;
    std::string getName() const;
    float getValue() const;
    void setValue(float val);
    virtual std::string getType() const = 0;
    virtual bool isAlarm() const = 0;
    virtual void showDetail() const = 0;
};

class TempSensor : public Sensor
{
public:
    TempSensor(int id, const std::string &name, float val);
    ~TempSensor();
    bool isAlarm() const override;
    void showDetail() const override;
    std::string getType() const override;
};

class PressureSensor : public Sensor
{
public:
    PressureSensor(int id, const std::string &name, float val);
    ~PressureSensor();
    bool isAlarm() const override;
    void showDetail() const override;
    std::string getType() const override;
};