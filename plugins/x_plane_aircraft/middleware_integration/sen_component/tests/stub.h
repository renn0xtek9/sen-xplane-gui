#pragma once
#include <stl/x_plane_node/x_plane_node.stl.h>

#include <x_plane_node.h>

class XplaneNodeStub : public x_plane_node::XPlaneNodeImpl {
public:
  XplaneNodeStub(const std::string& name, const sen::VarMap& args) : x_plane_node::XPlaneNodeImpl(name, args) {}
  ~XplaneNodeStub() override = default;
  int increase_altitude_call_counter{};

protected:
  void increaseAltituteImpl() override {
    increase_altitude_call_counter++;
  }
};
