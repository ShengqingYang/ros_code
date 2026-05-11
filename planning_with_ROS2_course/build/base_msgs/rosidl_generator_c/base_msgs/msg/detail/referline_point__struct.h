// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from base_msgs:msg/ReferlinePoint.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "base_msgs/msg/referline_point.h"


#ifndef BASE_MSGS__MSG__DETAIL__REFERLINE_POINT__STRUCT_H_
#define BASE_MSGS__MSG__DETAIL__REFERLINE_POINT__STRUCT_H_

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

/// Struct defined in msg/ReferlinePoint in the package base_msgs.
/**
  * Reference line points
 */
typedef struct base_msgs__msg__ReferlinePoint
{
  /// Position and navigation
  geometry_msgs__msg__PoseStamped pose;
  /// rs as projection points
  double rs;
  /// navigation angle as projection points
  double rtheta;
  /// curvature as projection points
  double rkappa;
  /// Derivative of curvature as projection point
  double rdkappa;
} base_msgs__msg__ReferlinePoint;

// Struct for a sequence of base_msgs__msg__ReferlinePoint.
typedef struct base_msgs__msg__ReferlinePoint__Sequence
{
  base_msgs__msg__ReferlinePoint * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} base_msgs__msg__ReferlinePoint__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // BASE_MSGS__MSG__DETAIL__REFERLINE_POINT__STRUCT_H_
