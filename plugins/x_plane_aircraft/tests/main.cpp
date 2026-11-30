#include <QObject>
#include <QTest>
#include <QTime>
#include <QtCore/qtmetamacros.h>
#include <QtTest/qtestcase.h>

#include <chrono>
#include <memory>
#include <utility>

#include <sen/core/obj/object_source.h>
#include <sen/kernel/component.h>
#include <sen/kernel/component_api.h>
#include <sen/kernel/kernel_config.h>
#include <sen/kernel/test_kernel.h>

#include "stub.h"
#include <x_plane_aircraft_hmi/aircraft_frontend_interface.h>
#include <x_plane_aircraft_hmi/sen_component.h>

class AircraftFrontendRecordingDummy : public AircraftFrontendInterface {
public:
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

class XPlaneAircraftHmiSenComponentTest : public QObject {
  Q_OBJECT

private slots:
  // NOLINTNEXTLINE(readability-convert-member-functions-to-static,readability-function-size,readability-function-cognitive-complexity)
  void retrievesPublishedXPlaneNodePoseTest() {
    auto node = std::make_shared<XplaneNodeStub>("test_node", sen::VarMap{});

    sen::kernel::TestComponent publisher;
    std::shared_ptr<sen::ObjectSource> source;
    bool nodePublished = false;

    // NOLINTNEXTLINE(cppcoreguidelines-rvalue-reference-param-not-moved): Required non-movable Sen lifecycle API.
    publisher.onInit([&](sen::kernel::InitApi&& api) -> sen::kernel::PassResult {
      source = api.getSource("x_plane.aircraft");
      nodePublished = source->add(node);
      return sen::kernel::done();
    });

    // NOLINTNEXTLINE(cppcoreguidelines-rvalue-reference-param-not-moved): Required non-movable Sen lifecycle API.
    publisher.onRun([&](sen::kernel::RunApi& api) {
      return api.execLoop(std::chrono::seconds(1), [&]() {
        auto pose = node->getPose();
        pose.elevationAboveMsl = 4321.0F;
        pose.groundSpeed = 123.0F;
        node->setNextPose(pose);
      });
    });

    XplaneAircraftHmiSenComponent component;
    AircraftFrontendRecordingDummy frontend;

    sen::kernel::KernelConfig config;

    sen::kernel::KernelConfig::ComponentToLoad publisherToLoad;
    publisherToLoad.component.instance = &publisher;
    publisherToLoad.component.info.name = "publisher";
    publisherToLoad.config.group = 1;
    config.addToLoad(std::move(publisherToLoad));

    sen::kernel::KernelConfig::ComponentToLoad componentToLoad;
    componentToLoad.component.instance = &component;
    componentToLoad.component.info.name = "aircraft_hmi";
    componentToLoad.config.group = 1;
    config.addToLoad(std::move(componentToLoad));

    component.addAircraftFrontend(&frontend);
    {
      sen::kernel::TestKernel kernel(std::move(config));
      QVERIFY(nodePublished);

      kernel.step();
      QCOMPARE(node->getPose().elevationAboveMsl, 4321.0F);
      QCOMPARE(node->getPose().groundSpeed, 123.0F);

      kernel.step();

      QTRY_COMPARE(frontend.altitude_, 4321.0);
      QTRY_COMPARE(frontend.speed_, 123.0);

      QCOMPARE(node->increase_altitude_call_counter, 0);
      component.increaseAltitude();
      kernel.step();
      kernel.step();
      QCOMPARE(node->increase_altitude_call_counter, 1);
    }

    source.reset();
  }

  // NOLINTNEXTLINE(readability-convert-member-functions-to-static,readability-function-size,readability-function-cognitive-complexity)
  void callingFunctinoWhenComponentNotInitializeTest() {
    XplaneAircraftHmiSenComponent component;
    component.increaseAltitude();
  }
};

#include "main.moc"

QTEST_MAIN(XPlaneAircraftHmiSenComponentTest)
