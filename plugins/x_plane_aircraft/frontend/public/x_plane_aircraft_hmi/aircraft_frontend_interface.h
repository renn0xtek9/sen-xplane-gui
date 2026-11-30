#pragma once

#include <QObject>
#include <QTime>

class AircraftFrontendInterface : public QObject {
  Q_OBJECT

public:
  explicit AircraftFrontendInterface(QObject* parent = nullptr) : QObject(parent) {}
  ~AircraftFrontendInterface() override = default;

  virtual void setAltitude(const double& altitude, QTime timeStamp = QTime::currentTime()) = 0;
  virtual void setSpeed(const double& speed) = 0;

signals:
  void increaseAltitudeRequested();
};
