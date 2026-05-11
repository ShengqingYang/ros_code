// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from base_msgs:msg/ObsInfo.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "base_msgs/msg/obs_info.h"


#ifndef BASE_MSGS__MSG__DETAIL__OBS_INFO__STRUCT_H_
#define BASE_MSGS__MSG__DETAIL__OBS_INFO__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

/// Struct defined in msg/ObsInfo in the package base_msgs.
/**
  * Obstacles
 */
typedef struct base_msgs__msg__ObsInfo
{
  /// Length of obstacle
  double obs_length;
  /// Width of obstacle
  double obs_width;
  /// Projection of reference line l
  double l;
  /// Projection of reference line s
  double s;
  /// Projection of path s
  double s_2path;
  /// Projection speed of path
  double ds_dt_2path;
  /// Time into path
  double t_in;
  /// Time out of path
  double t_out;
} base_msgs__msg__ObsInfo;

// Struct for a sequence of base_msgs__msg__ObsInfo.
typedef struct base_msgs__msg__ObsInfo__Sequence
{
  base_msgs__msg__ObsInfo * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} base_msgs__msg__ObsInfo__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // BASE_MSGS__MSG__DETAIL__OBS_INFO__STRUCT_H_
