#include <QObject>
#include <QString>
#include <QUrl>
#include <Qt>

#include <hmi/plugin_instance_provider.h>

#include "test_data.h"
#include <gtest/gtest.h>

using namespace testing;

TEST(PluginInstanceProvider, initializationWithNonExistingDirectory) {
  hmi::PluginInstanceProvider unit("/non/existing/directory");
  EXPECT_EQ(unit.getPluginInstances().size(), 0);
}

TEST(PluginInstanceProvider, initializationWithCurrentBinaryDir) {
  hmi::PluginInstanceProvider unit(QString::fromStdString(unit_test::gBinaryDir));
  EXPECT_EQ(unit.getPluginInstances().size(), 0);
}
