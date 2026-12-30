#pragma once

// TODO: move out into graphics folder

#include "../../core.h"
#include "../../engine.h"

namespace Vivium {
// TODO: want to integrate host visible, coherent, and device local memory
//		however some systems might not have this available, so needs to account
// for that
// TODO: eventually want to make DYNAMIC_UNIFORM not coherent
// TODO: in some cases, SSBOs might want device-local memory + staging, have to
// leave this to the user to decide, also need to confirm we don't always assume
// SSBOs to be STAGING
enum class MemoryType {
  STAGING = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
      VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
  DEVICE = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
  UNIFORM = STAGING,
  DYNAMIC_UNIFORM = STAGING
};

enum class MemoryUsage : uint8_t { STAGING, READ_BACK, DEVICE, __COUNT };

bool isMappable(MemoryType type);
uint32_t findMemoryType(Engine& engine, uint32_t typeFilter,
                        VkMemoryPropertyFlags memoryProperties);
}  // namespace Vivium
