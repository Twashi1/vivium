#include "dyn_resource_manager.h"

namespace Vivium {
namespace {
DeviceMemoryHandle allocateDeviceMemory(DynamicResourceManager& manager,
                                        Engine& engine, uint32_t memoryTypeBits,
                                        MemoryType memoryType, uint64_t size) {
  DeviceMemoryHandle deviceMemoryHandle;
  deviceMemoryHandle.memory = VK_NULL_HANDLE;
  deviceMemoryHandle.mapping = nullptr;

  VkMemoryAllocateInfo memoryAllocationInfo{};
  memoryAllocationInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
  memoryAllocationInfo.allocationSize = size;
  memoryAllocationInfo.memoryTypeIndex = findMemoryType(
      engine, memoryTypeBits, static_cast<VkMemoryPropertyFlags>(memoryType));

  // TODO: this used to have some debug information attached
  //  but VK_CHECK doesn't take variadic arguments for printing
  VIVIUM_VK_CHECK(vkAllocateMemory(engine.device, &memoryAllocationInfo,
                                   nullptr, &deviceMemoryHandle.memory),
                  "Failed to allocate Vulkan memory");

  if (isMappable(memoryType)) {
    VIVIUM_VK_CHECK(vkMapMemory(engine.device, deviceMemoryHandle.memory, 0,
                                size, static_cast<VkMemoryMapFlags>(NULL),
                                &deviceMemoryHandle.mapping),
                    "Failed to map memory");
  }

  return deviceMemoryHandle;
}

ResourceMemoryHandle createTransientMemory(DynamicResourceManager& manager,
                                           Engine& engine, MemoryUsage usage) {
  ResourceMemoryHandle handle;
  // uint32_t memoryTypeBits = findMemoryType(engine, 0,
  // getMemoryProperties(usage)); handle.memory = allocateDeviceMemory(manager,
  // engine, usage);
  return handle;
}
void freeTransientMemory(DynamicResourceManager& manager, Engine& engine,
                         ResourceMemoryHandle& handle);
DynamicResourceManager createDynamicResourceManager(Engine& engine);
void freeDynamicResourceManager(DynamicResourceManager& manager,
                                Engine& engine);
}  // namespace
}  // namespace Vivium
