#include <QDebug>
#include <QList>
#include <QObject>
#include <QString>
#include <QUrl>
#include <QtCore/qnamespace.h>
#include <QtLogging>

#include <algorithm>
#include <functional>
#include <memory>

#include <sen/kernel/component.h>

#include <hmi/plugin_interface.h>
#include <hmi/plugin_manager_interface.h>

#include <x_plane_aircraft_hmi/aircraft_frontend.h>
#include <x_plane_aircraft_hmi/aircraft_frontend_interface.h>
#include <x_plane_aircraft_hmi/aircraftplugin.h>
#include <x_plane_aircraft_hmi/sen_component.h>

AircraftPlugin::~AircraftPlugin() {
  qCritical() << "Aircraft Plugin destroyed";
  delete aircraft_frontend_;
}

QString AircraftPlugin::id() const {
  return "x_plane_aircraft";
}

QString AircraftPlugin::name() const {
  return "X-Plane aircraft";
}

QString AircraftPlugin::description() const {
  return "Simulated aircraft telemetry.";
}

QList<hmi::PluginView> AircraftPlugin::views() const {
  return {{.id = QStringLiteral("aircraft"),
           .title = QStringLiteral("Aircraft"),
           .source = QUrl(QStringLiteral("qrc:/aircraft/AircraftPanel.qml"))},
          {.id = QStringLiteral("aircraftGraph"),
           .title = QStringLiteral("Altitude Graph"),
           .source = QUrl(QStringLiteral("qrc:/aircraft/AltitudeGraph.qml"))}};
}

QObject* AircraftPlugin::instantiateView(const QString viewId, hmi::PluginManagerInterface& pluginManager) {
  if (!std::ranges::any_of(views(), [&viewId](const auto& viewIt) { return viewIt.id == viewId; })) {
    return nullptr;
  }
  createSenComponentIfUnitialized();

  auto* parent = dynamic_cast<QObject*>(&pluginManager);
  aircraft_frontend_ = dynamic_cast<AircraftFrontendInterface*>(frontend_factory_(parent, &pluginManager));
  if (aircraft_frontend_ == nullptr) {
    qCritical() << "Could not create aircraft frontend";
    return nullptr;
  }
  sen_component_->addAircraftFrontend(aircraft_frontend_);
  QObject::connect(
      aircraft_frontend_, &AircraftFrontendInterface::increaseAltitudeRequested, aircraft_frontend_,
      [senComponent = sen_component_]() { senComponent->increaseAltitude(); }, Qt::QueuedConnection);
  return aircraft_frontend_;
}

std::shared_ptr<sen::kernel::Component> AircraftPlugin::getSenComponent() {
  createSenComponentIfUnitialized();
  return sen_component_;
}

void AircraftPlugin::createSenComponentIfUnitialized() {
  if (sen_component_ == nullptr) {
    auto* senComponentPtr = sen_component_factory_();
    sen_component_ =
        std::shared_ptr<XplaneAircraftHmiSenComponent>(dynamic_cast<XplaneAircraftHmiSenComponent*>(senComponentPtr));
    if (!sen_component_) {
      qCritical() << "Could not create sen component";
      return;
    }
  } else {
    qInfo() << "Sen component already initialized for plugin: " << name();
  }
}

void AircraftPlugin::setFrontendFactory(
    std::function<QObject*(QObject*, hmi::PluginManagerInterface*)> frontendFactory) {
  frontend_factory_ = frontendFactory;
}

void AircraftPlugin::setSenComponentFactory(std::function<sen::kernel::Component*(void)> senComponentFactory) {
  sen_component_factory_ = senComponentFactory;
}
