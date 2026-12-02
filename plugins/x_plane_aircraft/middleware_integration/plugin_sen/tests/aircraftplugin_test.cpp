#include <QPluginLoader>
#include <QString>
#include <QStringLiteral>
#include <QTest>
#include <QtCore/QtEnvironmentVariables>
#include <QtCore/qtmetamacros.h>
#include <QtTest/qtestcase.h>

#include <memory>

#include <hmi/plugin_sen.h>
#include <hmi/plugin_test_dummies.h>

#include "dummy.h"

class AircraftPluginTest : public QObject {
  Q_OBJECT

protected:
  QPluginLoader loader_;
  hmi::PluginSen* unit_{nullptr};
  hmi::DummyPluginManager manager_;
  // NOLINTNEXTLINE(readability-redundant-access-specifiers)
private slots:

  // NOLINTNEXTLINE(readability-convert-member-functions-to-static,readability-function-size,readability-function-cognitive-complexity)
  void init() {
    const QString pluginPath = qEnvironmentVariable("X_PLANE_AIRCRAFT_PLUGIN");
    QVERIFY2(!pluginPath.isEmpty(), "Expected X_PLANE_AIRCRAFT_PLUGIN to be set");

    loader_.setFileName(pluginPath);
    QObject* instance = loader_.instance();
    QVERIFY2(instance != nullptr, qPrintable(loader_.errorString()));

    unit_ = qobject_cast<hmi::PluginSen*>(instance);
    QVERIFY(unit_ != nullptr);
  }

  void cleanup() {
    unit_ = nullptr;
    if (loader_.isLoaded()) {
      QVERIFY(loader_.unload());
    }
  }

  // NOLINTNEXTLINE(readability-convert-member-functions-to-static,readability-function-size,readability-function-cognitive-complexity)
  void initializationTest() {
    QVERIFY(unit_ != nullptr);
    QCOMPARE(unit_->id(), QStringLiteral("x_plane_aircraft"));
    QVERIFY(unit_->description() != "");
    QCOMPARE(unit_->views().size(), 2);
    QCOMPARE(unit_->views().at(0U).id, "aircraft");

    // TODO refactor this test by checking that the return qml file actually exists.
    QCOMPARE(unit_->views().at(0U).source, {"qrc:/aircraft/AircraftPanel.qml"});

    QVERIFY(unit_->views().at(0U).title != "");

    QCOMPARE(unit_->views().at(1U).id, "aircraftGraph");

    // TODO refactor this test by checking that the return qml file actually exists.
    QCOMPARE(unit_->views().at(1U).source, {"qrc:/aircraft/AltitudeGraph.qml"});

    QVERIFY(unit_->views().at(1U).title != "");
  }

  // NOLINTNEXTLINE(readability-convert-member-functions-to-static,readability-function-size)
  void instantiateViewTestInvalidView() {
    auto* invalidView = unit_->instantiateView("non existing view", manager_);
    QCOMPARE(invalidView, nullptr);
  }

  // NOLINTNEXTLINE(readability-convert-member-functions-to-static,readability-function-size)
  void aircraftViewInstantiateViewTest() {
    auto* object = unit_->instantiateView("aircraft", manager_);
    auto senComponent = unit_->getSenComponent();
    QVERIFY(object != nullptr);
    QVERIFY(senComponent != nullptr);
  }

  // NOLINTNEXTLINE(readability-convert-member-functions-to-static,readability-function-size,readability-function-cognitive-complexity)
  void aircraftViewConnectionAreCorrectTest() {
    // When a unit is set with custom frontend and sen component factory
    unit_->setFrontendFactory(aircraftFrontendDummyFactory);
    unit_->setSenComponentFactory(senComponentFactory);

    auto* object = unit_->instantiateView("aircraft", manager_);
    QVERIFY(object != nullptr);
    auto* dummyFrontend = dynamic_cast<AircraftFrontendDummy*>(object);
    QVERIFY(dummyFrontend != nullptr);

    auto senComponent = unit_->getSenComponent();
    QVERIFY(senComponent != nullptr);

    auto stubComponent = std::dynamic_pointer_cast<XplaneAircraftHmiSenComponentStub>(senComponent);

    QCOMPARE(stubComponent->aircraftFrontends().size(), 1U);

    QCOMPARE(stubComponent->increaseAltitudeCallCounter, 0);

    dummyFrontend->increaseAltitudeRequested();
    QTRY_COMPARE(stubComponent->increaseAltitudeCallCounter, 1);

    stubComponent->setFakeDate(1234, 456);
    stubComponent->triggerUpdateUI();
    QTRY_COMPARE(dummyFrontend->altitude_, 1234);
    QTRY_COMPARE(dummyFrontend->speed_, 456);
  }
};

#include "aircraftplugin_test.moc"

QTEST_GUILESS_MAIN(AircraftPluginTest)
