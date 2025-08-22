#define GLM_FORCE_RADIANS
#define GLM_ENABLE_EXPERIMENTAL
#include <cstdint>
#include <cstdlib>
#include <glm/common.hpp>
#include <glm/packing.hpp>
#include <print>
#include <glm/ext/matrix_float4x3.hpp>
#include <glm/geometric.hpp>
#include <iostream>
#include <fstream>
#include <string>
#include <format>
#include <vector>
#include <ranges>
//#include <optional>
#include <cmath>
#include <algorithm>
#include <glm/glm.hpp>
#include <bit>
#include <glm/gtx/transform.hpp>
#include <glm/gtx/norm.hpp>
#include <glm/gtx/normal.hpp>
#include <glm/gtx/vector_angle.hpp>
#include "BAM_lut.h"
#include "ninja.h"
#include "sa2.h"
#include "gc_angles.h"
#include "land.c"


#define ADD_LINE
 #define FORMAT_HEX
// #define LOGGING_RELATIVE_FORCE
 #define LOGGING_RELATIVE_SPEED
// #define LOGGING_PLAYER_ROTATION
 #define LOGGING_PLAYER_POSITION
 #define LOGGING_GLOBAL_SPEED
// #define LOGGING_ANASPDV
// #define LOGGING_ANASPDH
// #define LOGGING_COLLISION_SPEED
// #define LOGGING_COLLISION_POS
// #define LOGGING_COLLISION_PSHBK

#ifndef ADD_LINE
 #ifndef FORMAT_HEX
  #define LOG_VEC3(v, s) print_vec3(v)
 #else
  #define LOG_VEC3(v, s) print_vec3_hex(v)
 #endif
 #define LOG_IVEC3(v, s) print_vec3(v)
#else
 #ifndef FORMAT_HEX
#define LOG_VEC3(v, s) print_vec3(std::format("{}: {} =", __LINE__, s), v)
 #else
#define LOG_VEC3(v, s) print_vec3_hex(std::format("{}: {} =", __LINE__, s), v)
 #endif
#define LOG_IVEC3(v, s) print_vec3(std::format("{}: {} =", __LINE__, s), v)
#endif


#ifdef LOGGING_RELATIVE_FORCE
#define LOG_RELATIVE_FORCE(v) LOG_VEC3(v, "Relative Force")
#else
#define LOG_RELATIVE_FORCE(v)
#endif

#ifdef LOGGING_RELATIVE_SPEED
#define LOG_RELATIVE_SPEED(v) LOG_VEC3(v, "Relative Speed")
#else
#define LOG_RELATIVE_SPEED(v)
#endif

#ifdef LOGGING_GLOBAL_SPEED
#define LOG_GLOBAL_SPEED(v) LOG_VEC3(v, "Global Speed")
#else
#define LOG_GLOBAL_SPEED(v)
#endif

#ifdef LOGGING_PLAYER_ROTATION
#define LOG_PLAYER_ROTATION(v) LOG_IVEC3(v, "Rotation")
#else
#define LOG_PLAYER_ROTATION(v)
#endif

#ifdef LOGGING_PLAYER_POSITION
#define LOG_PLAYER_POSITION(v) LOG_VEC3(v, "Position")
#else
#define LOG_PLAYER_POSITION(v)
#endif

#ifdef LOGGING_COLLISION_SPEED
#define LOG_COLLISION_SPEED(v) LOG_VEC3(v, "Clsn Speed")
#else
#define LOG_COLLISION_SPEED(v)
#endif

#ifdef LOGGING_COLLISION_POS
#define LOG_COLLISION_POS(v) LOG_VEC3(v, "Clsn Pos")
#else
#define LOG_COLLISION_POS(v)
#endif

#ifdef LOGGING_COLLISION_PSHBK
#define LOG_COLLISION_PSHBK(v) LOG_VEC3(v, "Clsn Pshbk")
#else
#define LOG_COLLISION_PSHBK(v)
#endif

#ifdef LOGGING_ANASPDV
#define LOG_ANASPDV(v) LOG_VEC3(v, "Anaspdv")
#else
#define LOG_ANASPDV(v)
#endif

#ifdef LOGGING_ANASPDH
#define LOG_ANASPDH(v) LOG_VEC3(v, "Anaspdh")
#else
#define LOG_ANASPDH(v)
#endif



std::vector<COL> active_land_col_list = {
  { {-301.98938f, -143.8663f, -873.92737f}, 964.39905f, &object_011396C8, 0x400001 }, //290
  { {-61.970642f, -667.89813f, -2423.61f}, 968.3015f, &object_01139B38, 0x400001 }, //292
  { {-326.94693f, -1341.0806f, -4054.9846f}, 1163.0596f, &object_01139FF8, 0x400001 }, //294
  { {0.000171f, -1975, -5175}, 44.301342f, &object_01148BB0, 0x40000001 }, //372
  { {0, -1900, -5100}, 127.88577f, &object_0114A198, 0x20000001 }, //382
  { {0, 175, 0}, 192.63768f, &object_0114A508, 0x20000001 }, //383
  { {0, -2087.5f, -5830}, 240.75247f, &object_0114F490, 1 }, //426
  { {0.003731f, -2130, -5185}, 754.077f, &object_01154ABC, 1 }, //477
  { {-83.92007f, 16.998585f, -531.5495f}, 535.87665f, &object_01157F14, 0x100001 }, //484
  { {-391.8473f, -317.82922f, -1292.7454f}, 543.94257f, &object_011588D8, 0x100001 }, //485
  { {284.27014f, -884.0496f, -2751.0317f}, 535.8347f, &object_0115A7F0, 0x100001 }, //488
  { {-151.02866f, -676.7083f, -2043.1995f}, 696.95667f, &object_0115B428, 0x100001 }, //489
  { {-112.793884f, -1670.9221f, -4536.3145f}, 635.0495f, &object_0115D7F0, 0x100001 }, //492
  { {-366.11108f, -1208.8652f, -3617.6118f}, 711.91394f, &object_0115E698, 0x100001 } //493
};

std::vector<std::vector<PolygonInfo>> sorted_polygon_info(128);

std::vector<DynColInfo> possibly_hit_collisions;
int LandColList_Count;

static constexpr double ONE_OVER_THREE = std::bit_cast<double>(0x3FD554C980000000);

std::vector<StageCollisionInfo> collision_info;

inline void print_vec3(const glm::vec3& vec) {
  std::println("{{{:9f}, {:9f}, {:9f}}}", vec.x, vec.y, vec.z);
}

inline void print_vec3_hex(const glm::vec3 &vec) {
  std::println("{{0x{:08X}, 0x{:08X}, 0x{:08X}}}", std::bit_cast<uint32_t >(vec.x), std::bit_cast<uint32_t >(vec.y), std::bit_cast<uint32_t >(vec.z));
}  

inline void print_vec3(const std::string& str, const glm::vec3& vec) {
  std::println("{:s} {{{:9f}, {:9f}, {:9f}}}", str, vec.x, vec.y, vec.z);
}

inline void print_vec3_hex(const std::string& str, const glm::vec3& vec) {
  std::println("{:s} {{0x{:08X}, 0x{:08X}, 0x{:08X}}}", str, std::bit_cast<uint32_t >(vec.x), std::bit_cast<uint32_t >(vec.y), std::bit_cast<uint32_t >(vec.z));
}

inline void print_vec3(const glm::ivec3 &vec) {
  std::println("{{0x{:08X}, 0x{:08X}, 0x{:08X}}}", (uint32_t )vec.x, (uint32_t )vec.y, (uint32_t )vec.z);
}

inline void print_vec3(const std::string& str, const glm::ivec3 &vec) {
  std::println("{:s} {{0x{:08X}, 0x{:08X}, 0x{:08X}}}", str, (uint32_t )vec.x, (uint32_t )vec.y, (uint32_t )vec.z);
}  

inline void print_vec3_with_func(const glm::vec3& vec, const std::string& func) {
  std::println("[{}] {{{:9f}, {:9f}, {:9f}}}", func, vec.x, vec.y, vec.z);
}

void print_mat(const glm::mat4x3 &mat) {
  const auto pMat = glm::transpose(mat);
  for (int i = 0; i < pMat.length(); i++) {
    std::print("| ");
    for (int j = 0; j < pMat[i].length(); j++) {
      std::print("{:9f} ", pMat[i][j]);
    }
    std::println("|");
  }
  std::print("\n");
}


inline glm::vec3 safe_normalize(const glm::vec3 &v) {
  return (glm::length(v) != 0.0) ? glm::normalize(v) : glm::vec3(0.0f);
}

const player_parameter base_params;
player_parameter phys_params;

static constexpr double CONST_4_1 = std::bit_cast<double>(0x4010666660000000);


std::vector<TransformedAnalog> input_list;
uint32_t current_frame = 0;

TransformedAnalog current_input;

glm::vec3 gravity_direction = {0.0f, -1.0f, 0.0f};

bool ignore_input(playerwk *player, taskwk *action_struct) {
  return ((action_struct->status_bitfield & STATUS_DISABLE_CONTROL) ||
	  (current_input.analog_magnitude == 0.0f) ||
	  (!(action_struct->status_bitfield & STATUS_LOOP_SPEED) && (player->no_input_timer != 0)));
}

float BAM_cos(bam_t angle) {
  uint16_t index = (angle >> 4) & 0x3FF;
  uint16_t quad = (angle >> 14) & 0b11;

  float cos;
  
  switch (quad) {
  case 0:
    cos = BAM_LUT[1024 - index]; // 1 -> 0.001534
    break;
  case 1:
    cos = -1 * BAM_LUT[index]; // 0 -> -0.99999899
    break;
  case 2:
    cos = -1 * BAM_LUT[1024 - index]; // -1 -> -0.001534
    break;
  case 3:
    cos = BAM_LUT[index]; // 0 -> 0.99999899
    break;
  }

  //interpolate between current angle and next angle
  if (angle & 0xF) {
    float next_angle;
    switch (quad) {
    case 0:
      next_angle = BAM_LUT[1024 - index - 1];
      break;
    case 1:
      next_angle = -1 * BAM_LUT[index + 1];
      break;
    case 2:
      next_angle = -1 * BAM_LUT[1024 - index - 1];
      break;
    case 3:
      next_angle = BAM_LUT[index + 1];
      break;
    }
    cos += (next_angle - cos) * (static_cast<float>(angle & 0xF) / 16.0f);
  }

  return cos;
}

float BAM_sin(bam_t angle) {
  uint16_t index = (angle >> 4) & 0x3FF;
  uint16_t quad = (angle >> 14) & 0b11;

  float sin;
  
  switch (quad) {
  case 0:
    sin = BAM_LUT[index]; // 0 -> 0.99999899
    break;
  case 1:
    sin = BAM_LUT[1024 - index]; // 1 -> 0.001534
    break;
  case 2:
    sin = -1 * BAM_LUT[index]; // 0 -> -0.99999899
    break;
  case 3:
    sin = -1 * BAM_LUT[1024 - index]; // -1 -> -0.001534
    break;
  }

  //interpolate between current angle and next angle
  if (angle & 0xF) {
    float next_angle;
    switch (quad) {
    case 0:
      next_angle = BAM_LUT[index + 1];
      break;
    case 1:
      next_angle = BAM_LUT[1024 - index - 1];
      break;
    case 2:
      next_angle = -1 * BAM_LUT[index + 1];
      break;
    case 3:
      next_angle = -1 * BAM_LUT[1024 - index - 1];
      break;
    }
    sin += (next_angle - sin) * (static_cast<float>(angle & 0xF) / 16.0f);
  }

  return sin;
}

bam_t BAM_angle_between_vectors(const glm::vec3 &v1, const glm::vec3 &v2,
                                const glm::vec3 &v3) {
  float dot = glm::dot(v1, v2);
  if (dot <= -1.0f) {
    return 0x8000;
  }
  else if (1.0f <= dot) {
    return 0;
  }

  bam_t angle = njArcCos(dot);
  
  if (glm::dot(v3, glm::cross(v1, v2)) < 0.0f) {
    return 0x10000 - angle;
  }
  
  return angle;
}

bam_t BAM_angle_between_vectors(const glm::vec3 &v1, const glm::vec3 &v2) {
  float dot = glm::dot(v1, v2);
  if (dot <= -1.0f) {
    return 0x8000;
  }
  else if (1.0f <= dot) {
    return 0;
  }

  return njArcCos(dot);
}

float cross2D(const glm::vec2& u, const glm::vec2& v) {
  return u.x * v.y - u.y * v.x;
}

glm::vec3 get_normal(const glm::vec3 &v1, const glm::vec3 &v2, const glm::vec3 &v3) {
  glm::vec3 ret;

  float fVar1 = v2.x - v3.x;
  float fVar3 = v2.y - v3.y;
  float fVar5 = v2.z - v3.z;
  float fVar2 = v3.x - v1.x;
  float fVar4 = v3.y - v1.y;
  float fVar6 = v3.z - v1.z;
  ret.x = fVar4 * fVar5 - fVar6 * fVar3;
  ret.y = fVar1 * fVar6 - fVar2 * fVar5;
  ret.z = fVar3 * fVar2 - fVar4 * fVar1;

  return ret;
}

glm::mat4 get_inverse(const glm::mat4 &mat) {
  float fVar1 = mat[0][0] * mat[1][1] - mat[0][1] * mat[1][0];
  float fVar2 = mat[2][1] * mat[0][0] - mat[0][1] * mat[2][0];
  float fVar3 = mat[3][1] * mat[0][0] - mat[0][1] * mat[3][0];
  float fVar4 = mat[2][1] * mat[1][0] - mat[1][1] * mat[2][0];
  float fVar5 = mat[3][1] * mat[1][0] - mat[1][1] * mat[3][0];
  float fVar6 = mat[3][1] * mat[2][0] - mat[2][1] * mat[3][0];
  float fVar7 = mat[1][3] * mat[0][2] - mat[0][3] * mat[1][2];
  float fVar8 = mat[2][3] * mat[0][2] - mat[0][3] * mat[2][2];
  float fVar9 = mat[3][3] * mat[0][2] - mat[0][3] * mat[3][2];
  float fVar10 = mat[2][3] * mat[1][2] - mat[1][3] * mat[2][2];
  float fVar11 = mat[3][3] * mat[1][2] - mat[1][3] * mat[3][2];
  float fVar12 = mat[3][3] * mat[2][2] - mat[2][3] * mat[3][2];
  float fVar13 = fVar7 * fVar6 +
		 ((fVar9 * fVar4 + fVar10 * fVar3 + (fVar1 * fVar12 - fVar2 * fVar11)) - fVar8 * fVar5);
  float fVar14 = fVar13;
  if (fVar13 < 0.0) {
    fVar14 = -fVar13;
  }

  glm::mat4 out;
  out[0][0] = (mat[3][1] * fVar10 + (fVar12 * mat[1][1] - mat[2][1] * fVar11)) * (1.0f / fVar13);
  out[0][1] = ((mat[2][1] * fVar9 - fVar12 * mat[0][1]) - mat[3][1] * fVar8) * (1.0f / fVar13);
  out[0][2] = (mat[3][1] * fVar7 + (fVar11 * mat[0][1] - fVar9 * mat[1][1])) * (1.0f / fVar13);
  out[0][3] = ((fVar8 * mat[1][1] - fVar10 * mat[0][1]) - mat[2][1] * fVar7) * (1.0f / fVar13);
  out[1][0] = ((fVar11 * mat[2][0] - fVar12 * mat[1][0]) - fVar10 * mat[3][0]) * (1.0f / fVar13);
  out[1][1] = (fVar8 * mat[3][0] + (mat[0][0] * fVar12 - fVar9 * mat[2][0])) * (1.0f / fVar13);
  out[1][2] = ((mat[1][0] * fVar9 - mat[0][0] * fVar11) - fVar7 * mat[3][0]) * (1.0f / fVar13);
  out[1][3] = (fVar7 * mat[2][0] + (mat[0][0] * fVar10 - fVar8 * mat[1][0])) * (1.0f / fVar13);
  out[2][0] = ((fVar6 * mat[1][3] - fVar5 * mat[2][3]) + fVar4 * mat[3][3]) * (1.0f / fVar13);
  out[2][1] = ((fVar3 * mat[2][3] - mat[0][3] * fVar6) - mat[3][3] * fVar2) * (1.0f / fVar13);
  out[2][2] = (mat[3][3] * fVar1 + (fVar5 * mat[0][3] - mat[1][3] * fVar3)) * (1.0f / fVar13);
  out[2][3] = ((mat[1][3] * fVar2 - fVar4 * mat[0][3]) - mat[2][3] * fVar1) * (1.0f / fVar13);
  out[3][0] = ((fVar5 * mat[2][2] - fVar6 * mat[1][2]) - fVar4 * mat[3][2]) * (1.0f / fVar13);
  out[3][1] = (fVar2 * mat[3][2] + (mat[0][2] * fVar6 - fVar3 * mat[2][2])) * (1.0f / fVar13);
  out[3][2] = ((mat[1][2] * fVar3 - mat[0][2] * fVar5) - fVar1 * mat[3][2]) * (1.0f / fVar13);
  out[3][3] = ((fVar4 * mat[0][2] - mat[1][2] * fVar2) + mat[2][2] * fVar1) * (1.0f / fVar13);
  
  return out;
}  

void matrix_transform_rotate_z(glm::mat3& mat, bam_t rot) {
  float sin = BAM_sin(rot);
  float cos = BAM_cos(rot);
    
  glm::mat3 rotation_matrix(1.0);
  rotation_matrix[0][0] = cos;
  rotation_matrix[0][1] = sin;
  rotation_matrix[1][0] = -sin;
  rotation_matrix[1][1] = cos;
    
  mat = mat * rotation_matrix;
}

void matrix_transform_rotate_z(glm::mat4& mat, bam_t rot) {
  float sin = BAM_sin(rot);
  float cos = BAM_cos(rot);
    
  glm::mat4 rotation_matrix(1.0);
  rotation_matrix[0][0] = cos;
  rotation_matrix[0][1] = sin;
  rotation_matrix[1][0] = -sin;
  rotation_matrix[1][1] = cos;
    
  mat = mat * rotation_matrix;
}

void matrix_transform_rotate_x(glm::mat3& mat, bam_t rot) {
  float sin = BAM_sin(rot);
  float cos = BAM_cos(rot);
    
  glm::mat3 rotation_matrix(1.0);
  rotation_matrix[1][1] = cos;
  rotation_matrix[1][2] = sin;
  rotation_matrix[2][1] = -sin;
  rotation_matrix[2][2] = cos;
    
  mat = mat * rotation_matrix;
}

void matrix_transform_rotate_x(glm::mat4& mat, bam_t rot) {
  float sin = BAM_sin(rot);
  float cos = BAM_cos(rot);
    
  glm::mat4 rotation_matrix(1.0);
  rotation_matrix[1][1] = cos;
  rotation_matrix[1][2] = sin;
  rotation_matrix[2][1] = -sin;
  rotation_matrix[2][2] = cos;
    
  mat = mat * rotation_matrix;
}

void matrix_transform_rotate_y(glm::mat3& mat, bam_t rot) {
  float sin = BAM_sin(rot);
  float cos = BAM_cos(rot);
    
  glm::mat3 rotation_matrix(1.0);
  rotation_matrix[0][0] = cos;
  rotation_matrix[0][2] = -sin;
  rotation_matrix[2][0] = sin;
  rotation_matrix[2][2] = cos;
    
  mat = mat * rotation_matrix;
}

void matrix_transform_rotate_y(glm::mat4& mat, bam_t rot) {
  float sin = BAM_sin(rot);
  float cos = BAM_cos(rot);
    
  glm::mat4 rotation_matrix(1.0);
  rotation_matrix[0][0] = cos;
  rotation_matrix[0][2] = -sin;
  rotation_matrix[2][0] = sin;
  rotation_matrix[2][2] = cos;
    
  mat = mat * rotation_matrix;
}

void get_rotation_matrix_zyx(glm::mat3 &mat, const glm::ivec3 &rotation) {
  if (rotation.z != 0) {
    matrix_transform_rotate_z(mat, rotation.z);
  }
  if (rotation.y != 0) {
    matrix_transform_rotate_y(mat, rotation.y);
  }
  if (rotation.x != 0) {
    matrix_transform_rotate_x(mat, rotation.x);
  }
}

void get_rotation_matrix_zyx(glm::mat4 &mat, const glm::ivec3 &rotation) {
  if (rotation.z != 0) {
    matrix_transform_rotate_z(mat, rotation.z);
  }
  if (rotation.y != 0) {
    matrix_transform_rotate_y(mat, rotation.y);
  }
  if (rotation.x != 0) {
    matrix_transform_rotate_x(mat, rotation.x);
  }
}

void get_rotation_matrix_yzx(glm::mat4 &mat, const glm::ivec3 &rotation) {
  if (rotation.y != 0) {
    matrix_transform_rotate_y(mat, rotation.y);
  }
  if (rotation.z != 0) {
    matrix_transform_rotate_z(mat, rotation.z);
  }
  if (rotation.x != 0) {
    matrix_transform_rotate_x(mat, rotation.x);
  }
}

void get_rotation_matrix_zxy(glm::mat4 &mat, const glm::ivec3 &rotation) {
  if (rotation.z != 0) {
    matrix_transform_rotate_z(mat, rotation.z);
  }
  if (rotation.x != 0) {
    matrix_transform_rotate_x(mat, rotation.x);
  }
  if (rotation.y != 0) {
    matrix_transform_rotate_y(mat, rotation.y);
  }
}

glm::mat3 get_rotation_matrix_zyx(const glm::ivec3 &rotation) {
  glm::mat3 rot(1.0f);
  get_rotation_matrix_zyx(rot, rotation);
  return rot;
}

void get_rotation_matrix_yxz(glm::mat3 &mat, const glm::ivec3 &rotation) {  
  if (rotation.y != 0) {
    matrix_transform_rotate_y(mat, rotation.y);
  }
  if (rotation.x != 0) {
    matrix_transform_rotate_x(mat, rotation.x);
  }
  if (rotation.z != 0) {
    matrix_transform_rotate_z(mat, rotation.z);
  }
}

void gen_x_and_z_rot_from_normal(const glm::vec3& norm, bam_t& rot_x, bam_t& rot_z) {
  if (0.99996f < norm.z || ((std::abs(norm.y) < 0.002f) && (std::abs(norm.x) < 0.002f) && (0.0f < norm.z))) {
    rot_x = 0x4000;
    rot_z = 0;
  }
  else if (norm.z < -0.99996f || ((std::abs(norm.y) < 0.002f) && (std::abs(norm.x) < 0.002f) && (0.0f > norm.z))) {
    rot_x = 0xC000;
    rot_z = 0;
  }
  else {
    rot_x = njArcSin(norm.z);
    rot_z = -njArcTan2(norm.x, norm.y);
  }
}

glm::mat3 get_local_to_global_matrix(glm::ivec3 rot) {
  glm::mat3 transform_matrix(1.0);
  
  if (rot.z != 0) {
    matrix_transform_rotate_z(transform_matrix, rot.z);
  }
  if (rot.x != 0) {
    matrix_transform_rotate_x(transform_matrix, rot.x);
  }
  if (rot.y != 0) {
    matrix_transform_rotate_y(transform_matrix, -rot.y);
  }
  return transform_matrix;
}

glm::mat3 get_global_to_local_matrix(glm::ivec3 rot) {
  glm::mat3 transform_matrix(1.0);
  
  if (rot.y != 0) {
    matrix_transform_rotate_y(transform_matrix, rot.y);
  }
  if (rot.x != 0) {
    matrix_transform_rotate_x(transform_matrix, -rot.x);
  }
  if (rot.z != 0) {
    matrix_transform_rotate_z(transform_matrix, -rot.z);
  }
  return transform_matrix;
}  

void transform_vector_to_global_rotation(glm::vec3& vector, taskwk *action_struct) {
  vector = get_local_to_global_matrix(action_struct->rotation) * vector;
}

void transform_vector_to_local_rotation(glm::vec3& vector, taskwk *action_struct) {
  vector = get_global_to_local_matrix(action_struct->rotation) * vector;
}

void transform_vector_to_normal_rotation(glm::vec3& vector, bam_t rot_y, const glm::vec3& normal_vector) {
  glm::ivec3 rot(0, rot_y, 0);
  gen_x_and_z_rot_from_normal(normal_vector, rot.x, rot.z);
  vector = get_global_to_local_matrix(rot) * vector;
}

void transform_vector_from_normal_rotation(glm::vec3& vector, bam_t rot_y, const glm::vec3& normal_vector) {
  glm::ivec3 rot(0, rot_y, 0);
  gen_x_and_z_rot_from_normal(normal_vector, rot.x, rot.z);
  vector = get_local_to_global_matrix(rot) * vector;
}

void apply_ground_correction(csts& collision, playerwk *player, const glm::vec3& global_speed, glm::vec3& correction) {
  float pos_error = phys_params.pos_error;
  correction.x = 0.0;
  correction.z = 0.0;
  
  if (player->prev_ground_flags & SURFACE_FLAG_STAIRS) {
    correction.y -= pos_error * (global_speed.y <= 0.0f ? 0.6f : 0.2f);
    return;
  }
  
  if (player->relative_speed.y > 0.0f) { //moving up and not in loop = no need to correct anything
    if (!(player->status_bitfield & STATUS_LOOP_SPEED)) {
      return;
    }
  }
  else {
    if (player->prev_ground_flags & SURFACE_FLAG_UNK8) {
      correction.y -= pos_error * 0.3f;
      return;
    }
    
    float slope = -glm::dot(collision.t_normal, gravity_direction);
    
    if (player->status_bitfield & STATUS_LOOP_SPEED) {
      if (slope <= -0.6f) 
        correction.y -= pos_error * 1.8f;
      else if (slope <= 0.05f) 
        correction.y -= pos_error * 1.65f;
      else 
	correction.y -= pos_error * 1.4f;
      return;
    }

    bool is_grounded = player->status_bitfield & (STATUS_GROUNDED | STATUS_ON_OBJECT_CLSN);
    
    if ((player->relative_speed.x < phys_params.dash_speed) || !is_grounded) {
      if (slope <= -0.1f) {
        correction.y -= pos_error;
      }
      else if (slope < 0.2f) {
	float speed_magnitude = glm::length(global_speed);
	float verticality = (speed_magnitude == 0.0f) ? 0.0f : global_speed.y / speed_magnitude;

	correction.y -= pos_error * ((std::abs(verticality) < 0.25f) ? 1.5f : 0.3f);
      }
      else if (player->relative_speed.x <= phys_params.run_speed) {
        correction.y -= pos_error * 0.5f;
      }
      else if (is_grounded) {
        correction.y -= pos_error * (player->relative_speed.x / phys_params.dash_speed);
      }
      return;
    }
  }
  correction.y -= pos_error;
}



void character_apply_speed_caps(motionwk *global_metric_struct, playerwk *player, taskwk *action_struct) {
  float lim_h_spd = phys_params.lim_h_spd;
  float lim_v_spd = phys_params.lim_v_spd;
  glm::vec3& global_speed = global_metric_struct->global_speed;
  
  global_speed.x = std::clamp(global_speed.x, -lim_h_spd, lim_h_spd);
  global_speed.y = std::clamp(global_speed.y, -lim_v_spd, lim_v_spd);
  global_speed.z = std::clamp(global_speed.z, -lim_h_spd, lim_h_spd);
}

void character_apply_forces_and_final_stuff_q(taskwk *action_struct, playerwk *player, motionwk *global_metric_struct) {
  float currentSpeed = player->relative_speed.x;
  float nextSpeed = player->relative_speed.x + player->relative_force.x;
  player->relative_speed.x = nextSpeed;
  
  float minSpeed = phys_params.jog_speed * 0.87f;
  
  if (currentSpeed <= 0.0f) {
    if (currentSpeed < 0.0f) {
      if (nextSpeed <= -0.0f) {
        if (ignore_input(player, action_struct) && (-minSpeed < nextSpeed) && (0.7f < player->cos_of_slope_normal)) {
          player->relative_speed.x = 0.0f;
        }
      }
      else {
        player->relative_speed.x = 0.0f;
      }
    }
  }
  else if (0.0f <= nextSpeed) {
    if (ignore_input(player, action_struct) && (nextSpeed < minSpeed) && (0.7f < player->cos_of_slope_normal)) {
      player->relative_speed.x = 0.0f;
    }
  }
  else {
    player->relative_speed.x = 0.0f;
  }
  
  player->relative_speed.y += player->relative_force.y;
  
  currentSpeed = player->relative_speed.z;
  nextSpeed = player->relative_speed.z + player->relative_force.z;
  player->relative_speed.z = nextSpeed;
  
  if (currentSpeed <= 0.0f) {
    if (currentSpeed < 0.0f) {
      minSpeed = -minSpeed;
      if ((currentSpeed <= minSpeed) || (nextSpeed != currentSpeed)) {
        if ((currentSpeed <= minSpeed) && (minSpeed < nextSpeed)) {
          player->relative_speed.z = 0.0f;
        }
      }
      else {
        player->relative_speed.z = 0.0f;
      }
    }
  }
  else if ((minSpeed <= currentSpeed) || (nextSpeed != currentSpeed)) {
    if ((minSpeed <= currentSpeed) && (nextSpeed < minSpeed)) {
      player->relative_speed.z = 0.0f;
    }
  }
  else {
    player->relative_speed.z = 0.0f;
  }
  
  if (!(player->top_surface_flags & 0x2000) || (player->top_surface_dist <= (action_struct->position).y + 20.0)) {
    if (!(player->top_surface_flags & 0x2002) || (player->top_surface_dist <= (action_struct->position).y + 20.0)) goto LAB_00460adb;
    currentSpeed = player->relative_speed.x;
    nextSpeed = (phys_params.run_speed + phys_params.jog_speed) * 0.5;
  }
  else {
    currentSpeed = player->relative_speed.x;
    nextSpeed = phys_params.jog_speed * 0.8;
  }

  if (nextSpeed <= currentSpeed) {
    player->relative_speed.x += phys_params.run_break;
  }
  
 LAB_00460adb:
  glm::vec3 global_speed = player->relative_speed;

  if (!(player->ground_flags & SURFACE_FLAG_STAIRS) ||
      (action_struct->action == ACTION_JUMP && ((global_metric_struct->global_speed).y <= 0.0))) {
    transform_vector_to_global_rotation(global_speed, action_struct);
  }
  else {
    transform_vector_from_normal_rotation(global_speed, (action_struct->rotation).y, player->ground_normal);
  }

  global_metric_struct->global_speed = global_speed;
  LOG_GLOBAL_SPEED(global_metric_struct->global_speed);

  character_apply_speed_caps(global_metric_struct, player, action_struct);

  if (!ignore_input(player, action_struct)) {
    LOG_RELATIVE_SPEED(player->relative_speed);
    LOG_GLOBAL_SPEED(global_metric_struct->global_speed);
    return;
  }
  
  if (((global_metric_struct->global_speed).x < 0.02) &&
      (-0.02 < (global_metric_struct->global_speed).x)) {
    (global_metric_struct->global_speed).x = 0.0;
  }
  if (((global_metric_struct->global_speed).y < 0.02) &&
      (-0.02 < (global_metric_struct->global_speed).y)) {
    (global_metric_struct->global_speed).y = 0.0;
  }
  if (((global_metric_struct->global_speed).z < 0.02) &&
      (-0.02 < (global_metric_struct->global_speed).z)) {
    (global_metric_struct->global_speed).z = 0.0;
  }

  LOG_RELATIVE_SPEED(player->relative_speed);
  LOG_GLOBAL_SPEED(global_metric_struct->global_speed);
}

int character_rotate(int final_angle, int current_angle, int rotation_speed) {
  int next_angle = final_angle;
  short angle_difference = final_angle - current_angle;
  
  if ((rotation_speed < angle_difference) || (angle_difference < -rotation_speed)) {
    next_angle = (angle_difference < 0) ? current_angle - rotation_speed : current_angle + rotation_speed;
  }
  return next_angle & 0xFFFF;
}

void character_turn(playerwk *player, taskwk *action_struct, int final_angle) {
  glm::vec3 next_speed = player->relative_speed;
  transform_vector_to_global_rotation(next_speed, action_struct);

  int current_angle = (action_struct->rotation).y;
  short angle_difference = final_angle - current_angle;
  if (angle_difference < 0) {
    angle_difference *= -1;
  }

  int rotation_speed;
  if (angle_difference < 0x2001) {
    if (angle_difference < 0x1001) {
      rotation_speed = angle_difference >> 3;
    }
    else {
      rotation_speed = angle_difference >> 2;
    }
  }
  else {
    rotation_speed = 0x800;
  }
  
  (action_struct->rotation).y = character_rotate(final_angle, current_angle, rotation_speed);
  LOG_PLAYER_ROTATION(action_struct->rotation);
  
  
  transform_vector_to_local_rotation(next_speed, action_struct);

  float alpha;
  if (!ignore_input(player, action_struct)) {
    if (player->cos_of_slope_normal <= 0.4) {
      alpha = 0.5;
    }
    else {
      alpha = 0.99;
    }
  }
  else {
    alpha = 0.05;
  }
  
  if (player->braking_efficiency < 1.0) {
    alpha *= player->braking_efficiency;
  }

  player->relative_speed = ((1.0f - alpha) * next_speed) + (alpha * player->relative_speed);
  LOG_RELATIVE_SPEED(player->relative_speed);
}


// WARNING: Unknown calling convention

void character_turn_from_slope(playerwk *player, taskwk *action_struct, motionwk *global_metric_struct) {
  int iVar1;
  int iVar2;
  int rotation_speed;
  uint32_t uVar3;
  float fVar4;

  if ((player->ground_flags & SURFACE_FLAG_STAIRS) == 0) {
    glm::vec3 gravity = gravity_direction;
    glm::vec3 g_speed = global_metric_struct->global_speed;
    
    fVar4 = glm::length(g_speed);
    if ((fVar4 <= phys_params.jog_speed) || (-0.86 <= glm::dot(glm::normalize(g_speed), gravity_direction))) {
      transform_vector_to_local_rotation(gravity, action_struct);
      if ((0.0 <= gravity.y) || (gravity.y) <= -0.87) {
        global_metric_struct->final_rotation.y = action_struct->rotation.y;
      }
      else {
        if (gravity.x < 0.0) {
          gravity.x = -gravity.x;
        }

        iVar2 = -njArcTan2(gravity.z, gravity.x);
        iVar1 = action_struct->rotation.y;
        if (gravity.z < 0.0) {
          gravity.z = -gravity.z;
        }
        if ((action_struct->status_bitfield & STATUS_BALL_FORM) == 0) {
          fVar4 = gravity.z * 1536.0;
        }
        else {
          fVar4 = gravity.z * 3072.0;
        }
        rotation_speed = static_cast<int>(fVar4);
        uVar3 = character_rotate(iVar1 - iVar2,global_metric_struct->final_rotation.y, rotation_speed);
        global_metric_struct->final_rotation.y = uVar3;
      }
      character_turn(player,action_struct,global_metric_struct->final_rotation.y);
    }
  }
  return;
}

void FUN_00460610(bam_t rotation, taskwk *action_struct, playerwk *player) {
  uint32_t curr_rot;
  int iVar3;
  uint32_t uVar4;
  int iVar5;
  uint32_t next_rot;
  float fVar6;
  float fVar7;

  glm::vec3 local_c = player->relative_speed;
  transform_vector_to_global_rotation(local_c, action_struct);
  
  iVar3 = 0x100;
  if (phys_params.dash_speed < player->relative_speed.x) {
    fVar7 = (player->relative_speed.x - phys_params.dash_speed) * 0.0625;
    if (fVar7 <= 0.0) {
      fVar7 = 0.0;
    }
    fVar7 = sqrt(fVar7);
    iVar3 = static_cast<int>(256.0 - fVar7 * 256.0);
  }

  next_rot = rotation & 0xFFFF;
  curr_rot = action_struct->rotation.y & 0xFFFF;
  
  uVar4 = next_rot - curr_rot;
  iVar5 = (int)(short)uVar4;
  if ((iVar3 < iVar5) || (iVar5 < -iVar3)) {
    if ((uVar4 & 0x8000) != 0) {
      iVar3 = -iVar3;
    }
    next_rot = (curr_rot + iVar3) & 0xFFFF;
  }

  action_struct->rotation.y = next_rot;
  LOG_PLAYER_ROTATION(action_struct->rotation);
  
  transform_vector_to_local_rotation(local_c, action_struct);
  if (player->cos_of_slope_normal <= 0.4) {
    fVar6 = 0.5f;
    fVar7 = 0.5f;
  }
  else {
    fVar6 = 0.99f;
    fVar7 = 0.00999999f;
  }

  player->relative_speed = (fVar6 * player->relative_speed) + (fVar7 * local_c);
  LOG_RELATIVE_SPEED(player->relative_speed);
}



void character_standing_q(taskwk *action_struct, motionwk *global_metric_struct, playerwk *player) {
  if ((action_struct->status_bitfield & STATUS_DISABLE_CONTROL) == 0) {
    if (ignore_input(player, action_struct)) {
      if (action_struct->status_bitfield & (STATUS_GROUNDED|STATUS_ON_OBJECT_CLSN)) {
        if (2.0 < (player->relative_speed).x) {
          character_turn_from_slope(player, action_struct, global_metric_struct);
          return;
        }
        character_turn_from_slope(player, action_struct, global_metric_struct);
        return;
      }
      global_metric_struct->final_rotation.y = action_struct->rotation.y;
    }
    else {
      global_metric_struct->final_rotation.y = current_input.analog_angle;
      if (player->ground_flags & SURFACE_FLAG_ACCELERATE) {
        FUN_00460610(current_input.analog_angle, action_struct, player);
      }
    }
    character_turn(player, action_struct, global_metric_struct->final_rotation.y);
  }
  return;
}

void calculate_relative_force(taskwk *action_struct, playerwk *player, motionwk *global_metric_struct) {
  if ((action_struct->status_bitfield & STATUS_DISABLE_CONTROL) == 0) {
    glm::vec3 local_18 = (phys_params.weight * gravity_direction) + global_metric_struct->applied_force;
    transform_vector_to_local_rotation(local_18, action_struct);
    
    if ((phys_params.run_speed < player->relative_speed.x) &&
	(player->cos_of_slope_normal < -0.0)) {
      local_18.y *= -8.0;
    }

    //apply friction
    if (action_struct->status_bitfield & (STATUS_GROUNDED|STATUS_ON_OBJECT_CLSN)) {
      glm::vec3& anaspdv = player->level_collision.anaspdv;
      float f = phys_params.max_x_spd / (phys_params.weight / 1.4);
      glm::vec3 local_c = anaspdv / f;

      anaspdv = {0.0, 0.0, 0.0};
      LOG_ANASPDV(anaspdv);
      transform_vector_to_local_rotation(local_c, action_struct);
      local_18.y += local_c.y;
      local_18.z += local_c.z;
    }
    if (((action_struct->status_bitfield & STATUS_BALL_FORM) == 0) || (0.98 < player->cos_of_slope_normal)) {
      local_18.x += phys_params.air_resist.x * player->relative_speed.x;
    }
    else {
      //in ball form, rolling
      local_18.x -= player->relative_speed.x * 0.0002;
    }
    float fVar1 = phys_params.air_resist.y;
    float fVar2 = phys_params.air_resist.z;
    player->relative_force.x = local_18.x;
    player->relative_force.y = fVar1 * player->relative_speed.y + local_18.y;
    player->relative_force.z = fVar2 * player->relative_speed.z + local_18.z;
    LOG_RELATIVE_FORCE(player->relative_force);
  }
}

void ground_angle_stuff_q(taskwk *action_struct, motionwk *global_metric_struct, playerwk *player) {
  float fVar1;
  float fVar2;
  float local_18;

  glm::vec3 next_speed = global_metric_struct->global_speed;
  
  if (((action_struct->status_bitfield & (STATUS_GROUNDED|STATUS_ON_OBJECT_CLSN)) == 0) ||
      ((player->ground_flags & SURFACE_FLAG_STAIRS) == 0)) {
    transform_vector_to_local_rotation(next_speed, action_struct);
  }
  else {
    transform_vector_to_normal_rotation(next_speed, action_struct->rotation.y, player->ground_normal);
  }
  
  fVar2 = next_speed.x;
  if ((action_struct->status_bitfield & (STATUS_GROUNDED|STATUS_ON_OBJECT_CLSN)) == 0) {
    if (std::abs(next_speed.x) <= 0.001) {
      next_speed.x = 0.0;
    }
    if (std::abs(next_speed.z) <= 0.001) {
      next_speed.z = 0.0;
    }
  }
  else {
    next_speed.y = 0.0;
    if ((player->prev_ground_flags & 0xc) == 0) {
      if (std::abs(next_speed.x) < 0.01) {
        next_speed.x = 0.0;
      }
      if (std::abs(next_speed.z) <= phys_params.run_accel * 0.9) {
        next_speed.z = 0.0;
      }
    }
  }

  player->relative_speed = next_speed;
  LOG_RELATIVE_SPEED(player->relative_speed);

  action_struct->rotation &= 0xFFFF;
  global_metric_struct->final_rotation &= 0xFFFF;
  LOG_PLAYER_ROTATION(action_struct->rotation);

  if ((action_struct->status_bitfield & (STATUS_GROUNDED|STATUS_ON_OBJECT_CLSN)) == 0) {
    player->cos_of_slope_normal = 1.0;
  }
  else {
    player->cos_of_slope_normal = -(glm::dot(player->ground_normal, gravity_direction));
  }
  
  if ((player->ground_flags & SURFACE_FLAG_STAIRS) != 0) {
    player->cos_of_slope_normal = 1.0;
  }
}



CL_ObjInfo *dyn_col_queue;
CL_ObjInfo *free_chunk_list;
NJS_OBJECT *PTR_0194a208;
CL_PolyInfo *free_poly_info_list_head;
int num_active_dynamic_collisions;
int num_dynamic_collisions;
std::vector<DynColInfo> dynamic_collision_list;
CL_ObjInfo free_chunk_list_mem[192];
CL_PolyInfo *collision_poly_info_array[128];

// WARNING: Globals starting with '_' overlap smaller symbols at the same address

// WARNING: Globals starting with '_' overlap smaller symbols at the same address



// WARNING: Globals starting with '_' overlap smaller symbols at the same address

LandTable *current_landtable_q;
int num_active_landtable_collisions;
int INT_0171caac;
COL *active_landtable_collision_list;
float land_col_radius = 400.0f;
int _DAT_01dda440 = 0;
float triangle_center_z;
float triangle_z_extent;


CL_PolyInfo * build_triangle_node_chain(CL_ObjInfo *chunk) {
  CL_PolyInfo *curr_list_tail;
  CL_PolyInfo *curr_poly;
  CL_PolyInfo **base_poly_ptr;
  CL_PolyInfo **start_poly_ptr;
  int poly_index;
  
  base_poly_ptr = &collision_poly_info_array[0];
  poly_index = 128;

  int start_index = 0;
  for (start_index = 0; start_index < 128; start_index++) {
    if (collision_poly_info_array[start_index] !=  NULL) {
      break;
    }
  }
  
  if (start_index < 128) {
    start_poly_ptr = &collision_poly_info_array[start_index];
    curr_poly = *start_poly_ptr;
      
    chunk->pri_start = curr_poly;
    do {
      curr_list_tail = start_poly_ptr[1];
      do {
        start_index++;
        if (start_index >= 128) {
          chunk->pri_end = curr_list_tail;
          return curr_poly;
        }
        curr_poly = collision_poly_info_array[start_index];
      } while (curr_poly == NULL);
        
      curr_list_tail->next = curr_poly;
      curr_poly->prev = curr_list_tail;
    } while(true);
  }
  
  chunk->pri_end = NULL;
  return NULL;    
}




CL_PolyInfo * allocate_triangle_node(float z_dist) {
  CL_PolyInfo **ppCVar1;
  
  CL_PolyInfo *new_node = free_poly_info_list_head;
  int index = std::clamp((static_cast<int>(z_dist) >> 4) + 64, 0, 127);
  
  if (free_poly_info_list_head->next == NULL) {
    return NULL;
  }
  
  CL_PolyInfo *node_mem = collision_poly_info_array[index * 2];
  ppCVar1 = &free_poly_info_list_head->next;
  free_poly_info_list_head = free_poly_info_list_head->next;
  *ppCVar1 = node_mem;
  
  if (node_mem != NULL) {
    node_mem->prev = new_node;
  }
  else {
    collision_poly_info_array[index * 2 + 1] = new_node;
  }
  collision_poly_info_array[index * 2] = new_node;
  new_node->prev = NULL;
  return new_node;
}

void insert_polygon(PolygonInfo& poly, float chunk_center_z) {
  float z_dist = poly.center.z - chunk_center_z;
  int index = std::clamp((static_cast<int>(z_dist) >> 4) + 64, 0, 127);
  sorted_polygon_info[index].push_back(poly);
}




bool process_mesh_vertices(MeshsetProcessStruct& process_struct, const glm::mat4x3& transform_matrix) {
  uint16_t element0 = process_struct.poly_ptr[0];
  uint16_t num_vrts = element0 & ~(NJD_TRIMESH_END);
  
  process_struct.num_vrts_to_process = std::min(num_vrts, (uint16_t)0x400);
  process_struct.poly_ptr++;
  
  for (int i = 0; i < process_struct.num_vrts_to_process; i++) {
    glm::vec3 vertex = process_struct.model->points[*process_struct.poly_ptr];
    glm::vec3 transformed_vrt = transform_matrix * glm::vec4(vertex, 1.0f);
    process_struct.vertices.push_back(transformed_vrt);
    process_struct.poly_ptr++;
  }
  
  return (element0 & NJD_TRIMESH_END) != 0;
}

int extract_triangle_data(StageCollisionInfo &clsn) {
  auto model = clsn.obj;
  glm::mat4x4 matrix(1.0f);
  matrix = glm::translate(matrix, model->pos);
  get_rotation_matrix_zyx(matrix, model->ang);
  matrix = glm::scale(matrix, model->scl);
  glm::mat4x3 transform_matrix(matrix);

  MeshsetProcessStruct mdl_process;
  mdl_process.model = model->getbasicdxmodel();

  for (int m = 0; m < mdl_process.model->nbMeshset; m++) {
    NJS_MESHSET_SADX *curr_meshset = &mdl_process.model->meshsets[m];
    mdl_process.poly_ptr = curr_meshset->meshes;
      
    for (int i = 0; i < curr_meshset->nbMesh; i++) {
      bool reverse = process_mesh_vertices(mdl_process, transform_matrix);
      for (int j = 0; j < mdl_process.num_vrts_to_process - 2; j++) {
        glm::vec3 v1 = mdl_process.vertices[j];
        glm::vec3 v2 = mdl_process.vertices[j + 1];
        glm::vec3 v3 = mdl_process.vertices[j + 2];
        glm::vec3 center = (v2 + v1 + v3) * (float)ONE_OVER_THREE;

        PolygonInfo poly;

        poly.vrt[0] = v1;      
        if (((j + reverse) & 1) == 0) {
          poly.vrt[1] = v2;
          poly.vrt[2] = v3;
        }
        else {
          poly.vrt[1] = v3;
          poly.vrt[2] = v2;
        }

        float max_z_extent = std::max({
          std::abs(v2.z - v1.z),
          std::abs(v3.z - v2.z),
          std::abs(v1.z - v3.z)});
        if (clsn.zelen < max_z_extent) {
          clsn.zelen = max_z_extent;
        }

        float max_len = std::max({
          glm::distance2(v1, center),
          glm::distance2(v2, center),
          glm::distance2(v3, center)});

        poly.center = center;
        poly.ndlenmax2 = max_len;
        
        insert_polygon(poly, clsn.center.z);
      }
      mdl_process.vertices.clear(); 
    }
  }

  for (auto& list : sorted_polygon_info) {
    for (const auto &poly : list | std::views::reverse) {
      clsn.polygons.push_back(poly);
    }
    list.clear();
  }
  return 1;
}

void list_ground_for_collision(csts &player_clsn) {
  float search_radius = glm::length(player_clsn.speed) + player_clsn.radius;
  
  for (StageCollisionInfo &stage_clsn : collision_info) {
    stage_clsn.active = (glm::distance(stage_clsn.center, player_clsn.position) < stage_clsn.radius + player_clsn.radius);
    if (stage_clsn.active) {
      stage_clsn.near_polys.clear();
      float min_z = player_clsn.position.z - stage_clsn.zelen - search_radius;
      float max_z = player_clsn.position.z + stage_clsn.zelen + search_radius;
      int start_index = 0;
      int end_index = stage_clsn.polygons.size() - 1;

      if (stage_clsn.polygons[start_index].center.z < min_z && max_z < stage_clsn.polygons[end_index].center.z) {
	do {
          start_index++;
          if (start_index > end_index) {
            break;
          }
	} while (stage_clsn.polygons[start_index].center.z <= min_z);
      }

      if (start_index > end_index || stage_clsn.polygons[start_index].center.z <= min_z) {
        while (min_z < stage_clsn.polygons[end_index].center.z) {
          auto& poly = stage_clsn.polygons[end_index];
	  float fVar1 = poly.ndlenmax2 + (search_radius * search_radius);
          float fVar2 = glm::distance2(poly.center, player_clsn.position);
          if (fVar2 <= fVar1) {
            stage_clsn.near_polys.push_back(&poly);
          }
          end_index--;
        }
      }
      else {
	do {
          if (max_z <= stage_clsn.polygons[start_index].center.z)
            break;
          auto& poly = stage_clsn.polygons[start_index];
	  float fVar1 = poly.ndlenmax2 + (search_radius * search_radius);
          float fVar2 = glm::distance2(poly.center, player_clsn.position);
          if (fVar2 <= fVar1) {
            stage_clsn.near_polys.push_back(&poly);
          }
	  start_index++;
	} while (start_index <= end_index);
      }
    }
  }
}

std::vector<CollisionValues> found_triangles;
int found_triangle_count;
int INT_01dd9470;


bool check_for_stage_collision(StageCollisionInfo &clsn, csts &ctp) {
  int found_triangle_count = 0;
  found_triangles.clear();
  float half_rad = ctp.radius * 0.5;
  float speed_magnitude = glm::length(ctp.speed);
  int poly_index = -1;
  for (auto poly : clsn.near_polys) {
    poly_index = poly_index + 1;
    
    static glm::vec3 poly_edges[2];

    poly_edges[0] = poly->vrt[1] - poly->vrt[0];
    poly_edges[1] = poly->vrt[2] - poly->vrt[0];
    // std::println("BEFORE");
    // std::print("Polygon(({:9f}, {:9f}, {:9f}), ", 0.0, 0.0, 0.0);
    // std::print("({:9f}, {:9f}, {:9f}), ", poly_edges[0].x, poly_edges[0].y, poly_edges[0].z);
    // std::println("({:9f}, {:9f}, {:9f}))", poly_edges[1].x, poly_edges[1].y, poly_edges[1].z);

    glm::vec3 player_clsn_speed = ctp.speed;
    glm::vec3 player_clsn_pos = ctp.position - poly->vrt[0]; //everything is translated by v1

    glm::mat3 transform_matrix(1.0f);
    glm::vec3 tri_norm = get_normal(poly_edges[1], poly_edges[0], {0, 0, 0});
    glm::vec3 poly_norm = (glm::length(tri_norm) == 0.0f) ? glm::vec3(0, 1, 0) : glm::normalize(tri_norm);
    //std::println("NORM: {{{:9f}, {:9f}, {:9f}}}", poly_norm.x, poly_norm.y, poly_norm.z);

    bam_t rot_x, rot_y;
    if (0.99996f < poly_norm.y ||
	(std::abs(poly_norm.z) < 0.002f && std::abs(poly_norm.x) < 0.002f && 0.0f < poly_norm.y)) {
      rot_x = 0;
      rot_y = 0;
    }
    else if (poly_norm.y < -0.99996f ||
	     (std::abs(poly_norm.z) < 0.002f && std::abs(poly_norm.x) < 0.002f && 0.0f > poly_norm.y)) {
      rot_x = -0x8000;
      rot_y = -0x8000;
    }
    else {
      rot_x = -njArcCos(poly_norm.y);
      rot_y = -njArcTan2(poly_norm.x, poly_norm.z);
    }

    matrix_transform_rotate_x(transform_matrix, rot_x);
    matrix_transform_rotate_y(transform_matrix, rot_y);

    poly_edges[0] = transform_matrix * poly_edges[0];
    poly_edges[1] = transform_matrix * poly_edges[1];
    player_clsn_pos = transform_matrix * player_clsn_pos;
    player_clsn_speed = transform_matrix * player_clsn_speed;

    float net_displacement = 0.0f;
    glm::vec3 test_pos = player_clsn_pos;
    glm::vec3 pos_increment = half_rad * safe_normalize(player_clsn_speed);
    // std::println("AFTER");
    // std::print("Polygon(({:9f}, {:9f}, {:9f}), ", 0.0, 0.0, 0.0);
    // std::print("({:9f}, {:9f}, {:9f}), ", poly_edges[0].x, poly_edges[0].y, poly_edges[0].z);
    // std::println("({:9f}, {:9f}, {:9f}))", poly_edges[1].x, poly_edges[1].y, poly_edges[1].z);
    //std::println("TRI CENTER: {{{:9f}, {:9f}, {:9f}}}", poly->center.x, poly->center.y, poly->center.z);

  try_again:
    bool missed_poly = net_displacement >= speed_magnitude;
    if (missed_poly)
      test_pos = player_clsn_pos + player_clsn_speed;
    if (ctp.radius < std::abs(test_pos.y)) {
    take_qstep:
      if (missed_poly)
        continue;      
      test_pos += pos_increment;
      net_displacement += half_rad;
      goto try_again;
    }

    glm::vec2 A(poly_edges[0].x, poly_edges[0].z);
    glm::vec2 B(poly_edges[1].x, poly_edges[1].z);
    glm::vec2 C(0.0f, 0.0f);
    glm::vec2 P(test_pos.x, test_pos.z);

    float area1 = cross2D(P - A, B - A);
    float area2 = cross2D(P - B, C - B);
    float area3 = cross2D(P - C, A - C);

    if ((area3 * area1 < 0.0) || (area2 * area1 < 0.0) ||
        (area2 * area3 < 0.0))
      goto take_qstep;

    CollisionValues vals;

    // if (std::bit_cast<uint32_t >(ctp.position.x) == 0xC4254395) {
    //   std::println("yooo");
    // }
    vals.unk50 = player_clsn_pos.y;
    vals.unk54 = player_clsn_pos.y + player_clsn_speed.y;

    vals.normal  = poly_norm;
    vals.normal2 = poly_norm;

    gen_x_and_z_rot_from_normal(vals.normal2, vals.rotx, vals.rotz);
    
    transform_matrix = glm::mat4x3(glm::transpose(get_inverse(glm::mat4(glm::transpose(transform_matrix)))));

    //print_mat(transform_matrix);
    vals.onpoly  = transform_matrix * glm::vec3(player_clsn_pos.x, 0.0f, player_clsn_pos.z) + poly->vrt[0];
    vals.pshbk   = transform_matrix * glm::vec3(player_clsn_pos.x, ctp.radius, player_clsn_pos.z) + poly->vrt[0];
    vals.anaspdh = transform_matrix * glm::vec3(player_clsn_speed.x, 0.0f, player_clsn_speed.z);
    vals.anaspdv = transform_matrix * glm::vec3(0.0f, player_clsn_speed.y, 0.0f);
    
    
    found_triangle_count++;
    found_triangles.push_back(vals);

    if (found_triangle_count == 0x80)
      break;
  }

  if (found_triangle_count < 1) {
    return false;
  }
  
  int min_idx = 0;
  float field54_min = found_triangles[0].unk54;

  for (int i = 1; i < found_triangle_count; i++) {
    if (found_triangles[i].unk54 < field54_min) {
      field54_min = found_triangles[i].unk54;
      min_idx = i;
    }
  }

  const CollisionValues &selected_tri = found_triangles[min_idx];
  
  ctp.selected_nmb = min_idx;
  ctp.find_count = found_triangle_count;
  ctp.rotx = selected_tri.rotx;
  ctp.rotz = selected_tri.rotz;
  ctp.normal = selected_tri.normal;
  ctp.normal2 = selected_tri.normal2;
  ctp.anaspdh = selected_tri.anaspdh;
  LOG_ANASPDH(ctp.anaspdh);
  ctp.anaspdv = selected_tri.anaspdv;
  LOG_ANASPDV(ctp.anaspdv);

  if (found_triangle_count == 1) {
    ctp.onpoly = selected_tri.onpoly;
    ctp.pshbk = selected_tri.pshbk;
    LOG_COLLISION_PSHBK(ctp.pshbk);
  }
  else {
    ctp.onpoly = found_triangles[0].onpoly;
    ctp.pshbk = found_triangles[0].pshbk;
    LOG_COLLISION_PSHBK(ctp.pshbk);

    for (int i = 1; i < found_triangle_count; i++) {
      ctp.onpoly += found_triangles[i].onpoly;
      ctp.pshbk += found_triangles[i].pshbk;
      LOG_COLLISION_PSHBK(ctp.pshbk);
    }
    double scl = (1.0 / (double)(found_triangle_count));
    ctp.onpoly *= (float)scl;
    ctp.pshbk *= (float)scl;
    LOG_COLLISION_PSHBK(ctp.pshbk);
  }
  return true;
}

bool resolve_wall_collision(taskwk *action_struct, motionwk *global_metric_struct, playerwk *player, csts& collision_status) {  
  if (collision_status.find_count != 0) {
    float min_distance = 1000.0f;
    int min_distance_index = -1;
    int num_distinct_triangles = 0;

    for (int i = 0; i < collision_status.find_count; i++) {
      const auto &curr_tri = found_triangles[i];
      
      float distance = glm::distance(collision_status.position, curr_tri.pshbk);
      const glm::vec3 &norm = curr_tri.normal2;

      bam_t angle = BAM_angle_between_vectors(collision_status.t_normal, norm);

      if (angle > 0x2C00 &&
          glm::dot(curr_tri.normal2, gravity_direction) >= glm::dot(collision_status.t_normal, gravity_direction)) {
      
	glm::vec3 speed_dir = safe_normalize(collision_status.speed);
        
	if ((angle < 0x7000) && (glm::dot(speed_dir, norm) < 0.0)) { //moving into the triangle
	  if ((min_distance_index == -1) || (glm::dot(curr_tri.normal2, found_triangles[i].normal2)) < 1.0) {
            num_distinct_triangles++;
	  }
	  if (distance < min_distance) {
            min_distance_index = i;
            min_distance = distance;
	  }
	}
      }
    }
    
    if (num_distinct_triangles > 0) {
      if (phys_params.height < base_params.height) {
        collision_status.speed = {0.0, 0.0, 0.0};
        LOG_COLLISION_SPEED(collision_status.speed);
        global_metric_struct->global_speed = {0.0, 0.0, 0.0};
        return true;
      }
      //TODO: check if there are double/float inconsistencies here
      float clamped_distance = min_distance;
      float speed_magnitude = glm::length(collision_status.speed);
      if (clamped_distance < speed_magnitude) {
        collision_status.speed = (speed_magnitude == 0.0) ? glm::vec3(0.0f) : (clamped_distance * glm::normalize(collision_status.speed));
	LOG_COLLISION_SPEED(collision_status.speed);
        return true;
      }
    }
  }
  return false;
}


void align_character_to_ground_surface(taskwk *action_struct, csts *collision, playerwk *player, uint32_t flags) {
  float fVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  float fVar4;
  glm::vec3 norm;

  if (((glm::dot(collision->normal2, gravity_direction) <
        glm::dot(collision->t_normal, gravity_direction)) ||
       ((player->status_bitfield & STATUS_GROUNDED) == 0)) ||
      (player->status_bitfield & STATUS_LOOP_SPEED)) {
    action_struct->rotation.x = collision->rotx;
    action_struct->rotation.z = collision->rotz;
    LOG_PLAYER_ROTATION(action_struct->rotation);
    return;
  }
  
  norm = collision->normal2;
  transform_vector_to_local_rotation(norm, action_struct);
  
  fVar4 = norm.z * norm.z + norm.x * norm.x;
  if (fVar4 <= 0.0) {
    fVar4 = 0.0;
  }
  
  norm.x = std::sqrt(fVar4);
  
  uVar2 = njArcTan2(norm.x, norm.y);
  if (0x8000 < uVar2) {
    uVar2 = 0x10000 - uVar2;
  }
  
  if ((flags & SURFACE_FLAG_ACCELERATE) == 0) {
    if (phys_params.dash_speed <= player->relative_speed.x) goto LAB_00464b25;

    if (phys_params.rush_speed <= player->relative_speed.x) {
      if (0x2000 < uVar2) {
        uVar2 = 0x2000;
      }
      goto LAB_00464b25;
    }
    
    if (phys_params.run_speed <= player->relative_speed.x) {
      if (0x1500 < uVar2) {
        uVar2 = 0x1500;
      }
      goto LAB_00464b25;
    }
    
    if (phys_params.jog_speed <= player->relative_speed.x) {
      if (0x1000 < uVar2) {
        uVar2 = 0x1000;
      }
      goto LAB_00464b25;
    }
  }
  uVar2 = 0x400;
  
 LAB_00464b25:
  action_struct->rotation.x = character_rotate(collision->rotx, action_struct->rotation.x, uVar2);
  action_struct->rotation.z = character_rotate(collision->rotz, action_struct->rotation.z, uVar2);
  LOG_PLAYER_ROTATION(action_struct->rotation);
}



void apply_ground_physics_modifiers(uint32_t ground_flags, playerwk *player, taskwk *action_struct) {
  float fVar1;
  
  player->ground_flags |= ground_flags;
  bool uVar4 = player->top_surface_flags & SURFACE_FLAG_WATER;
  
  if (!uVar4 || (player->top_surface_dist <= phys_params.height + action_struct->position.y)) {
    if (((player->top_surface_flags & SURFACE_FLAG_WATER_NO_ALPHA) == 0) ||
	(player->top_surface_dist <= phys_params.height + action_struct->position.y)) {
      if (uVar4)
        goto finish;

      phys_params.air_resist.y = base_params.air_resist.y;
      fVar1 = base_params.run_accel;
    }
    else {
      phys_params.weight *= 0.6;
      phys_params.air_resist.y = base_params.air_resist.y + base_params.air_resist.y;
      fVar1 = base_params.run_accel * 0.45;
    }
  }
  else {
    phys_params.weight *= 0.45;
    phys_params.air_resist.y = base_params.air_resist.y * 1.5f;
    fVar1 = base_params.run_accel * 0.65f;
  }
  phys_params.run_accel = fVar1;
  
 finish:
  if (ground_flags & SURFACE_FLAG_UNK8) {
    player->braking_efficiency = 0.15f;
  }
  else if (ground_flags & SURFACE_FLAG_UNK4) {
    player->braking_efficiency = 0.1f;
  }
  else if (ground_flags & SURFACE_FLAG_UNK10) {
    player->braking_efficiency = 0.5f;
  }
  else if (ground_flags & SURFACE_FLAG_UNK200000) {
    player->braking_efficiency = 1.5f;
  }
  else {
    player->braking_efficiency = 1.0f;
  }
}

// WARNING: Unknown calling convention

bool rays_nearly_parallel(const Ray& r1, const Ray& r2) {
  return (0.975f < std::abs(glm::dot(r1.direction, r2.direction) /
                            (glm::length(r1.direction) * glm::length(r2.direction))));
}

float vector_distance_to_point(const Ray &ray, const glm::vec3 &point, glm::vec3 &vec_out) {
  float fVar3 = glm::dot(point - ray.point, ray.direction) / glm::length2(ray.direction);

  vec_out = ray.point + (fVar3 * ray.direction);

  float dist = glm::distance2(point, ray.point);
  return (dist < 0.025) ? 0 : std::sqrt(dist);
}

float distance_point_to_line(const Ray& ray, const glm::vec3& point, glm::vec3& vec_out) {

  float fVar3 = glm::dot(point, ray.direction) - glm::dot(ray.point, ray.direction);
  float fVar4 = glm::dot(ray.direction, ray.direction);
  
  float fVar1 = -fVar3 / fVar4;
  vec_out = point + (fVar1 * ray.direction);
  
  return (1.0f / std::sqrt(fVar4)) * std::abs(fVar3);
}

float distance_point_to_line(const Ray& ray, const glm::vec3& point) {

  float fVar3 = glm::dot(point, ray.direction) - glm::dot(ray.point, ray.direction);
  return (1.0f / glm::length(ray.direction)) * std::abs(fVar3);
}

float shortest_ray_between(const Ray& param_1, const Ray& param_2, Ray& param_3) {
  if (rays_nearly_parallel(param_1, param_2)) {
    param_3.point = {0.0f, 0.0f, 0.0f};
    param_3.direction = {0.0f, 0.0f, 0.0f};
    return distance_point_to_line(param_1, param_2.point);
  }

  auto& d1 = param_1.direction;
  auto& d2 = param_2.direction;
  auto& p1 = param_1.point;
  auto& p2 = param_2.point;

  glm::vec3 c = glm::cross(d2, d1);

  float p1Dd1 = glm::dot(p1, d1);
  float p2Dd2 = glm::dot(p2, d2);
  float p1Dc = glm::dot(p1, c);

  glm::vec3 cXd2 = glm::cross(c, d2);
  glm::vec3 d1Xc = glm::cross(d1, c);

  param_3.point = ((p1Dd1 * cXd2) + (p2Dd2 * d1Xc) + (p1Dc * c)) / glm::dot(c, c);
  param_3.direction = c;
  return 0.0f;
}


float resolve_corner_collision(motionwk *global_metric_struct, playerwk *player, csts& level_collision, uint32_t flags) {
  float min_quantity = 1000.0f;
  int min_quantity_idx = -1;
  int some_counter = 0;
  
  for (int i = 0; i < level_collision.find_count; i++) {
    const CollisionValues& curr_triangle = found_triangles[i];
    float curr_dist = glm::distance(level_collision.position, curr_triangle.pshbk);
    bam_t angle_delta = BAM_angle_between_vectors(level_collision.t_normal, curr_triangle.normal2);

    if ((angle_delta > 0x2C00) && (level_collision.t_normal.y >= curr_triangle.normal2.y)) {
      if (angle_delta < 0x7000) {
        glm::vec3 speed_dir = safe_normalize(level_collision.speed);
        float fVar3 = glm::dot(speed_dir, curr_triangle.normal2);
        if (fVar3 < 0.0f) {
          if (-BAM_cos(0x600) <= fVar3) {
            if (glm::dot(level_collision.speed, curr_triangle.normal2) >= -4.5f) continue;
          }
          some_counter++;
          if (curr_dist < min_quantity) {
            min_quantity = curr_dist;
            min_quantity_idx = i;
          }
        }
      }
    }
  }
  if (some_counter > 0) {
    float clsn_speed = glm::length(level_collision.speed);
    if ((base_params.height <= phys_params.height) || (flags & SURFACE_FLAG_DYNAMIC)) {
      if ((min_quantity < clsn_speed) && ((player->prev_ground_flags & SURFACE_FLAG_STAIRS) == 0)) {
        if (glm::length(level_collision.anaspdh) == 0.0) {
          level_collision.anaspdh = {0.0f, 0.0f, 0.0f};
          LOG_ANASPDH(level_collision.anaspdh);
          return 0.0f;
        }
          
        auto& best_tri = found_triangles[min_quantity_idx];

        level_collision.anaspdh += level_collision.anaspdv;
        LOG_ANASPDH(level_collision.anaspdh);
        player->wall_normal = best_tri.normal2;
          
        float speed_magnitude = glm::length(global_metric_struct->global_speed);
        if (speed_magnitude != 0.0) {
          glm::vec3 local_45c = glm::cross(player->wall_normal, level_collision.anaspdh);
          if (glm::length(local_45c) == 0.0) {
            local_45c = level_collision.t_normal;
          }
          else {
	    local_45c = glm::normalize(local_45c);
          }

          Ray r1 = {level_collision.pshbk, local_45c};
          Ray r2 = {best_tri.onpoly, best_tri.normal2};
          Ray shortest_ray;

          shortest_ray_between(r1, r2, shortest_ray);

          glm::vec3 anaspdh_norm = safe_normalize(level_collision.anaspdh);

          if (glm::dot(anaspdh_norm, shortest_ray.direction) < 0.0f) {
	    shortest_ray.direction *= -1;
          }

          global_metric_struct->global_speed = speed_magnitude * shortest_ray.direction;
          level_collision.anaspdh = global_metric_struct->global_speed;
          LOG_ANASPDH(level_collision.anaspdh);
          return level_collision.anaspdh.y;
        }
      }
    }
    else {
      level_collision.anaspdh = {0.0f, 0.0f, 0.0f};
      LOG_ANASPDH(level_collision.anaspdh);
      global_metric_struct->global_speed = {0.0f, 0.0f, 0.0f};
    }
  }
  return 0.0f;
}

void resolve_ground_collision(taskwk *action_struct, motionwk *global_metric_struct, playerwk *player) {
  csts &player_clsn = player->level_collision;
  
  short prev_status_bitfield = player->status_bitfield;
  player->status_bitfield = action_struct->status_bitfield;
  action_struct->status_bitfield &= ~STATUS_GROUNDED;
  int local_384 = 0;
  uint32_t uVar12;

  glm::mat3 local_to_global = get_local_to_global_matrix(action_struct->rotation);

  player_clsn.rotx = action_struct->rotation.x;
  player_clsn.rotz = action_struct->rotation.z;
  player_clsn.t_normal = local_to_global * glm::vec3(0, 1, 0); //points "up" relative to sonic

  glm::vec3 ground_correction(0, phys_params.height * 0.5f, 0);
  glm::vec3 scaled_normal = local_to_global * ground_correction;
  
  apply_ground_correction(player_clsn, player, global_metric_struct->global_speed, ground_correction);
  glm::vec3 global_correction = local_to_global * ground_correction;

  player_clsn.position = action_struct->position + global_correction;
  LOG_COLLISION_POS(player_clsn.position);
  player_clsn.radius = phys_params.height * 0.5f;
  player_clsn.speed = global_metric_struct->global_speed + player->impulse;
  LOG_COLLISION_SPEED(player_clsn.speed);

  glm::vec3 local_338 = action_struct->position;

  list_ground_for_collision(player_clsn);

  int iVar10 = 0;
  bool update_model = false;
  bool hit_wall = false;
  NJS_OBJECT* next_object = NULL;
  int wall_hit_index = 0;
  int num_intersections = 0;
  int i = 0;

  std::vector<StageCollisionInfo*> hit_collisions;
  for (StageCollisionInfo &clsn : collision_info) {
    if (clsn.active) {
      if ((0.0f < player_clsn.radius) && check_for_stage_collision(clsn, player_clsn)) { //if we intersect the collision
	//TODO: this depends on if sonic is grounded or not, but we dont care about ungrounded
	if (resolve_wall_collision(action_struct, global_metric_struct, player, player_clsn)) {
          wall_hit_index = num_intersections;
          hit_wall = true;
	}
      }
      num_intersections++;
      hit_collisions.push_back(&clsn);
    }
  }
    
  std::vector<StageCollisionInfo*> sorted_collisions(num_intersections);
  if (num_intersections != 0) {
    if (hit_wall) {
      sorted_collisions[0] = hit_collisions[wall_hit_index];
    }

    int base_index = hit_wall; // 0 or 1
    for (int i = num_intersections - 1; i >= 0; i--) {
      if (hit_wall && (wall_hit_index == i)) {
	hit_wall = false;
      }
      else if (player->landtable_entry == hit_collisions[i]->obj) { //the model of the collision we are on
	sorted_collisions.back() = hit_collisions[i];
      }
      else {
	sorted_collisions[base_index++] = hit_collisions[i];
      }
    }
    
    //TODO: if sonic is standing on mobile collision

    player_clsn.position = action_struct->position + global_correction;
    LOG_COLLISION_POS(player_clsn.position);
    player_clsn.speed = global_metric_struct->global_speed + player->impulse;
    LOG_COLLISION_SPEED(player_clsn.speed);
    //player->ground_obj_ptr = NULL;

    int iVar7;

    for (int i = 0; i < num_intersections; i++) {
      auto current_clsn = sorted_collisions[i];
          
      if ((0.0f < player_clsn.radius) && check_for_stage_collision(*current_clsn, player_clsn)) {
        bam_t angle_delta = BAM_angle_between_vectors(player_clsn.t_normal, player_clsn.normal2);
            
        if ((action_struct->status_bitfield & STATUS_ON_OBJECT_CLSN) ||
            (current_clsn->flags & (SURFACE_FLAG_CANNOT_LAND|SURFACE_FLAG_NO_FOG)) ||
            ((angle_delta > 0x2C00) && (glm::dot(gravity_direction, player_clsn.t_normal) <= glm::dot(gravity_direction, player_clsn.normal2))) ||
            ((prev_status_bitfield & (STATUS_GROUNDED|STATUS_ON_OBJECT_CLSN)) && !(player->status_bitfield & (STATUS_GROUNDED|STATUS_ON_OBJECT_CLSN))) ||
	    ((0.0f < glm::dot(gravity_direction, player_clsn.normal2)) && ((player->status_bitfield & (STATUS_GROUNDED|STATUS_ON_OBJECT_CLSN)) == 0))) {
          uVar12 = current_clsn->flags;
        }
        else if ((player->relative_speed.y <= 0.005f) ||
                 ((0.0f < player->relative_speed.y) && !(player->status_bitfield & (STATUS_GROUNDED|STATUS_ON_OBJECT_CLSN)))) {
          next_object = current_clsn->obj;
          update_model = true;
          int corner_result = resolve_corner_collision(global_metric_struct, player, player_clsn, current_clsn->flags);
          int next_384 = local_384;

          if (corner_result != 0) {
            next_384 = corner_result;
            if (local_384 != 0) {
              next_384 = local_384;
              if (corner_result == 2) {
		next_384 = corner_result;
              }
            }
          }

          local_384 = next_384;
              
          bam_t rot_x, rot_z;
          gen_x_and_z_rot_from_normal(player_clsn.normal2, rot_x, rot_z);
              
          if ((global_metric_struct->global_speed.x != 0) ||
              (global_metric_struct->global_speed.z != 0) ||
              ((player->status_bitfield & STATUS_GROUNDED) == 0) ||
              (glm::dot(gravity_direction, player_clsn.normal2) < glm::dot(gravity_direction, player_clsn.t_normal))) {
            bam_t rot_delta = std::abs(rot_z - action_struct->rotation.z);
                
            if (0x4000 < rot_delta) {
              rot_z -= 0x8000;
            }
            if (player_clsn.normal2.y <= 0.0) {
              if (std::abs(rot_z) < 0x4000) {
                rot_x = 0x8000 - rot_x;
              }
            }
                
            align_character_to_ground_surface(action_struct, &player_clsn, player, current_clsn->flags);
          }
              
          if (local_384 == 0) {
            glm::mat3 transform_matrix = get_local_to_global_matrix(action_struct->rotation);

            rot_x = action_struct->rotation.x;
            rot_z = action_struct->rotation.z;

            player_clsn.t_normal = transform_matrix * glm::vec3(0, 1, 0);

            ground_correction = {0.0f, phys_params.height * 0.5f, 0.0f};
	    scaled_normal = transform_matrix * ground_correction;
            apply_ground_correction(player_clsn, player, global_metric_struct->global_speed, ground_correction);
          }
              
          global_metric_struct->final_rotation.x = rot_x;
          global_metric_struct->final_rotation.z = rot_z;

          player->ground_normal = player_clsn.normal2;
              
          if (glm::length(player_clsn.anaspdh) <= CONST_4_1) {
            player_clsn.speed = glm::vec3(0.0f);
            LOG_COLLISION_SPEED(player_clsn.speed);
          }
          else {
            player_clsn.anaspdh = safe_normalize(player_clsn.anaspdh);
            LOG_ANASPDH(player_clsn.anaspdh);
            float next_len = glm::length(player_clsn.speed) - CONST_4_1;
		
            StageCollisionInfo *tmp = sorted_collisions[num_intersections - 1];
            sorted_collisions[num_intersections - 1] = current_clsn;
            sorted_collisions[i] = tmp;
            current_clsn = tmp;
            i = -1; //we reset the loop here for some reason

            player_clsn.speed = next_len * player_clsn.anaspdh;
            LOG_COLLISION_SPEED(player_clsn.speed);
            
            player_clsn.anaspdh.x *= CONST_4_1;
            player_clsn.anaspdh.y *= CONST_4_1;
            player_clsn.anaspdh.z *= CONST_4_1;
            LOG_ANASPDH(player_clsn.anaspdh);
          }

          player_clsn.position = player_clsn.anaspdh + player_clsn.pshbk;
          LOG_COLLISION_POS(player_clsn.position);

          Ray local_320(found_triangles[player_clsn.selected_nmb].onpoly, player_clsn.t_normal);

	  glm::vec3 local_32c;
          distance_point_to_line(local_320, player_clsn.position, local_32c);
          player_clsn.position = local_32c + scaled_normal;
          LOG_COLLISION_POS(player_clsn.position);

          //player->ground_obj_ptr = NULL;
          //TODO: different if ground_obj not NULL

          //pFVar5 = local_364;
          glm::vec3 displacement = player_clsn.position - scaled_normal;

          float fVar13 = glm::distance(displacement, action_struct->position);
              
          if (((player->relative_speed.x != 0.0) ||
               (((player->relative_speed).z != 0.0 || (1.0 < fVar13)))) &&
              (0.0001 < fVar13)) {
            action_struct->position = displacement;
            LOG_PLAYER_POSITION(action_struct->position);
          }
              
          action_struct->status_bitfield |= STATUS_GROUNDED;
          apply_ground_physics_modifiers(current_clsn->flags, player, action_struct);
        }
      }
    }
        
    if (update_model) {
      player->landtable_entry = next_object;
      action_struct->position += player_clsn.speed;
      LOG_PLAYER_POSITION(action_struct->position);
      return;
    }    
      
    if (((player->status_bitfield & STATUS_GROUNDED) && ((player->status_bitfield & STATUS_DISABLE_CONTROL) == 0)) &&
        (ignore_input(player, action_struct) || (current_input.analog_magnitude <= 0.9 && (player->no_input_timer == 0))) &&
        ((player->relative_speed.y <= 0.0 && ((player->relative_speed).x <= (player->physics).run_speed)) &&
         (0.7f < player->cos_of_slope_normal))) {
      action_struct->position -= (0.5f * global_metric_struct->global_speed);
      LOG_PLAYER_POSITION(action_struct->position);
      global_metric_struct->global_speed = {0.0f, 0.0f, 0.0f};
      apply_ground_physics_modifiers(0, player, action_struct);
      return;
    }

    action_struct->position += player_clsn.speed;
    LOG_PLAYER_POSITION(action_struct->position);
    apply_ground_physics_modifiers(0, player, action_struct);
    return;
  }
  
}


// WARNING: Unknown calling convention

void bounce_update_q(taskwk *action_struct, motionwk *global_metric_struct, playerwk *player) {
  player->wall_normal = {0.0, 0.0, 0.0};
  resolve_ground_collision(action_struct, global_metric_struct, player);
}





void character_reset_data(playerwk *player, motionwk *global_metric_struct, taskwk *action_struct) {
  //action_struct->field1_0x1 = 0;
  action_struct->status_bitfield &= 0xEFC7;
  global_metric_struct->applied_force = {0.0, 0.0, 0.0};
  player->relative_force = {0.0, 0.0, 0.0};
  player->impulse = {0.0, 0.0, 0.0};
  // *(undefined4 *)&player->field_0x38 = 0;
  
//   if (player->no_input_timer < 1) {
//     player->no_input_timer = 0;
//   }
//   else {
//     player->no_input_timer -= 1;
//   }

//   if (player->dizzy_timer < 1) {
//     player->dizzy_timer = 0;
//   }
//   else {
//     player->dizzy_timer -= 1;
//   }

//   FUN_00459ed0(player->player_num);
//   player->field20_0x1e = 0;
//   if ((((player->character_id == 4) && ((player->upgrade_bitfield & 0x2000) != 0))
//        || (player->character_id2 == 0x10)) ||
//       ((level_complete == true || ((*(ushort *)&player->field_0x10 & 0x4000) != 0)))) {
//     *(undefined2 *)&player->field_0x16 = 0;
//   }
//   else if ((*(uint32_t *)&player->field_0x1b8 & 0x2002) == 0) {
//     *(undefined2 *)&player->field_0x16 = 0;
//   }
//   else {
//     local_c.z = (float)extraout_ST0;
//     local_c.x = (float)extraout_ST0;
//     local_c.y = phys_params.eyes_height;
//     transform_vector_to_global_rotation(&local_c,action_struct);
//     local_c.y = action_struct->position.y + local_c.y;
//     if (local_c.y < player->ceiling_height == (local_c.y == player->ceiling_height))
//       {
// 	*(undefined2 *)&player->field_0x16 = 0;
//       }
//     else {
//       *(short *)&player->field_0x16 = *(short *)&player->field_0x16 + 1;
//       if ((*(short *)&player->field_0x16 == 0x474) &&
//           (ptVar2 = object_master_allocate(BreathCounterP_update,0,"BreathCounterP"), ptVar2 != NULL)
//         ) {
//         pbVar3 = (byte *)custom_data_allocate();
//         if (pbVar3 == NULL) {
//           object_delete(ptVar2);
//         }
//         else {
//           ptVar2->custom_data = pbVar3;
//           *pbVar3 = player->player_num;
//         }
//       }
//     }
//   }
//   DAT_01a5a23c = 0;
//   *(undefined4 *)&player->field_0xa8 = 0;
//   *(undefined4 *)&player->field_0xac = 0;
//   if (player->selected_b_action == 0x32) {
//     player->selected_b_action = 0;
//   }
//   pbVar3 = &action_struct->collision_data->collision_array->push;
//   *pbVar3 = *pbVar3 & 0x8f;
//   return;
}


// undefined4 collision_init_q(task *task_struct,CollisionElement *collision_element_array,int num_elements, char id)

// {
//   CollisionData *dest;
//   undefined4 *dest_00;
//   undefined4 *puVar1;
//   undefined4 *puVar2;
//   size_t count;
//   int in_stack_00000014;
//   void *in_stack_0000001c;
//   undefined2 in_stack_00000020;
//   byte in_stack_00000024;
//   CollisionElement *temp_83f72ec7313;
  
//   if (task_struct->action_struct != NULL) {
//     puVar1 = (undefined4 *)(*memory_manager->malloc)(0xac,"..\\..\\src\\c_colli.c",0x32e);
//     dest = (CollisionData *)(puVar1 + 1);
//     *puVar1 = 0x12345678;
//     _memset(dest,0,0xa8); //allocate new collision data
//     if (dest != NULL) {
//       count = num_elements * 0x30;
//       puVar2 = (undefined4 *)(*memory_manager->malloc)(count + 4,"..\\..\\src\\c_colli.c",0x334);
//       dest_00 = puVar2 + 1;
//       *puVar2 = 0x12345678;
//       _memset(dest_00,0,count); // allocate collision array
//       if (dest_00 != NULL) {
//         _memcpy(dest_00,collision_element_array,count);
//         dest->flag |= 0x8000;
//         dest->collision_array = dest_00;
//         if (((id == 2) || (id == 3)) || (id == 7)) {
//           dest->flag |= 0x40;
//         }
//         dest->id = id;
//         dest->count = num_elements;
//         task_struct->action_struct->collision_data = dest;
//         dest->collision_owner = task_struct;
//         collision_init_things(task_struct);
//         FUN_00486240(task_struct);
//         return 1;
//       }
//       FUN_00486430();
//     }
//   }
//   return 0;
// }

glm::vec3 collision_get_collision_position(taskwk *target_action_struct, CollisionElement *target_collision) {
  if (target_collision->attr & COLLISION_FLAG_NOT_OFFSET) {
    return target_collision->center;
  }

  if (target_collision->attr & COLLSION_FLAG_NO_ROTATIONS) {
    return target_collision->center + target_action_struct->position;
  }

  glm::mat4 transform_matrix = glm::translate(target_action_struct->position);

  if (target_collision->attr & COLLISION_FLAG_YZX) {
    get_rotation_matrix_yzx(transform_matrix, target_action_struct->rotation);
  }
  else {
    get_rotation_matrix_zxy(transform_matrix, target_action_struct->rotation);
  }
  
  return transform_matrix * glm::vec4(target_collision->center, 1.0f);
}

glm::vec3 collision_get_up_vector(CollisionElement *collision_element, taskwk *action_struct) {
  glm::mat4 transform_matrix = glm::translate(action_struct->position);
  
  if ((collision_element->attr & COLLISION_FLAG_YZX) == 0) {
    if (((collision_element->attr & COLLISION_FLAG_NOT_OFFSET) == 0) &&
        ((collision_element->attr & COLLSION_FLAG_NO_ROTATIONS) == 0)) {
      get_rotation_matrix_zxy(transform_matrix, action_struct->rotation);
    }
    get_rotation_matrix_zxy(transform_matrix, collision_element->rotation);
  }
  else {
    if (((collision_element->attr & COLLISION_FLAG_NOT_OFFSET) == 0) &&
        ((collision_element->attr & COLLSION_FLAG_NO_ROTATIONS) == 0)) {
      get_rotation_matrix_yzx(transform_matrix, action_struct->rotation);
    }
    get_rotation_matrix_yzx(transform_matrix, collision_element->rotation);
  }
  
  return glm::mat3(transform_matrix) * glm::vec3(0, 1, 0);
}


// void FUN_0047ec50(task *obj1, CollisionElement *obj1_collision, task *obj2, CollisionElement *obj2_collision) {
//   CollisionData *obj1_collision_data = obj1->action_struct->collision_data;
//   CollisionData *obj2_collision_data = obj2->action_struct->collision_data;
  
//   short obj1_collision_idx = (obj1_collision - obj1_collision_data->collision_array) / sizeof(CollisionElement);
//   short obj2_collision_idx = (obj2_collision - obj2_collision_data->collision_array) / sizeof(CollisionElement);

//   if (((obj1_collision->attr & 8) == 0) && ((obj2_collision->attr & 4) == 0)) {
//     obj1_collision_data->flag |= 1;
//     for (auto& hit : obj1_collision_data->collision_hits) {
//       if (hit.hit_num == -1) {
//         obj1_collision_data->hit_count++;
//         hit.my_num = obj1_collision_idx;
//         hit.hit_num = obj2_collision_idx;
//         hit.entity_ptr = obj2;
//         break;
//       }
//       obj1_collision_data->colliding_object = obj2_collision_data;
//       obj1_collision_data->hit_num = obj2_collision_idx;
//       obj1_collision_data->my_num = obj1_collision_idx;
//     }
//   }

//   if (((obj2_collision->attr & 8) == 0) && ((obj1_collision->attr & 4) == 0)) {
//     obj2_collision_data->flag |= 1;
//     for (auto& hit : obj2_collision_data->collision_hits) {
//       if (hit.hit_num == -1) {
//         obj2_collision_data->hit_count++;
//         hit.my_num = obj2_collision_idx;
//         hit.hit_num = obj1_collision_idx;
//         hit.entity_ptr = obj1;
//         break;
//       }
//       obj2_collision_data->colliding_object = obj1_collision_data;
//       obj2_collision_data->hit_num = obj1_collision_idx;
//       obj2_collision_data->my_num = obj2_collision_idx;
//     }
//   }
// }



// void FUN_00480c50(task *obj1, CollisionElement *obj1_collision, task *obj2, CollisionElement *obj2_collision) {
//   CollisionData *pCVar1;
//   int iVar2;
//   task *ptVar3;
//   taskwk *obj2_action_struct;
//   float10 fVar4;
//   float10 fVar5;
//   float10 fVar6;
//   float10 extraout_ST0;
//   float10 extraout_ST1;
//   float10 extraout_ST1_00;
//   float fVar7;
//   float obj1_clsn_radius;
//   taskwk *local_80;
//   float obj1_param2;
//   float local_78;
//   float local_74;
//   CollisionData *obj2_collision_data;
//   CollisionData *obj1_collision_data;
//   taskwk *obj1_action_struct;
//   float obj2_cylinder_radius;
//   double local_3c;
//   float local_30;
//   float local_2c;
//   float local_24;
//   float local_20;
//   float local_c;
//   float local_8;
  
//   obj1_action_struct = obj1->action_struct;
//   obj1_collision_data = obj1_action_struct->collision_data;
//   obj1_clsn_radius = obj1_collision->param1;
//   obj2_cylinder_radius = obj2_collision->param1;
//   float p1_sum = obj1_clsn_radius + obj2_cylinder_radius;
//   obj2_action_struct = obj2->action_struct;
//   obj1_param2 = obj1_collision->param2;
//   obj2_collision_data = obj2_action_struct->collision_data;
//   local_74 = obj2_collision->param2;
//   local_78 = obj1_collision->param3;
//   local_80 = obj2_action_struct;
  
//   glm::vec3 obj1_pos = collision_get_collision_position(obj1_action_struct, obj1_collision);
//   glm::vec3 obj2_pos = collision_get_collision_position(obj2_action_struct, obj2_collision);
//   glm::vec3 obj2_up_vector = collision_get_up_vector(obj2_collision, obj2_action_struct);

//   float p2_sum = obj1_collision->param2 + obj2_collision->param2;
//   local_3c = (double)fVar7;

//   glm::vec3 local_34 = obj2_pos + (p2_sum * obj2_up_vector);
//   glm::vec3 local_28 = obj2_pos - (p2_sum * obj2_up_vector);
//   glm::vec3 local_10 = obj2_up_vector;
//   Ray local_1c(local_28, local_10);

//   glm::vec3 distance_vec;
//   fVar4 = vector_distance_to_point(local_1c, obj1_pos, distance_vec);

//   float local_7c = fVar4;

//   local_1c.point = local_34 - obj2_up_vector;
//   glm::vec3 local_90 = local_28 - obj2_up_vector;

//   if (p1_sum <= local_7c || 0.0 <= glm::dot(local_90, local_1c.point)) {
//     return;
//   }

//   local_74 = glm::distance2(obj2_pos, obj2_up_vector);

//   FUN_0047ec50(obj1, obj1_collision, obj2, obj2_collision);

//   pCVar1 = obj2_collision_data;
//   obj2_collision_data->flag |= 4;
  
//   if ((local_3c - 3.0) * (local_3c - 3.0) <= local_74) {
//     if (local_78 + obj2_cylinder_radius <= local_7c) {
//       return;
//     }

//     glm::vec3 local_48(0, 1, 0);
//     local_90 = 
//     local_90.x = (float)(fVar4 - (float10)obj2_pos.x);
//     local_90.y = obj2_up_vector.y - obj2_pos.y;
//     local_90.z = obj2_up_vector.z - obj2_pos.z;
//     fVar7 = vector3_magnitude(&local_90);
//     if (fVar7 == 0.0) {
//       local_90.y = 0.0;
//       local_90.x = 0.0;
//       local_90.z = CONST_0_1;
//     }
//     else {
//       vector3_normalize(&local_90);
//       obj2_action_struct = local_80;
//     }
//     fVar7 = vector_dot_product(&local_48,&local_90);
//     if (0.65 < fVar7) {
//       if ((obj1_collision_data->id == 0) && (ptVar3 = FUN_004866c0(obj1), ptVar3 != NULL)) {
//         obj1_action_struct->status_bitfield = obj1_action_struct->status_bitfield | 0x20;
//       }
//       obj2_action_struct->status_bitfield = obj2_action_struct->status_bitfield | 0x10;
//       *(ushort *)&obj1_collision_data->flags = *(ushort *)&obj1_collision_data->flags | 8;
//       *(ushort *)&pCVar1->flags = *(ushort *)&pCVar1->flags | 2;
//     }
//     local_80 = (taskwk *)local_74;
//     if (local_74 <= 0.0) {
//       local_80 = (taskwk *)0.0;
//     }
//     local_78 = sqrt((float)local_80);
//     local_90.x = ((float)local_3c - local_78) * local_90.x;
//     local_80 = (taskwk *)local_74;
//     if (local_74 <= 0.0) {
//       local_80 = (taskwk *)0.0;
//     }
//     local_78 = sqrt((float)local_80);
//     local_90.y = ((float)local_3c - local_78) * local_90.y;
//     local_80 = (taskwk *)local_74;
//     if (local_74 <= 0.0) {
//       local_80 = (taskwk *)0.0;
//     }
//     local_78 = sqrt((float)local_80);
//     local_90.z = ((float)local_3c - local_78) * local_90.z;
//     FUN_0047ed60(obj1_collision);
//     iVar2 = collision_object_check_obj_gets_moved_q(obj1_collision_data,obj2_collision_data,obj1_collision,obj2_collision);
//     if (iVar2 != 0) {
//       (obj1_action_struct->position).x = (obj1_action_struct->position).x + local_90.x;
//       (obj1_action_struct->position).y = (obj1_action_struct->position).y + local_90.y;
//       (obj1_action_struct->position).z = (obj1_action_struct->position).z + local_90.z;
//       obj1_action_struct->status_bitfield = obj1_action_struct->status_bitfield & ~StatusFlagsObjectInteract;
//       return;
//     }
//   }
//   else {
//     local_90.x = (float)((float10)local_48.x - fVar4);
//     local_90.y = (float)((float10)local_48.y - fVar5);
//     local_90.z = (float)((float10)local_48.z - extraout_ST1);
//     fVar4 = (float10)0.0;
//     fVar5 = (float10)local_90.z;
//     if ((fVar4 <= fVar5) && (fVar5 <= (float10)0.10000000149011612)) {
//       if (fVar4 < (float10)local_1c.z == (fVar4 == (float10)local_1c.z)) {
//         local_90.z = (float)(fVar5 - (float10)1.0);
//       }
//       else {
//         local_90.z = (float)(fVar5 + (float10)1.0);
//       }
//     }
//     local_84 = (float)((fVar6 - (float10)local_7c) - (float10)0.10000000149011612);
//     fVar7 = vector3_magnitude(&local_90);
//     if (fVar7 == 0.0) {
//       local_90.y = 0.0;
//       local_90.x = 0.0;
//       local_90.z = CONST_0_1;
//     }
//     else {
//       vector3_normalize(&local_90);
//       obj2_action_struct = local_80;
//     }
//     local_90.x = local_84 * local_90.x;
//     local_90.y = local_84 * local_90.y;
//     local_90.z = local_84 * local_90.z;
//     iVar2 = collision_object_check_obj_gets_moved_q(obj1_collision_data,obj2_collision_data,obj1_collision,obj2_collision);
//     fVar4 = (float10)local_90.z;
//     if (iVar2 != 0) {
//       obj1_action_struct->position += local_90;
//     }
//     iVar2 = collision_object_check_obj_gets_moved_q(obj2_collision_data,obj1_collision_data,obj2_collision,obj1_collision);
//     if (iVar2 != 0) {
//       (obj2_action_struct->position).x = (float)((float10)(obj2_action_struct->position).x - extraout_ST0);
//       (obj2_action_struct->position).y = (float)((float10)(obj2_action_struct->position).y - extraout_ST1_00);
//       (obj2_action_struct->position).z = (float)((float10)(obj2_action_struct->position).z - fVar4);
//       return (float10)local_7c;
//     }
//   }
// }



void run_player_collision() {

}

void run_object_collisions() { run_player_collision(); }

glm::vec3 inverse_angle_between_vectors(const glm::vec3& v1, const glm::vec3& v3, bam_t angle) {
  glm::vec3 mystery_vec;

  if (angle == 0) {
    mystery_vec = v1;
  }
  else if (angle == 0x8000) {
    mystery_vec = -v1;
  }
  else {
    float radian = NJM_ANG_RAD(angle);
    glm::vec3 base_vec = sinf(radian) * v1;
    glm::vec3 radius_vec = cosf(radian) * glm::vec3(0, 1, 0);
    if (glm::dot(v3, glm::cross(v1, mystery_vec)) < 0.0f) {

    }

  }
  
  return mystery_vec;
}

bam_t inverse_camera_transform(glm::vec3 ground_normal, glm::ivec3 player_rotation, bam_t rotation, bam_t cam_x, bam_t cam_y) {
  RawInput raw_input;

  glm::vec3 velocity_dir(1, 0, 0);
  glm::vec3 circle_center;
  float circle_radius = 0.0f;

  if (rotation < player_rotation.y) rotation += 0x10000;
  bam_t target_angle = (rotation - player_rotation.y) & 0xFFFF;
  float target_angle_rad = NJM_ANG_RAD(target_angle);
  float cos_angle = std::cos(target_angle_rad);
  float sin_angle = std::sin(target_angle_rad);
  
  glm::mat3 camera_matrix(1.0f);
  if (cam_y != 0) {
    matrix_transform_rotate_y(camera_matrix, cam_y);
  }
  if (cam_x != 0) {
    matrix_transform_rotate_x(camera_matrix, cam_x);
  }
  
  glm::mat3 global_to_local(1.0f);
  if (player_rotation.y != 0) {
    matrix_transform_rotate_y(global_to_local, player_rotation.y);
  }
  if (player_rotation.x != 0) {
    matrix_transform_rotate_x(global_to_local, -player_rotation.x);
  }
  if (player_rotation.z != 0) {
    matrix_transform_rotate_z(global_to_local, -player_rotation.z);
  }

  glm::vec3 point = global_to_local * camera_matrix * glm::vec3(0, 0, -1);
  glm::vec3 norm = global_to_local * ground_normal;
  float norm_point_angle = glm::angle(norm, point);
  glm::vec3 norm_base = std::cos(norm_point_angle) * norm;

  float numerator = (norm.x * cos_angle) - glm::dot(norm, point);
  float denominator = sin_angle * std::sqrt((norm.y * norm.y) + (norm.z * norm.z));
  float asin_term = std::asin(-numerator / denominator);
  float atan_term = std::atan2(norm.y, norm.z);

  float rotation_angle = asin_term - atan_term;

  glm::vec3 target_point(cos_angle, sin_angle * std::cos(rotation_angle), sin_angle * std::sin(rotation_angle));
  bam_t controller_angle = BAM_angle_between_vectors(glm::normalize(point - norm_base), glm::normalize(target_point - norm_base), ground_normal);

  return controller_angle;
}

bam_t forward_camera_transform(glm::vec3 ground_normal, glm::ivec3 player_rotation, bam_t cntrl_angle, bam_t cam_x, bam_t cam_y) {
  glm::mat3 camera_matrix(1.0f);
  if (cam_y != 0) {
    matrix_transform_rotate_y(camera_matrix, cam_y);
  }
  if (cam_x != 0) {
    matrix_transform_rotate_x(camera_matrix, cam_x);
  }
  glm::vec3 cam_pos = camera_matrix * glm::vec3(0, 0, -1);

  float controller_angle = NJM_ANG_RAD(cntrl_angle);
  glm::vec3 local_c = glm::rotate(cam_pos, controller_angle, ground_normal);

  glm::mat3 local_to_global(1.0f);
  if (player_rotation.z != 0) {
    matrix_transform_rotate_z(local_to_global, player_rotation.z);
  }
  if (player_rotation.x != 0) {
    matrix_transform_rotate_x(local_to_global, player_rotation.x);
  }
  if (player_rotation.y != 0) {
    matrix_transform_rotate_y(local_to_global, -player_rotation.y);
  }

  glm::vec3 velocity_dir = local_to_global * glm::vec3(1, 0, 0);
  bam_t angle_between = BAM_angle_between_vectors(velocity_dir, local_c, ground_normal);
  
  return (angle_between + player_rotation.y) & 0xFFFF;
}


// WARNING: Globals starting with '_' overlap smaller symbols at the same address

// void speed_update(task *task)

// {
//   CollisionFlags *pCVar1;
//   byte *pbVar2;
//   Fvec3 *pFVar3;
//   PhysicsStruct *action_struct_00;
//   PhysicsStruct *global_metric_struct_00;
//   PhysicsStruct *physics_struct_00;
//   CollisionElement *pCVar4;
//   CollisionFlags CVar5;
//   void *pvVar6;
//   uint32_t rotation_x;
//   Matrix4x3 *transform_matrix;
//   char cVar7;
//   PhysicsStruct *pPVar8;
//   task *ptVar9;
//   int iVar10;
//   byte bVar11;
//   int *piVar12;
//   int iVar13;
//   undefined4 uVar14;
//   float fVar15;
//   float fVar16;
//   float fVar17;
//   PhysicsStruct *pPVar18;
//   undefined *puVar19;
//   short sVar20;
//   float local_38;
//   Fvec3 *local_34;
//   CollisionData *local_30;
//   PosVel local_2c;
//   Fvec3 local_14;
//   byte temp_5f43f33202;
//   byte current_action;
//   taskwk *action_struct;
//   PhysicsStruct *physics_struct;
//   motionwk *global_metric_struct;
  
//   action_struct_00 = (PhysicsStruct *)task->action_struct;
//   global_metric_struct_00 = (PhysicsStruct *)task->global_metric_struct;
//   physics_struct_00 = (PhysicsStruct *)task->custom_data;
  
//   pPVar18 = action_struct_00;
//   FUN_00472f70(task,(taskwk *)action_struct_00,(motionwk *)global_metric_struct_00,physics_struct_00);

//   if ((update_slot_bitmap & (1 << physics_struct->player_num)) == 0) {
//     pPVar18 = global_metric_struct_00;
//     speed_state_transition
//               ((taskwk *)action_struct_00,(motionwk *)global_metric_struct_00,physics_struct_00,
//                physics_struct_00);
//     *(int *)&physics_struct_00->field_0x370 = *(int *)&physics_struct_00->field_0x370 + 0x400;
//     *(int *)&physics_struct_00->field_0x374 = *(int *)&physics_struct_00->field_0x374 + 0x2000;
//   }
  
//   if (action_struct_00->collision_data != NULL) { //0x2C
//     pCVar4 = action_struct_00->collision_data->collision_array;
//     pCVar4->flags = pCVar4->flags & 0xffffbfff;
//     CVar5 = pCVar4->flags;
//     if ((physics_struct_00->powerups & 0x8000U) == 0) {
//       if ((physics_struct_00->upgrade_bitfield & 0x8000) == 0) {
//         temp_5f43f33202 = action_struct_00->action;
//         if (temp_5f43f33202 == 0x3c) {
//           bVar11 = 2;
//           cVar7 = '\x03';
//         }
//         else if (temp_5f43f33202 == 0x3b) {
//           bVar11 = 1;
//           cVar7 = '\x03';
//         }
//         else if (temp_5f43f33202 == 0x45) {
//           bVar11 = 2;
//           cVar7 = '\x01';
//           pCVar4->flags = CVar5 | 0x4000;
//         }
//         else if (temp_5f43f33202 == 0x57) {
//           bVar11 = 1;
//           cVar7 = '\x02';
//         }
//         else if ((action_struct_00->status_bitfield & StatusFlagsAttack) == 0) {
//           bVar11 = 0;
//           cVar7 = '\0';
//         }
//         else {
//           bVar11 = 1;
//           cVar7 = '\x01';
//           if ((((temp_5f43f33202 == 0x3d) || (temp_5f43f33202 == 0x3e)) || (temp_5f43f33202 == 0x3f)
//               ) || (((temp_5f43f33202 == 0x42 || (temp_5f43f33202 == 0x43)) ||
//                     ((temp_5f43f33202 == 0x44 || (1 < physics_struct_00->lock_on_num)))))) {
//             pCVar4->flags = CVar5 | 0x4000;
//           }
//         }
//       }
//       else {
//         bVar11 = 3;
//         cVar7 = '\x03';
//       }
//     }
//     else {
//       bVar11 = 3;
//       cVar7 = '\x03';
//       if (action_struct_00->action == 0x45) {
//         pCVar4->flags = CVar5 | 0x4000;
//       }
//     }
//     pCVar4->damage = cVar7 * '\x04' | bVar11 | pCVar4->damage & 0xf0;
//     if (action_struct_00->action == ACTION_SOMERSAULT_SLIDE) {
//       pCVar4[1].flags = pCVar4[1].flags & 0xffffffef;
//     }
//     else if (action_struct_00->action == 0x44) {
//       pCVar4[1].flags = pCVar4[1].flags & 0xffffffef;
//     }
//     else {
//       pCVar4[1].flags = pCVar4[1].flags | 0x10;
//     }
//   }
  
//   phys_params.height = base_params.height;
//   phys_params.rad = base_params.rad;
//   phys_params.pos_error = base_params.pos_error;
//   phys_params.center_height = base_params.center_height;
  
//   if (((((int)(char)update_slot_bitmap & 1 << (physics_struct_00->player_num & 0x1f)) == 0) &&
//       (physics_struct_00->character_id2 == 0xc)) && (0 < *(short *)&physics_struct_00->field_0x36c))
//   {
//     if (8 < *(short *)&physics_struct_00->field_0x36c) {
//       *(undefined2 *)&physics_struct_00->field_0x36c = 8;
//     }
//     local_34 = (Fvec3 *)((float)(int)*(short *)&physics_struct_00->field_0x36c * 0.125);
//     pPVar18 = (PhysicsStruct *)0x717b51;
//     FUN_007598f0(3,local_34);
//     *(short *)&physics_struct_00->field_0x36c = *(short *)&physics_struct_00->field_0x36c + -1;
//     if (*(short *)&physics_struct_00->field_0x36c < 1) {
//       *(undefined2 *)&physics_struct_00->field_0x36c = 0;
//     }
//   }
//   if (((int)(char)update_slot_bitmap & 1 << (physics_struct_00->player_num & 0x1f)) != 0) {
//     FUN_0071e3d0((taskwk *)action_struct_00,physics_struct_00);
//     FUN_00725bf0(global_metric_struct_00);
//     FUN_004951c0((taskwk *)action_struct_00,physics_struct_00);
//     sVar20 = (physics_struct_00->anim_info).Current;
//     if ((sVar20 == 0x36) || (sVar20 == 0x55)) {
//       ((CollisionData *)action_struct_00->collision_data)->hit_num = -1;
//       ((CollisionData *)action_struct_00->collision_data)->colliding_obj = NULL;
//       pbVar2 = &((CollisionData *)action_struct_00->collision_data)->flags;
//       *(ushort *)pbVar2 = *(ushort *)pbVar2 & 0xffe0;
//     }
//     else {
//       AddToCollisionList(task);
//       fVar15 = vector3_magnitude(&physics_struct_00->relative_speed);
//       local_34 = (Fvec3 *)(fVar15 + (physics_struct_00->physics).height);
//       if (task->action_struct != NULL) {
//         local_30 = task->action_struct->collision_data;
//       }
//       if (local_30 != NULL) {
//         local_30->max_distance_threshold = (float)local_34;
//         character_reset_data
//                   (physics_struct_00,(motionwk *)global_metric_struct_00,(taskwk *)action_struct_00)
//         ;
//         return;
//       }
//     }
//     character_reset_data
//               (physics_struct_00,(motionwk *)global_metric_struct_00,(taskwk *)action_struct_00);
//     return;
//   }
  
//   if (action_struct->status_bitfield & STATUS_BALL_FORM) {
//     physics_struct_00->unbalanced__spindash__light__timer =
//          physics_struct_00->unbalanced__spindash__light__timer + 1;
//   }

//   character_standing_q(action_struct, global_metric_struct, player);
//   calculate_relative_force(action_struct, player, global_metric_struct);
//   character_apply_forces_and_final_stuff_q(action_struct, player, global_metric_struct);
//   bounce_update_q(action_struct, global_metric_struct, player);
//   ground_angle_stuff_q(action_struct, global_metric_struct, player);
  
//   if (phys_params.run_speed <= player->relative_speed.x) {
//     physics_struct_00->unk_35c = physics_struct_00->unk_35c | 1;
//   }
  
//   if ((physics_struct_00->field477_0x390).x != 0.0) {
//     local_30 = (CollisionData *)_rand();
//     local_34 = (Fvec3 *)((float)(int)local_30 * 3.0517578e-05);
//     if (physics_struct_00->character_id2 == 0) {
//       local_2c.position.x =
//            *(float *)&physics_struct_00->field_0x218 - *(float *)&physics_struct_00->field_0x378;
//       local_2c.position.y =
//            *(float *)&physics_struct_00->field_0x21c - physics_struct_00->hover_start_height;
//       local_2c.position.z =
//            *(float *)&physics_struct_00->field_0x220 - (float)physics_struct_00->field464_0x380;
//       fVar17 = vector3_magnitude(&local_2c.position);
//       *(undefined4 *)&physics_struct_00->field_0x378 =
//            *(undefined4 *)&physics_struct_00->field_0x218;
//       fVar15 = (physics_struct_00->field477_0x390).x;
//       physics_struct_00->hover_start_height = *(float *)&physics_struct_00->field_0x21c;
//       fVar16 = ABS(fVar17 * 0.25);
//       physics_struct_00->field464_0x380 = *(task **)&physics_struct_00->field_0x220;
//       local_30 = (CollisionData *)ABS(*(float *)((int)fVar15 + 4));
//       if ((float)local_30 < fVar16) {
//         *(float *)((int)fVar15 + 4) = fVar17 * 0.25;
//       }
//       if (fVar16 < 0.8) {
//         if (0.4 < fVar16) {
//           *(undefined4 *)((int)(physics_struct_00->field477_0x390).x + 0xc) = 0x4000;
//         }
//       }
//       else {
//         piVar12 = (int *)((int)(physics_struct_00->field477_0x390).x + 0xc);
//         iVar10 = convert_float_to_int((float)local_34 * 8192.0 + 8192.0 + (float)*piVar12);
//         *piVar12 = iVar10;
//       }
//       FUN_004479e0();
//     }
    
//     if (physics_struct_00->character_id2 == 1) {
//       local_2c.position.x =
//            *(float *)&physics_struct_00->field_0x218 - *(float *)&physics_struct_00->field_0x378;
//       local_2c.position.y =
//            *(float *)&physics_struct_00->field_0x21c - physics_struct_00->hover_start_height;
//       local_2c.position.z =
//            *(float *)&physics_struct_00->field_0x220 - (float)physics_struct_00->field464_0x380;
//       fVar17 = vector3_magnitude(&local_2c.position);
//       *(undefined4 *)&physics_struct_00->field_0x378 =
//            *(undefined4 *)&physics_struct_00->field_0x218;
//       physics_struct_00->hover_start_height = *(float *)&physics_struct_00->field_0x21c;
//       physics_struct_00->field464_0x380 = *(task **)&physics_struct_00->field_0x220;
//       fVar15 = (physics_struct_00->field477_0x390).x;
//       fVar16 = ABS(fVar17 * 0.2);
//       local_30 = (CollisionData *)ABS(*(float *)((int)fVar15 + 4));
//       if ((float)local_30 < fVar16) {
//         *(float *)((int)fVar15 + 4) = fVar17 * 0.2;
//       }
//       if (0.64 < fVar16 == (fVar16 == 0.64)) {
//         if (0.4 < fVar16) {
//           *(undefined4 *)((int)(physics_struct_00->field477_0x390).x + 0xc) = 0x4000;
//         }
//       }
//       else {
//         piVar12 = (int *)((int)(physics_struct_00->field477_0x390).x + 0xc);
//         iVar10 = convert_float_to_int((float)local_34 * 4096.0 + 6144.0 + (float)*piVar12);
//         *piVar12 = iVar10;
//       }
//       FUN_004479e0();
//     }
//   }
  
//   FUN_00725bf0(global_metric_struct_00);
//   physics_struct_00->unk_35c = physics_struct_00->unk_35c << 1;
//   FUN_004951c0((taskwk *)action_struct_00,physics_struct_00);

//   // AddToCollisionList(task);
//   // fVar15 = vector3_magnitude(&physics_struct_00->relative_speed);
//   // local_30 = (CollisionData *)(fVar15 + (physics_struct_00->physics).height);
//   // FUN_004863d0(task, local_30, pPVar18);
  
//   character_reset_data(player, global_metric_struct, action_struct);
// }


void update_speed(taskwk *action_struct, playerwk *player, motionwk *global_metric_struct) {
  character_standing_q(action_struct, global_metric_struct, player);
  calculate_relative_force(action_struct, player, global_metric_struct);
  character_apply_forces_and_final_stuff_q(action_struct, player, global_metric_struct);
  bounce_update_q(action_struct, global_metric_struct, player);
  ground_angle_stuff_q(action_struct, global_metric_struct, player);
  character_reset_data(player, global_metric_struct, action_struct);
  //run_object_collisions();
}

void init_structs(taskwk& action_struct, playerwk& player, motionwk& global_metric_struct) {
  // while spindashing on flat ground, green hill, no input
  action_struct.action = ACTION_SPINDASH;
  auto& clsn = player.level_collision;

  // GLOBAL METRICS:
  global_metric_struct.global_speed = {-1.548792, -0.848935, -3.956454};
  global_metric_struct.applied_force = { 0.000000,  0.000000,  0.000000};
  global_metric_struct.final_rotation = {0x0000FDC4, 0x0000502F, 0x00000DA5};
  // ACTION STRUCT:
  action_struct.position = {18.712837, -4.328958, -415.130554};
  action_struct.rotation = {0x0000FDC4, 0x0000AF0F, 0x00000DA5};
  action_struct.status_bitfield = 0x00000501;
  // PHYSICS STRUCT:
  player.relative_speed = {11.113026,  0.000000,  0.000000};
  player.relative_force = { 0.000000,  0.000000,  0.000000};
  player.wall_normal = { 0.000000,  0.000000,  0.000000};
  player.ground_normal = {-0.328204,  0.943014, -0.054840};
  player.impulse = { 0.000000,  0.000000,  0.000000};
  player.ground_flags = 0x00100001;
  player.prev_ground_flags = 0x00100001;
  player.cos_of_slope_normal =  0.943014;
  player.status_bitfield = 0x00000501;
  player.braking_efficiency =  1.000000;
  player.top_surface_dist = 197.113464;
  player.bottom_surface_dist = -4.328754;
  player.top_surface_flags = 0x00400001;
  player.bottom_surface_flags = 0x00100001;
  // CSTS:
  clsn.radius =  5.000000;
  clsn.position = {17.156546,  0.427974, -415.191772};
  clsn.speed = {-0.084551, -0.041794, -0.212815};
  clsn.t_normal = {-0.328168,  0.943027, -0.054812};
  clsn.find_count = 1;
  clsn.selected_nmb = 0;
  clsn.yt =  0.000000;
  clsn.yb =  0.000000;
  clsn.rotx = 0x0000FDC4;
  clsn.rotz = 0x00000DA5;
  clsn.normal = {-0.328204,  0.943014, -0.054840};
  clsn.normal2 = {-0.328204,  0.943014, -0.054840};
  clsn.onpoly = {20.286728, -3.551012, -411.169342};
  clsn.pshbk = {18.645782,  1.164093, -411.443390};
  clsn.anaspdh = {-1.489230, -0.736138, -3.748372};
  clsn.anaspdv = { 0.024751, -0.071120,  0.004134};
  player.landtable_entry = &object_01157F14;

}

void read_input_file() {
  std::ifstream input_file("inputs_log.txt");
  if (!input_file.is_open()) {
    std::println(std::cerr, "Error opening file 'inputs_log.txt'");
    std::exit(EXIT_FAILURE);
  }
  
  std::string temp;
  while (std::getline(input_file, temp)) {
    size_t delim_pos = temp.find(" ");
    int angle = std::stoi(temp.substr(0, delim_pos), 0, 16);
    float mag = std::stof(temp.substr(delim_pos + 1));
    input_list.push_back({angle, mag});
  }
  std::println("Read {} lines from inputs_log.txt", input_list.size());
}

int main() {
  playerwk player;
  motionwk global_metric_struct;
  taskwk action_struct;

  // init polygon lists
  for (int i = 0; i < active_land_col_list.size(); i++) {
    StageCollisionInfo clsn(active_land_col_list[i]);
    extract_triangle_data(clsn);
    collision_info.push_back(clsn);
  }

  init_structs(action_struct, player, global_metric_struct);
  //read_input_file();


  glm::vec3 max_speed(0);
  bam_t best_angle = 0;
  std::vector<glm::vec3> bestSpeeds;
  std::vector<bam_t> bestAngles;
  playerwk best_player;
  motionwk best_motionwk;
  taskwk best_taskwk;
  int MAX_ROT_DELTA = 1024;
  int N_FRAMES = 60;
  for (int i = 0; i < N_FRAMES; i++) {
    std::println("==FRAME {}==", i + 1);
    playerwk saved_playerwk = player;
    motionwk saved_motionwk = global_metric_struct;
    taskwk saved_taskwk = action_struct;
    best_angle = 0;
    max_speed = {0,0,0};
    int curr_yrot = action_struct.rotation.y;
    int min_yrot = (action_struct.rotation.y - MAX_ROT_DELTA);
    int max_yrot = (action_struct.rotation.y + MAX_ROT_DELTA);


    for(auto it = INPUT_LUT.lower_bound(min_yrot); it != INPUT_LUT.upper_bound(max_yrot); it++){
        //std::println("Angle 0x{:04x}", it->first);
        player = saved_playerwk;
        global_metric_struct = saved_motionwk;
        action_struct = saved_taskwk;
        current_input.analog_angle = it->first;
        current_input.analog_magnitude = it->second.magnitude;
        update_speed(&action_struct, &player, &global_metric_struct);
        if(player.relative_speed.x > max_speed.x){
            max_speed = player.relative_speed;
            best_angle = it->first;
            best_player = player;
            best_motionwk = global_metric_struct;
            best_taskwk = action_struct;
        }
    }
    bestSpeeds.push_back(max_speed);
    bestAngles.push_back(best_angle);
    if(max_speed.y > 0){
        std::println("FRAME {} CAUGHT AIR", i+1);
        break;
    }
  }
  for(int i = 0; i < bestSpeeds.size(); i++){
    print_vec3(bestSpeeds[i]);
    int frameAngle = bestAngles[i];
    GCInput input = INPUT_LUT[frameAngle];
    std::println("({},{}),{}", input.x, input.y, input.magnitude);

    std::println("-----");
  }

  // for (int i = 0; i < 10; i++) {
  //   std::println("==FRAME {}==", i + 1);
  //   playerwk saved_playerwk = player;
  //   motionwk saved_motionwk = global_metric_struct;
  //   taskwk saved_taskwk = action_struct;
  //   best_angle = 0;
  //   max_speed = {0, 0, 0};
  //   for (int j = 0; j < 0xFFFF; j++) {
  //     //std::println("Angle 0x{:04X}", j);
  //     player = saved_playerwk;
  //     global_metric_struct = saved_motionwk;
  //     action_struct = saved_taskwk;
  //     current_input.analog_angle = j;
  //     current_input.analog_magnitude = 1.0f;
  //     update_speed(&action_struct, &player, &global_metric_struct);
  //     if (player.relative_speed.x > max_speed.x) {
  //       max_speed = player.relative_speed;
  //       best_angle = j;
  //       best_player = player;
  //       best_motionwk = global_metric_struct;
  //       best_taskwk = action_struct;
  //     }
  //   }
  //   print_vec3(max_speed);
  //   std::println("0x{:04X}", best_angle);
  //   player = best_player;
  //   action_struct = best_taskwk;
  //   global_metric_struct = best_motionwk;
  // }
  return 0;
}
