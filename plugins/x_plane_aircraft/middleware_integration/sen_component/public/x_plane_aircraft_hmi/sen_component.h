#pragma once
#include <sen/core/obj/connection_guard.h>
#include <sen/core/obj/subscription.h>
#include <sen/kernel/component.h>
#include <sen/kernel/component_api.h>
#include <sen/kernel/kernel.h>

#include <stl/x_plane_aircraft_hmi/config.stl.h>
#include <stl/x_plane_node/x_plane_node.stl.h>

#include <x_plane_aircraft_hmi/aircraft_frontend_interface.h>

namespace sen::impl {
class WorkQueue;
}

class XplaneAircraftHmiSenComponentInterface {
public:
  virtual ~XplaneAircraftHmiSenComponentInterface() = default;
  virtual void addAircraftFrontend(AircraftFrontendInterface* aircraftFrontend) = 0;
  virtual void increaseAltitude() = 0;

private:
  virtual void updateUIWithNewValues() = 0;
};

class SEN_EXPORT XplaneAircraftHmiSenComponent : private XplaneAircraftHmiSenComponentInterface,
                                                 public sen::kernel::Component {
public:
  XplaneAircraftHmiSenComponent() = default;
  ~XplaneAircraftHmiSenComponent() override = default;

  void addAircraftFrontend(AircraftFrontendInterface* aircraftFrontend) override;
  void increaseAltitude() override;

  sen::kernel::FuncResult load([[maybe_unused]] sen::kernel::LoadApi&& api) override;

  sen::kernel::PassResult init([[maybe_unused]] sen::kernel::InitApi&& /*api*/) override;

  sen::kernel::FuncResult run([[maybe_unused]] sen::kernel::RunApi& api) override;

  sen::kernel::FuncResult unload([[maybe_unused]] sen::kernel::UnloadApi&& /*api*/) override;

protected:
  x_plane_aircraft_hmi::Configuration config_;
  std::vector<AircraftFrontendInterface*> aircraft_frontends_;
  std::shared_ptr<sen::Subscription<x_plane_node::XPlaneNodeInterface>> x_plane_subscription_;
  std::vector<sen::ConnectionGuard> pose_callbacks_;
  std::vector<x_plane_node::XPlaneNodeInterface*> x_plane_nodes_;
  sen::impl::WorkQueue* work_queue_{nullptr};

  void updateUIWithNewValues() override;

  double altitude_{1000.0};
  double speed_{200.0};
};
