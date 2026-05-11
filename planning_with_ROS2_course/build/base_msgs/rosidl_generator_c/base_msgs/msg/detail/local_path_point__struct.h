// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from base_msgs:msg/LocalPathPoint.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "base_msgs/msg/local_path_point.h"


#ifndef BASE_MSGS__MSG__DETAIL__LOCAL_PATH_POINT__STRUCT_H_
#define BASE_MSGS__MSG__DETAIL__LOCAL_PATH_POINT__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

// Include directives for member types
// Member 'pose'
#include "geometry_msgs/msg/detail/pose_stamped__struct.h"

/// Struct defined in msg/LocalPathPoint in the package base_msgs.
/**
  * Local path points
 */
typedef struct base_msgs__msg__LocalPathPoint
{
  geometry_msgs__msg__PoseStamped pose;
  double s;
  double l;
  double ds_dt;
  double dl_ds;
  double dl_dt;
  double dds_dt;
  double ddl_ds;
  double ddl_dt;
  double theta;
  double kappa;
  double dkappa;
  double rs;
  double rtheta;
  double rkappa;
  double rdkappa;
} base_msgs__msg__LocalPathPoint;

// Struct for a sequence of base_msgs__msg__LocalPathPoint.
typedef struct base_msgs__msg__LocalPathPoint__Sequence
{
  base_msgs__msg__LocalPathPoint * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} base_msgs__msg__LocalPathPoint__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // BASE_MSGS__MSG__DETAIL__LOCAL_PATH_POINT__STRUCT_H_
