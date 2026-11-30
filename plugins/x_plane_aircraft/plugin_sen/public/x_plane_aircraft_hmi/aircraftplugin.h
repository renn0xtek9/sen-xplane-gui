#pragma once

#include <QObject>

#include <hmi/plugin_sen.h>

#include <x_plane_aircraft_hmi/aircraft_frontend_interface.h>
#include <x_plane_aircraft_hmi/sen_component.h>

class AircraftPlugin final : public QObject, public hmi::PluginSen {
  Q_OBJECT
  Q_PLUGIN_METADATA(IID PLUGIN_SEN_IID)
  Q_INTERFACES(hmi::PluginSen)

public:
  AircraftPlugin() = default;
  ~AircraftPlugin() override;
  [[nodiscard]] QString id() const override;
  [[nodiscard]] QString name() const override;
  [[nodiscard]] QString description() const override;
  [[nodiscard]] QList<hmi::PluginView> views() const override;
  [[nodiscard]] QObject* instantiateView(QString viewId, hmi::PluginManagerInterface& pluginManager) override;
  [[nodiscard]] std::shared_ptr<sen::kernel::Component> getSenComponent() override;

private:
  void createSenComponentIfUnitialized();

  AircraftFrontendInterface* aircraft_frontend_{};
  std::shared_ptr<XplaneAircraftHmiSenComponent> m_sen_component;
};
