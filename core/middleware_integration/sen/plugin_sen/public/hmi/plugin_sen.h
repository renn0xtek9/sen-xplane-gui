#pragma once
#include <memory>

#include <sen/kernel/component.h>

#include <hmi/plugin_interface.h>

namespace hmi {

class PluginSen : public Plugin {
public:
  ~PluginSen() override = default;

  [[nodiscard]] virtual std::shared_ptr<sen::kernel::Component> getSenComponent() = 0;
};
} // namespace hmi
#define PLUGIN_SEN_IID "org.senxplane.hmi.PluginSen/2.0"
Q_DECLARE_INTERFACE(hmi::PluginSen, PLUGIN_SEN_IID)
