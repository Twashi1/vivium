#pragma once

#include "../vivium4/vivium4.h"

using namespace Vivium;

namespace TDGame {
constexpr uint32_t MAX_GRID_SIZE = 32;
constexpr uint32_t MAX_SPRITES = MAX_GRID_SIZE * MAX_GRID_SIZE + 1000;

enum class RenderGridType : uint32_t {
  AIR,
  BALL,
  GRASS,
  PATH_HORIZONTAL,
  PATH_CORNER,
  PATH_TEE,
  PATH_INTERSECTION,
  START_SQUARE,
  END_SQUARE,
  TMP,
  BULLET,
  RED_ARROW,
  SLOT,
  TURRET_1,
  TURRET_2,
  TURRET_3
};

struct SpriteAtlasRenderables {
  RenderGridType type;
  F32x2 position;
  float rotation;
  float opacity;
};

enum class GridType : uint32_t {
  AIR,
  GRASS,
  DIRT_PATH,
  TURRET,
  START,
  END,
  __LAST
};

enum class PathDirection : uint32_t {
  NONE = 0x0,
  RIGHT = 0x1,
  LEFT = 0x2,
  UP = 0x4,
  DOWN = 0x8
};
struct State;

struct Stage {
  std::vector<GridType> grid;
  std::vector<PathDirection> exitDirections;
  std::vector<PathDirection> entryDirections;
  std::vector<I32x2> starts;
  std::vector<I32x2> ends;
};

struct _GridInstanceData {
  F32x2 position;
  F32x2 size;
  F32x2 texturePosition;
  F32x2 textureSize;
  float rotation;
  float opacity;
  float _pad1;
  float _pad2;
};

namespace Graphics {
struct ShaderDTOGridInstanceData {};

struct LevelGraphics {};
}  // namespace Graphics

namespace Logic {}

struct Level {
  Registry registry;
  std::vector<Entity> gridEntities;
  std::vector<Entity> enemies;

  F32x2 cameraPosition;
  float cameraZoom;

  Stage stage;

  Ref<Texture> texture;
  Ref<Buffer> gridStorageBuffer;
  Ref<Shader> gridVertexShader;
  Ref<Shader> gridFragmentShader;
  Ref<DescriptorSet> gridDescriptorSet;
  Ref<DescriptorLayout> gridDescriptorLayout;
  Ref<Pipeline> gridPipeline;
};

void submitLevel(Level& level, State& state);
void setupLevel(Level& level, State& state);
void prepareLevel(Level& level, State& state);
void renderLevel(Level& level, State& state);
void dropLevel(Level& level, State& state);
}  // namespace TDGame
