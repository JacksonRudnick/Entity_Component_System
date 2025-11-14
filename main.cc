#include <cstdint>
#include <iostream>
#include <vector>

struct Entity {
  int id;
  uint8_t mask;
};

struct Position {
  float x, y, z;
};

struct Velocity {
  float vx, vy, vz;
};

struct PositionStorage {
  // entity ids that have Position component
  std::vector<int> dense_entity_ids;
  // actual Position components
  std::vector<Position> dense_data;
  // sparse array mapping entity id to index in positions
  std::vector<int> sparse;
};

struct VelocityStorage {
  // entity ids that have Velocity component
  std::vector<int> dense_entity_ids;
  // actual Velocity components
  std::vector<Velocity> dense_data;
  // sparse array mapping entity id to index in velocities
  std::vector<int> sparse;
};

void UpdatePositions(std::vector<Entity>* entities,
                     PositionStorage* position_storage,
                     VelocityStorage* velocity_storage) {
  for (auto pid : position_storage->dense_entity_ids) {
    if (entities->at(pid).mask &
        0b01000000) {  // Check if Velocity component exists
      auto pindex = position_storage->sparse[pid];
      auto vindex = velocity_storage->sparse[pid];

      position_storage->dense_data[pindex].x +=
          velocity_storage->dense_data[vindex].vx;

      position_storage->dense_data[pindex].y +=
          velocity_storage->dense_data[vindex].vy;

      position_storage->dense_data[pindex].z +=
          velocity_storage->dense_data[vindex].vz;
    }
  }
}

void SetVelocity(Entity* entity, VelocityStorage* velocity_storage, float vx,
                 float vy, float vz) {
  auto vindex = velocity_storage->sparse[entity->id];
  velocity_storage->dense_data[vindex] = Velocity{vx, vy, vz};
}

void PrintPosition(Entity* entity, PositionStorage* position_storage) {
  auto pindex = position_storage->sparse[entity->id];
  Position pos = position_storage->dense_data[pindex];
  std::cout << "Entity " << entity->id << " Position: (" << pos.x << ", "
            << pos.y << ", " << pos.z << ")\n";
}

std::vector<Entity> entities;
PositionStorage positions;
VelocityStorage velocities;

int main() {
  Entity entity{0, 0b00000000};

  entities.push_back(entity);

  positions.sparse.resize(100, -1);
  velocities.sparse.resize(100, -1);

  Position pos{1.0f, 2.0f, 3.0f};
  positions.sparse[entity.id] = positions.dense_data.size();
  positions.dense_entity_ids.push_back(entity.id);
  positions.dense_data.push_back(pos);
  entities[0].mask |= 0b10000000;  // Set Position component bit

  Velocity vel{0.1f, 0.2f, 0.3f};
  velocities.sparse[entity.id] = velocities.dense_data.size();
  velocities.dense_entity_ids.push_back(entity.id);
  velocities.dense_data.push_back(vel);
  entities[0].mask |= 0b01000000;  // Set Velocity component bit

  PrintPosition(&entities[0], &positions);
  UpdatePositions(&entities, &positions, &velocities);
  PrintPosition(&entities[0], &positions);

  return 0;
}