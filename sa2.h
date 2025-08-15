#ifndef SA2_H
#define SA2_H

#include <glm/glm.hpp>
#include <vector>
#include "ninja.h"

template <typename Tret = size_t, typename T, size_t N>
static constexpr Tret LengthOfArray(const T(&)[N]) noexcept
{
	return (Tret)N;
}

/**
* Get the size of an array.
* @return Size of the array, in bytes.
*/
template <typename Tret = size_t, typename T, size_t N>
static constexpr Tret SizeOfArray(const T(&)[N]) noexcept
{
	return (Tret)(N * sizeof(T));
}



using bam_t = int;
struct task;

enum StatusFlags {
  STATUS_GROUNDED = (1 << 0),
  STATUS_ON_OBJECT_CLSN = (1 << 1),
  STATUS_HURT  = (1 << 2),
  STATUS_OBJ_INTERACT  = (1 << 3),
  STATUS_BALL_FORM  = (1 << 8),
  STATUS_DAMAGING   = (1 << 10),
  STATUS_NO_INPUT   = (1 << 12),
  STATUS_LOOP_SPEED = (1 << 13),
  STATUS_DISABLE_CONTROL  = (1 << 14)
};

enum Action {
  ACTION_NONE		 = 0,
  ACTION_MOVE		 = 1,
  ACTION_SPINDASH_CHARGE = 3,
  ACTION_SPINDASH	 = 4,
  ACTION_JUMP		 = 6
};

enum SurfaceFlags {
  SURFACE_FLAG_SOLID = (1 << 0),
  SURFACE_FLAG_WATER = (1 << 1),
  SURFACE_FLAG_UNK4 = (1 << 2),
  SURFACE_FLAG_UNK8 = (1 << 3),
  SURFACE_FLAG_UNK10 = (1 << 4),
  SURFACE_FLAG_DIGGABLE = (1 << 5),
  SURFACE_FLAG_STAIRS = (1 << 8),
  SURFACE_FLAG_CANNOT_LAND = (1 << 12),
  SURFACE_FLAG_WATER_NO_ALPHA = (1 << 13),
  SURFACE_FLAG_ACCELERATE = (1 << 20),
  SURFACE_FLAG_UNK200000 = (1 << 21),
  SURFACE_FLAG_NO_FOG = (1 << 22),
  SURFACE_FLAG_DYNAMIC = (1 << 27)
};

enum CollisionFlags {
  COLLISION_FLAG_NOT_OFFSET = 0x20,
  COLLISION_FLAG_YZX = 0x200,
  COLLSION_FLAG_NO_ROTATIONS = 0x8000
};

struct TransformedAnalog {
  int analog_angle;
  float analog_magnitude;
};

struct player_parameter {
  float pos_error = 2.0f;
  float lim_h_spd = 16.0f;
  float lim_v_spd = 16.0f;
  float max_x_spd = 3.0f;
  float max_psh_spd = 0.6f;
  float jmp_y_spd = 1.66f;
  float nocon_speed = 3.0f;
  float slide_speed = 0.23f;
  float jog_speed = 0.46f;
  float run_speed = 1.39f;
  float rush_speed = 2.3f;
  float crash_speed = 3.7f;
  float dash_speed = 5.09f;
  float jmp_addit = 3.7f;
  float run_accel = 0.05f;
  float air_accel = 0.031f;
  float slow_down = -0.06f;
  float run_break = -0.18f;
  float air_break = -0.17f;
  float air_resist_air = -0.028f;
  glm::vec3 air_resist = {-0.008f, -0.01f, -0.4f};
  float grd_frict = -0.1f;
  float grd_frict_z = -0.6f;
  float lim_frict = -0.2825f;
  float rat_bound = 0.3f;
  float rad = 4.0f;
  float height = 10.0f;
  float weight = 0.08f;
  float eyes_height = 7.0f;
  float center_height = 5.4f;
};

struct Ray {
  glm::vec3 point;
  glm::vec3 direction;

  Ray() { point = glm::vec3(0); direction = glm::vec3(0); }
  Ray(const glm::vec3& p, const glm::vec3& d) : point(p), direction(d) {}
};

struct CollisionValues {
  int rotx;
  int rotz;
  glm::vec3 normal;
  glm::vec3 normal2;
  glm::vec3 onpoly;
  glm::vec3 pshbk;
  glm::vec3 anaspdh;
  glm::vec3 anaspdv;
  float unk50;
  float unk54;
};

struct TriangleVerts {
  glm::vec3 v1;
  glm::vec3 v2;
  glm::vec3 v3;
};

struct csts {
  float radius;
  glm::vec3 position;
  glm::vec3 speed;
  glm::vec3 t_normal;
  short find_count;
  short selected_nmb;
  float yt;
  float yb;
  int rotx;
  int rotz;
  glm::vec3 normal;
  glm::vec3 normal2;
  glm::vec3 onpoly;
  glm::vec3 pshbk;
  glm::vec3 anaspdh;
  glm::vec3 anaspdv;
};

struct taskwk;

struct CollisionHitInfo {
  int8_t my_num;
  int8_t hit_num;
  short flags;
  task *entity_ptr;
};

struct CollisionElement
{
  char kind; // an identifier for colliding entities
  char form;
  char push;
  char damage;
  uint32_t attr;
  glm::vec3 center;
  float param1;
  float param2;
  float param3;
  float param4;
  glm::ivec3 rotation;
};

struct CollisionData
{
  uint16_t id;
  int16_t hit_count;
  uint16_t flag;
  uint16_t count;
  float range;
  CollisionElement* collision_array;
  CollisionHitInfo collision_hits[16]; // the first 16 entities that collide with this
  glm::vec3 normal;
  task* object;
  int16_t my_num;
  int16_t hit_num;
  task *collision_owner;
  CollisionData* colliding_object; // the first colliding object
};


struct taskwk {
  uint8_t action;
  uint16_t status_bitfield;
  glm::ivec3 rotation;
  glm::vec3 position;
  glm::vec3 scale;
  CollisionData *collision_data;
};

struct playerwk {
  glm::vec3 relative_speed;
  glm::vec3 relative_force;
  glm::vec3 ground_normal;
  glm::vec3 wall_normal;
  glm::vec3 impulse;
  
  player_parameter physics;
  float cos_of_slope_normal;
  short no_input_timer = 0;
  uint16_t status_bitfield;
  NJS_OBJECT *landtable_entry;

  uint32_t top_surface_flags;
  uint32_t bottom_surface_flags;
  uint32_t ground_flags;
  uint32_t prev_ground_flags;
  float top_surface_dist;
  float bottom_surface_dist;
  float braking_efficiency;
  //task *ground_obj_ptr;
  csts level_collision;
};

struct motionwk {
  glm::vec3 global_speed;
  glm::vec3 applied_force;
  glm::ivec3 final_rotation;
};

struct task {
  taskwk* action_struct;
};

struct DynColInfo {
  int attribute;
  NJS_OBJECT *object;
  task *taskobj;
};

struct COL {
  glm::vec3 Center;
  float Radius;
  NJS_OBJECT *Model;
  int Flags;
};

struct LandTable {
  int16_t COLCount;
  int16_t VisibleModelCount;
  int16_t field_4;
  int16_t AnimCount;
  int16_t Attrs;
  int16_t IsTextureLoaded;
  float ClippingDistance;
  COL* COLList;
  void* AnimData;
  const char* TextureName;
  NJS_TEXLIST* TextureList;
};

struct MeshsetProcessStruct {
  Uint32 material_top;
  Uint32 num_vrts_to_process;
  Sint16 *poly_ptr;
  NJS_MODEL_SADX *model;
  std::vector<glm::vec3> vertices;
};

struct CL_PolyInfo {
  CL_PolyInfo *next;
  CL_PolyInfo *prev;
  glm::vec3 center;
  float ndlenmax2;
  glm::vec3 vrt[3];
  uint32_t polatflg;
};

struct PolygonInfo {
  glm::vec3 center;
  float ndlenmax2;
  glm::vec3 vrt[3];
  uint32_t polatflg;
  bool active = false;   
};

struct CL_ObjInfo {
  CL_ObjInfo* next;
  CL_ObjInfo* prev;
  NJS_OBJECT* objptr;
  int objatt;
  CL_PolyInfo* pri_start;
  CL_PolyInfo* pri_end;
  int pri_nmb;
  CL_PolyInfo** poly_near_info_start;
  CL_PolyInfo** poly_near_info_end;
  int poly_near_info_nmb;
  float zelen;
  float xelen;
  glm::vec3 center;
  float dummy;
};

struct StageCollisionInfo {
  NJS_OBJECT *obj;
  uint32_t flags;
  glm::vec3 center;
  float radius;
  bool active;
  float zelen = 0.0f;
  std::vector<PolygonInfo> polygons;
  std::vector<PolygonInfo*> near_polys;

  StageCollisionInfo(const COL& col) {
    obj = col.Model;
    flags = col.Flags;
    center = col.Center;
    radius = col.Radius;
  }
};

struct RawInput {
  uint16_t stick_x;
  uint16_t stick_y;
};


#endif
