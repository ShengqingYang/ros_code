// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from base_msgs:msg/LocalTrajectory.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "base_msgs/msg/local_trajectory.h"


#ifndef BASE_MSGS__MSG__DETAIL__LOCAL_TRAJECTORY__STRUCT_H_
#define BASE_MSGS__MSG__DETAIL__LOCAL_TRAJECTORY__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"
// Member 'local_trajectory'
#include "base_msgs/msg/detail/local_trajectory_point__struct.h"

/// Struct defined in msg/LocalTrajectory in the package base_msgs.
/**
  * Trajectory
 */
typedef struct base_msgs__msg__LocalTrajectory
{
  /// Info header to synchronize the time and coordinates
  std_msgs__msg__Header header;
  /// Trajectory
  base_msgs__msg__LocalTrajectoryPoint__Sequence local_trajectory;
} base_msgs__msg__LocalTrajectory;

// Struct for a sequence of base_msgs__msg__LocalTrajectory.
typedef struct base_msgs__msg__LocalTrajectory__Sequence
{
  base_msgs__msg__LocalTrajectory * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} base_msgs__msg__LocalTrajectory__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // BASE_MSGS__MSG__DETAIL__LOCAL_TRAJECTORY__STRUCT_H_
