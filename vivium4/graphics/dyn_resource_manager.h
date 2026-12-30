#pragma once

#include "commands.h"
#include "primitives/buffer.h"
#include "primitives/descriptor_layout.h"
#include "primitives/descriptor_set.h"
#include "primitives/memory_type.h"
#include "primitives/pipeline.h"
#include "primitives/texture.h"
#include "resource_manager.h"

// We could provide three mechanisms
// 1. long term memory that just uses linear allocators, only gets freed at
// program end
// 2. any-length transient allocations, uses some optimised free-list/group
// allocator
// 3. any-length transient allocations, but grouped into arenas, user maintains
// some Memory object, which allows us to group the allocations, and free them
// all together
// - benefits in easier re-use, less fragmentation

namespace Vivium {
struct DeviceMemoryHandle {
  VkDeviceMemory memory;
  void* mapping;

  uint32_t capacity;
  uint32_t offset;
};

struct ResourceMemoryHandle {
  DeviceMemoryHandle memory;
  uint32_t dynIndex;
};

struct DynamicResourceManager {
  std::array<std::vector<DeviceMemoryHandle>,
             static_cast<std::size_t>(MemoryUsage::__COUNT)>
      deviceMemoryHandles;
  std::vector<ResourceMemoryHandle> transientBlocks;
  std::vector<ResourceMemoryHandle> freeTransientBlocks;
  std::vector<VkDescriptorPool> descriptorPools;
};

ResourceMemoryHandle createTransientMemory(DynamicResourceManager& manager,
                                           Engine& engine, MemoryUsage usage);
void freeTransientMemory(DynamicResourceManager& manager, Engine& engine,
                         ResourceMemoryHandle& handle);
DynamicResourceManager createDynamicResourceManager(Engine& engine);
void freeDynamicResourceManager(DynamicResourceManager& manager,
                                Engine& engine);
}  // namespace Vivium
