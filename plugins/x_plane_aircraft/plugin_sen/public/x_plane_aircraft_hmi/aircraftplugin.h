#pragma once

#include <QObject>

#include <functional>

#include <hmi/plugin_sen.h>

#include <x_plane_aircraft_hmi/aircraft_frontend.h>
#include <x_plane_aircraft_hmi/sen_component.h>

class AircraftPlugin final : public QObject, public hmi::PluginSen {
  Q_OBJECT
  Q_PLUGIN_METADATA(IID PLUGIN_SEN_IID)
  Q_INTERFACES(hmi::PluginSen)

public:
  explicit AircraftPlugin(
      std::function<QObject*(QObject*, hmi::PluginManagerInterface*)> frontendFactory =
          [](QObject* parent, hmi::PluginManagerInterface* pluginManager) {
            return new AircraftFrontend(parent, pluginManager);
          },
      std::function<sen::kernel::Component*(void)> senComponentFactory =
          []() { return new XplaneAircraftHmiSenComponent; })
      : frontend_factory_{std::move(frontendFactory)}, sen_component_factory_{std::move(senComponentFactory)} {}
  ~AircraftPlugin() override;
  [[nodiscard]] QString id() const override;
  [[nodiscard]] QString name() const override;
  [[nodiscard]] QString description() const override;
  [[nodiscard]] QList<hmi::PluginView> views() const override;
  [[nodiscard]] QObject* instantiateView(QString viewId, hmi::PluginManagerInterface& pluginManager) override;
  [[nodiscard]] std::shared_ptr<sen::kernel::Component> getSenComponent() override;
  void setFrontendFactory(std::function<QObject*(QObject*, hmi::PluginManagerInterface*)> frontendFactory) override;
  void setSenComponentFactory(std::function<sen::kernel::Component*(void)> senComponentFactory) override;

private:
  void createSenComponentIfUnitialized();

  std::function<QObject*(QObject*, hmi::PluginManagerInterface*)> frontend_factory_;
  std::function<sen::kernel::Component*(void)> sen_component_factory_;

  AircraftFrontendInterface* aircraft_frontend_{};
  std::shared_ptr<XplaneAircraftHmiSenComponent> sen_component_;
};
