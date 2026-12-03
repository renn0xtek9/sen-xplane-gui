#pragma once
#include <memory>
#include <utility>

#include <hmi/plugin_factory_interface.h>
#include <hmi/plugin_instance_provider_interface.h>
#include <hmi/plugin_interface.h>
#include <hmi/plugin_manager_interface.h>

#include "dummy_frontend.h"

class PluginNoViewNoFrontend : public hmi::Plugin {
public:
  [[nodiscard]] QString id() const final {
    return "PluginNoViewNoFrontend";
  }
  [[nodiscard]] QString name() const final {
    return "PluginNoViewNoFrontend";
  }
  [[nodiscard]] QString description() const final {
    return "A Plugin with no view and no frontend";
  }
  [[nodiscard]] QList<hmi::PluginView> views() const final {
    return {};
  }
  [[nodiscard]] QObject* instantiateView(const QString viewId, hmi::PluginManagerInterface& pluginManager) final {
    std::ignore = viewId;
    std::ignore = pluginManager;
    return nullptr;
  }
};

class PluginFactoryNoViewNoFrontend : public hmi::PluginFactory {
public:
  ~PluginFactoryNoViewNoFrontend() override = default;
  std::shared_ptr<hmi::Plugin> createPlugin(QObject* instance) const final {
    std::ignore = instance;
    return std::make_shared<PluginNoViewNoFrontend>();
  }
  [[nodiscard]] QString pluginType() const final {
    return {"PluginNoViewNoFrontend"};
  }
};

class DummyInstanceProvider : public hmi::PluginInstanceProviderInterface {
public:
  ~DummyInstanceProvider() override = default;
  [[nodiscard]] QVector<QObject*> getPluginInstances() final {
    return {};
  }
};

class PluginWithSingleView : public QObject, public hmi::Plugin {
  Q_OBJECT
public:
  explicit PluginWithSingleView(QObject* parent = nullptr) {
    std::ignore = parent;
  }
  ~PluginWithSingleView() override = default;

  [[nodiscard]] QString id() const final {
    return "PluginWithSingleView";
  }
  [[nodiscard]] QString name() const final {
    return "PluginWithSingleView";
  }
  [[nodiscard]] QString description() const final {
    return "A Plugin with no view and no frontend";
  }
  [[nodiscard]] QList<hmi::PluginView> views() const final {
    hmi::PluginView myview;
    myview.id = "Some view";
    myview.title = "Some view title";
    myview.source = QUrl("/some/source");
    return {myview};
  }
  QObject* instantiateView(const QString viewId, hmi::PluginManagerInterface& pluginManager) final {
    std::ignore = viewId;
    auto* parent = dynamic_cast<QObject*>(&pluginManager);
    return new DummyFrontend(parent);
  }
};

class PluginFactorySingleView : public hmi::PluginFactory {
public:
  ~PluginFactorySingleView() override = default;
  std::shared_ptr<hmi::Plugin> createPlugin(QObject* instance) const final {
    auto* plugin = qobject_cast<PluginWithSingleView*>(instance);
    return std::shared_ptr<PluginWithSingleView>(plugin);
  }
  [[nodiscard]] QString pluginType() const final {
    return {"PluginWithSingleView"};
  }
};

class PluginSingleViewInstanceProvider : public hmi::PluginInstanceProviderInterface {
public:
  ~PluginSingleViewInstanceProvider() override = default;
  [[nodiscard]] QVector<QObject*> getPluginInstances() final {
    return {new PluginWithSingleView(nullptr)};
  }
};

class PluginFactoryCreatingNullptr : public hmi::PluginFactory {
public:
  ~PluginFactoryCreatingNullptr() override = default;
  std::shared_ptr<hmi::Plugin> createPlugin(QObject* instance) const final {
    return std::shared_ptr<PluginWithSingleView>(nullptr);
  }
  [[nodiscard]] QString pluginType() const final {
    return {"PluginFactoryCreatingNullptr"};
  }
};

class PluginWithSingleViewInstantiatingNullptr : public QObject, public hmi::Plugin {
  Q_OBJECT
public:
  explicit PluginWithSingleViewInstantiatingNullptr(QObject* parent = nullptr) {
    std::ignore = parent;
  }
  ~PluginWithSingleViewInstantiatingNullptr() override = default;

  [[nodiscard]] QString id() const final {
    return "PluginWithSingleViewInstantiatingNullptr";
  }
  [[nodiscard]] QString name() const final {
    return "PluginWithSingleViewInstantiatingNullptr";
  }
  [[nodiscard]] QString description() const final {
    return "A Plugin declaring view and frontend but instantiating nullptr";
  }
  [[nodiscard]] QList<hmi::PluginView> views() const final {
    hmi::PluginView myview;
    myview.id = "Some view";
    myview.title = "Some view title";
    myview.source = QUrl("/some/source");
    return {myview};
  }
  QObject* instantiateView(const QString viewId, hmi::PluginManagerInterface& pluginManager) final {
    return nullptr;
  }
};

class PluginFactorySingleViewInstantiatingNullptr : public hmi::PluginFactory {
public:
  ~PluginFactorySingleViewInstantiatingNullptr() override = default;
  std::shared_ptr<hmi::Plugin> createPlugin(QObject* instance) const final {
    // auto* plugin = qobject_cast<PluginWithSingleViewInstantiatingNullptr*>(instance);
    return std::shared_ptr<PluginWithSingleViewInstantiatingNullptr>(nullptr);
  }
  [[nodiscard]] QString pluginType() const final {
    return {"PluginFactorySingleViewInstantiatingNullptr"};
  }
};

class PluginWithSingleViewInstantiatingNullptrInstanceProvider : public hmi::PluginInstanceProviderInterface {
public:
  ~PluginWithSingleViewInstantiatingNullptrInstanceProvider() override = default;
  [[nodiscard]] QVector<QObject*> getPluginInstances() final {
    return {new PluginWithSingleViewInstantiatingNullptr(nullptr)};
  }
};
