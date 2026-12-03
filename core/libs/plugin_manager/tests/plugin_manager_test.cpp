#include <QObject>
#include <QUrl>
#include <Qt>

#include <memory>
#include <vector>

#include <hmi/plugin_factory_interface.h>
#include <hmi/pluginmanager.h>

#include "dummy_plugins.h"
#include <gtest/gtest.h>
using namespace testing;

TEST(PluginManager, InitializedWithNonExistingPath) {
  std::vector<std::shared_ptr<hmi::PluginFactory>> factories{};

  const hmi::PluginManager unit(std::make_unique<DummyInstanceProvider>(), factories, nullptr);
}

TEST(PluginManager, PluginNoViewNoFrontend) {
  auto factory = std::make_shared<PluginFactoryNoViewNoFrontend>();

  std::vector<std::shared_ptr<hmi::PluginFactory>> factories{factory};

  hmi::PluginManager unit(std::make_unique<DummyInstanceProvider>(), factories, nullptr);
  EXPECT_EQ(unit.getPlugins().size(), 0U);
  EXPECT_EQ(unit.availableViews().size(), 0U);
  EXPECT_EQ(unit.instantiatedViews().size(), 0U);
  EXPECT_FALSE(unit.hasPlugin("PluginNoViewNoFrontend"));
}

TEST(PluginManager, PluginWithSingleView) {
  auto factory = std::make_shared<PluginFactorySingleView>();

  std::vector<std::shared_ptr<hmi::PluginFactory>> factories{factory};

  hmi::PluginManager unit(std::make_unique<PluginSingleViewInstanceProvider>(), factories, nullptr);
  EXPECT_EQ(unit.getPlugins().size(), 1U);
  EXPECT_TRUE(unit.hasPlugin("PluginWithSingleView"));
  EXPECT_EQ(unit.availableViews().size(), 1U);
  EXPECT_EQ(unit.instantiatedViews().size(), 0U) << "Plugin manager shall not instantiate views by default";

  unit.instantiateView("PluginWithSingleView", "Some view");
  ASSERT_EQ(unit.instantiatedViews().size(), 1U);
  const auto instantiatedView = unit.instantiatedViews().first().toMap();
  EXPECT_EQ(instantiatedView.value("viewSource").toUrl(), QUrl("/some/source"));
  EXPECT_NE(instantiatedView.value("viewControl").value<QObject*>(), nullptr);

  unit.instantiateView("PluginWithSingleView", "Unknown view");
  unit.instantiateView("Unknown plugin", "Some view");
  EXPECT_EQ(unit.instantiatedViews().size(), 1);
}

TEST(PluginManager, PluginThatReturns) {
  auto factory = std::make_shared<PluginFactoryCreatingNullptr>();

  std::vector<std::shared_ptr<hmi::PluginFactory>> factories{factory};

  hmi::PluginManager unit(std::make_unique<PluginSingleViewInstanceProvider>(), factories, nullptr);
  unit.addFactory(factory);

  EXPECT_EQ(unit.getPlugins().size(), 0U);
}

TEST(PluginManager, PluginFactorySingleViewInstantiatingNullptr) {
  auto factory = std::make_shared<PluginFactorySingleViewInstantiatingNullptr>();

  std::vector<std::shared_ptr<hmi::PluginFactory>> factories{factory};

  hmi::PluginManager unit(std::make_unique<PluginWithSingleViewInstantiatingNullptrInstanceProvider>(), factories,
                          nullptr);
  unit.addFactory(factory);
  EXPECT_NO_THROW(unit.instantiateView("PluginWithSingleViewInstantiatingNullptr", "Some view"));
}
