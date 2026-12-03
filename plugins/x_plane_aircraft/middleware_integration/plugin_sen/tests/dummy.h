#pragma once
#include <QObject>
#include <QTime>

#include <utility>

#include <sen/kernel/component.h>

#include <hmi/plugin_manager_interface.h>

#include <x_plane_aircraft_hmi/aircraft_frontend_interface.h>
#include <x_plane_aircraft_hmi/sen_component.h>

class AircraftFrontendDummy : public AircraftFrontendInterface {
public:
  explicit AircraftFrontendDummy(QObject* parent = nullptr) : AircraftFrontendInterface(parent) {}
  void setAltitude(const double& altitude, QTime timeStamp = QTime::currentTime()) override {
    std::ignore = timeStamp;
    altitude_ = altitude;
  }
  void setSpeed(const double& speed) override {
    speed_ = speed;
  }

  double altitude_{};
  double speed_{};
};

inline QObject* aircraftFrontendDummyFactory(QObject* parent, hmi::PluginManagerInterface* manager) {
  std::ignore = manager;
  return new AircraftFrontendDummy(parent);
}

class XplaneAircraftHmiSenComponentStub : public XplaneAircraftHmiSenComponent {
public:
  XplaneAircraftHmiSenComponentStub() = default;
  ~XplaneAircraftHmiSenComponentStub() override = default;

  // Additional Stub method
  void increaseAltitude() override {
    increaseAltitudeCallCounter++;
  }

  std::vector<AircraftFrontendInterface*> aircraftFrontends() {
    return aircraft_frontends_;
  }

  int increaseAltitudeCallCounter{};

  void triggerUpdateUI() {
    updateUIWithNewValues();
  }

  void setFakeDate(const double altitude, const double speed) {
    altitude_ = altitude;
    speed_ = speed;
  }
};

inline sen::kernel::Component* senComponentFactory() {
  return new XplaneAircraftHmiSenComponentStub;
}
