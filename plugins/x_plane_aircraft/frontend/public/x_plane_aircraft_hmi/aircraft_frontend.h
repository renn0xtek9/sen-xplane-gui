#pragma once

#include <QElapsedTimer>
#include <QObject>
#include <QPair>
#include <QTime>
#include <QTimer>
#include <QVariantList>
#include <QVector>
#include <QtCore/qtmetamacros.h>
#include <QtQml/qqmlregistration.h>

#include <x_plane_aircraft_hmi/aircraft_frontend_interface.h>

namespace hmi {
class PluginManagerInterface;
}

class AircraftFrontend : public AircraftFrontendInterface {
  Q_OBJECT
  QML_ELEMENT
  Q_PROPERTY(double altitude READ altitude WRITE setAltitude NOTIFY telemetryChanged)
  Q_PROPERTY(double speed READ speed WRITE setSpeed NOTIFY telemetryChanged)
  Q_PROPERTY(QVariantList altitudeHistory READ altitudes NOTIFY altitudeTableChanged)

public:
  explicit AircraftFrontend(QObject* parent = nullptr, hmi::PluginManagerInterface* pluginManager = nullptr);

  void setAltitude(const double&, QTime timeStamp = QTime::currentTime()) override;
  void setSpeed(const double&) override;

  Q_INVOKABLE void increaseAltitude();
  Q_INVOKABLE void openGraphView();

  [[nodiscard]] double altitude() const;
  [[nodiscard]] double speed() const;

  Q_INVOKABLE [[nodiscard]] QVariantList altitudes() const;

signals:
  void telemetryChanged();
  void altitudeTableChanged();

private:
  hmi::PluginManagerInterface* pluginManager_;
  QTimer timer_;
  double altitude_{};
  double speed_{};
  QVector<QPair<QTime, double>> altitudes_;
};
