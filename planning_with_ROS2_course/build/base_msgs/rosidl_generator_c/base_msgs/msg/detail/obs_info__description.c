// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from base_msgs:msg/ObsInfo.idl
// generated code does not contain a copyright notice

#include "base_msgs/msg/detail/obs_info__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_base_msgs
const rosidl_type_hash_t *
base_msgs__msg__ObsInfo__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0xff, 0xfb, 0x3b, 0x5a, 0x6e, 0x4e, 0xe0, 0x32,
      0x04, 0x5d, 0xe9, 0xdc, 0xdf, 0x51, 0xe0, 0x18,
      0x24, 0xd0, 0x43, 0xc2, 0x60, 0x07, 0x04, 0xf0,
      0x72, 0x9b, 0x78, 0xe5, 0x29, 0xde, 0x4f, 0x09,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types

// Hashes for external referenced types
#ifndef NDEBUG
#endif

static char base_msgs__msg__ObsInfo__TYPE_NAME[] = "base_msgs/msg/ObsInfo";

// Define type names, field names, and default values
static char base_msgs__msg__ObsInfo__FIELD_NAME__obs_length[] = "obs_length";
static char base_msgs__msg__ObsInfo__FIELD_NAME__obs_width[] = "obs_width";
static char base_msgs__msg__ObsInfo__FIELD_NAME__l[] = "l";
static char base_msgs__msg__ObsInfo__FIELD_NAME__s[] = "s";
static char base_msgs__msg__ObsInfo__FIELD_NAME__s_2path[] = "s_2path";
static char base_msgs__msg__ObsInfo__FIELD_NAME__ds_dt_2path[] = "ds_dt_2path";
static char base_msgs__msg__ObsInfo__FIELD_NAME__t_in[] = "t_in";
static char base_msgs__msg__ObsInfo__FIELD_NAME__t_out[] = "t_out";

static rosidl_runtime_c__type_description__Field base_msgs__msg__ObsInfo__FIELDS[] = {
  {
    {base_msgs__msg__ObsInfo__FIELD_NAME__obs_length, 10, 10},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_DOUBLE,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {base_msgs__msg__ObsInfo__FIELD_NAME__obs_width, 9, 9},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_DOUBLE,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {base_msgs__msg__ObsInfo__FIELD_NAME__l, 1, 1},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_DOUBLE,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {base_msgs__msg__ObsInfo__FIELD_NAME__s, 1, 1},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_DOUBLE,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {base_msgs__msg__ObsInfo__FIELD_NAME__s_2path, 7, 7},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_DOUBLE,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {base_msgs__msg__ObsInfo__FIELD_NAME__ds_dt_2path, 11, 11},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_DOUBLE,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {base_msgs__msg__ObsInfo__FIELD_NAME__t_in, 4, 4},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_DOUBLE,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {base_msgs__msg__ObsInfo__FIELD_NAME__t_out, 5, 5},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_DOUBLE,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
};

const rosidl_runtime_c__type_description__TypeDescription *
base_msgs__msg__ObsInfo__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {base_msgs__msg__ObsInfo__TYPE_NAME, 21, 21},
      {base_msgs__msg__ObsInfo__FIELDS, 8, 8},
    },
    {NULL, 0, 0},
  };
  if (!constructed) {
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "# Obstacles\n"
  "\n"
  "float64 obs_length   # Length of obstacle\n"
  "float64 obs_width    # Width of obstacle\n"
  "float64 l            # Projection of reference line l\n"
  "float64 s            # Projection of reference line s\n"
  "float64 s_2path      # Projection of path s\n"
  "float64 ds_dt_2path  # Projection speed of path\n"
  "float64 t_in         # Time into path\n"
  "float64 t_out        # Time out of path";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
base_msgs__msg__ObsInfo__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {base_msgs__msg__ObsInfo__TYPE_NAME, 21, 21},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 373, 373},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
base_msgs__msg__ObsInfo__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[1];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 1, 1};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *base_msgs__msg__ObsInfo__get_individual_type_description_source(NULL),
    constructed = true;
  }
  return &source_sequence;
}
