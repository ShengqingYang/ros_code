#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};


#[link(name = "base_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__base_msgs__msg__PNCMap() -> *const std::ffi::c_void;
}

#[link(name = "base_msgs__rosidl_generator_c")]
extern "C" {
    fn base_msgs__msg__PNCMap__init(msg: *mut PNCMap) -> bool;
    fn base_msgs__msg__PNCMap__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<PNCMap>, size: usize) -> bool;
    fn base_msgs__msg__PNCMap__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<PNCMap>);
    fn base_msgs__msg__PNCMap__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<PNCMap>, out_seq: *mut rosidl_runtime_rs::Sequence<PNCMap>) -> bool;
}

// Corresponds to base_msgs__msg__PNCMap
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// PNC map

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct PNCMap {
    /// Message header
    pub header: std_msgs::msg::rmw::Header,

    /// Width of road
    pub road_length: f64,

    /// Half width of road
    pub road_half_width: f64,

    /// Left boundary
    pub left_boundary: visualization_msgs::msg::rmw::Marker,

    /// Right boundary
    pub right_boundary: visualization_msgs::msg::rmw::Marker,

    /// Middle line
    pub midline: visualization_msgs::msg::rmw::Marker,

}



impl Default for PNCMap {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !base_msgs__msg__PNCMap__init(&mut msg as *mut _) {
        panic!("Call to base_msgs__msg__PNCMap__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for PNCMap {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__PNCMap__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__PNCMap__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__PNCMap__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for PNCMap {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for PNCMap where Self: Sized {
  const TYPE_NAME: &'static str = "base_msgs/msg/PNCMap";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__base_msgs__msg__PNCMap() }
  }
}


#[link(name = "base_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__base_msgs__msg__ReferlinePoint() -> *const std::ffi::c_void;
}

#[link(name = "base_msgs__rosidl_generator_c")]
extern "C" {
    fn base_msgs__msg__ReferlinePoint__init(msg: *mut ReferlinePoint) -> bool;
    fn base_msgs__msg__ReferlinePoint__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<ReferlinePoint>, size: usize) -> bool;
    fn base_msgs__msg__ReferlinePoint__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<ReferlinePoint>);
    fn base_msgs__msg__ReferlinePoint__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<ReferlinePoint>, out_seq: *mut rosidl_runtime_rs::Sequence<ReferlinePoint>) -> bool;
}

// Corresponds to base_msgs__msg__ReferlinePoint
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// Reference line points

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct ReferlinePoint {
    /// Position and navigation
    pub pose: geometry_msgs::msg::rmw::PoseStamped,

    /// rs as projection points
    pub rs: f64,

    /// navigation angle as projection points
    pub rtheta: f64,

    /// curvature as projection points
    pub rkappa: f64,

    /// Derivative of curvature as projection point
    pub rdkappa: f64,

}



impl Default for ReferlinePoint {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !base_msgs__msg__ReferlinePoint__init(&mut msg as *mut _) {
        panic!("Call to base_msgs__msg__ReferlinePoint__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for ReferlinePoint {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__ReferlinePoint__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__ReferlinePoint__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__ReferlinePoint__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for ReferlinePoint {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for ReferlinePoint where Self: Sized {
  const TYPE_NAME: &'static str = "base_msgs/msg/ReferlinePoint";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__base_msgs__msg__ReferlinePoint() }
  }
}


#[link(name = "base_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__base_msgs__msg__Referline() -> *const std::ffi::c_void;
}

#[link(name = "base_msgs__rosidl_generator_c")]
extern "C" {
    fn base_msgs__msg__Referline__init(msg: *mut Referline) -> bool;
    fn base_msgs__msg__Referline__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<Referline>, size: usize) -> bool;
    fn base_msgs__msg__Referline__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<Referline>);
    fn base_msgs__msg__Referline__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<Referline>, out_seq: *mut rosidl_runtime_rs::Sequence<Referline>) -> bool;
}

// Corresponds to base_msgs__msg__Referline
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// Reference line

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Referline {
    /// Message header to synchronize the time and coordinates
    pub header: std_msgs::msg::rmw::Header,

    /// Path
    pub refer_line: rosidl_runtime_rs::Sequence<super::super::msg::rmw::ReferlinePoint>,

}



impl Default for Referline {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !base_msgs__msg__Referline__init(&mut msg as *mut _) {
        panic!("Call to base_msgs__msg__Referline__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for Referline {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__Referline__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__Referline__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__Referline__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for Referline {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for Referline where Self: Sized {
  const TYPE_NAME: &'static str = "base_msgs/msg/Referline";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__base_msgs__msg__Referline() }
  }
}


#[link(name = "base_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__base_msgs__msg__LocalPathPoint() -> *const std::ffi::c_void;
}

#[link(name = "base_msgs__rosidl_generator_c")]
extern "C" {
    fn base_msgs__msg__LocalPathPoint__init(msg: *mut LocalPathPoint) -> bool;
    fn base_msgs__msg__LocalPathPoint__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<LocalPathPoint>, size: usize) -> bool;
    fn base_msgs__msg__LocalPathPoint__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<LocalPathPoint>);
    fn base_msgs__msg__LocalPathPoint__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<LocalPathPoint>, out_seq: *mut rosidl_runtime_rs::Sequence<LocalPathPoint>) -> bool;
}

// Corresponds to base_msgs__msg__LocalPathPoint
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// Local path points

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct LocalPathPoint {

    // This member is not documented.
    #[allow(missing_docs)]
    pub pose: geometry_msgs::msg::rmw::PoseStamped,


    // This member is not documented.
    #[allow(missing_docs)]
    pub s: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub l: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub ds_dt: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub dl_ds: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub dl_dt: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub dds_dt: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub ddl_ds: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub ddl_dt: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub theta: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub kappa: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub dkappa: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub rs: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub rtheta: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub rkappa: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub rdkappa: f64,

}



impl Default for LocalPathPoint {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !base_msgs__msg__LocalPathPoint__init(&mut msg as *mut _) {
        panic!("Call to base_msgs__msg__LocalPathPoint__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for LocalPathPoint {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__LocalPathPoint__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__LocalPathPoint__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__LocalPathPoint__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for LocalPathPoint {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for LocalPathPoint where Self: Sized {
  const TYPE_NAME: &'static str = "base_msgs/msg/LocalPathPoint";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__base_msgs__msg__LocalPathPoint() }
  }
}


#[link(name = "base_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__base_msgs__msg__LocalPath() -> *const std::ffi::c_void;
}

#[link(name = "base_msgs__rosidl_generator_c")]
extern "C" {
    fn base_msgs__msg__LocalPath__init(msg: *mut LocalPath) -> bool;
    fn base_msgs__msg__LocalPath__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<LocalPath>, size: usize) -> bool;
    fn base_msgs__msg__LocalPath__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<LocalPath>);
    fn base_msgs__msg__LocalPath__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<LocalPath>, out_seq: *mut rosidl_runtime_rs::Sequence<LocalPath>) -> bool;
}

// Corresponds to base_msgs__msg__LocalPath
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// Path

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct LocalPath {
    /// For sake of synchronization of time and coordinates
    pub header: std_msgs::msg::rmw::Header,

    /// Path
    pub local_path: rosidl_runtime_rs::Sequence<super::super::msg::rmw::LocalPathPoint>,

}



impl Default for LocalPath {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !base_msgs__msg__LocalPath__init(&mut msg as *mut _) {
        panic!("Call to base_msgs__msg__LocalPath__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for LocalPath {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__LocalPath__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__LocalPath__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__LocalPath__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for LocalPath {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for LocalPath where Self: Sized {
  const TYPE_NAME: &'static str = "base_msgs/msg/LocalPath";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__base_msgs__msg__LocalPath() }
  }
}


#[link(name = "base_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__base_msgs__msg__LocalSpeedsPoint() -> *const std::ffi::c_void;
}

#[link(name = "base_msgs__rosidl_generator_c")]
extern "C" {
    fn base_msgs__msg__LocalSpeedsPoint__init(msg: *mut LocalSpeedsPoint) -> bool;
    fn base_msgs__msg__LocalSpeedsPoint__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<LocalSpeedsPoint>, size: usize) -> bool;
    fn base_msgs__msg__LocalSpeedsPoint__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<LocalSpeedsPoint>);
    fn base_msgs__msg__LocalSpeedsPoint__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<LocalSpeedsPoint>, out_seq: *mut rosidl_runtime_rs::Sequence<LocalSpeedsPoint>) -> bool;
}

// Corresponds to base_msgs__msg__LocalSpeedsPoint
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// Speed points

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct LocalSpeedsPoint {
    /// Time
    pub t: f64,

    /// s_2path
    pub s_2path: f64,

    /// ds_dt_2path
    pub ds_dt_2path: f64,

    /// dds_dt_2path
    pub dds_dt_2path: f64,

    /// Speed
    pub speed: f64,

    /// acceleration
    pub acceleration: f64,

    /// derivative of acceleration
    pub dacceleration: f64,

}



impl Default for LocalSpeedsPoint {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !base_msgs__msg__LocalSpeedsPoint__init(&mut msg as *mut _) {
        panic!("Call to base_msgs__msg__LocalSpeedsPoint__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for LocalSpeedsPoint {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__LocalSpeedsPoint__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__LocalSpeedsPoint__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__LocalSpeedsPoint__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for LocalSpeedsPoint {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for LocalSpeedsPoint where Self: Sized {
  const TYPE_NAME: &'static str = "base_msgs/msg/LocalSpeedsPoint";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__base_msgs__msg__LocalSpeedsPoint() }
  }
}


#[link(name = "base_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__base_msgs__msg__LocalSpeeds() -> *const std::ffi::c_void;
}

#[link(name = "base_msgs__rosidl_generator_c")]
extern "C" {
    fn base_msgs__msg__LocalSpeeds__init(msg: *mut LocalSpeeds) -> bool;
    fn base_msgs__msg__LocalSpeeds__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<LocalSpeeds>, size: usize) -> bool;
    fn base_msgs__msg__LocalSpeeds__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<LocalSpeeds>);
    fn base_msgs__msg__LocalSpeeds__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<LocalSpeeds>, out_seq: *mut rosidl_runtime_rs::Sequence<LocalSpeeds>) -> bool;
}

// Corresponds to base_msgs__msg__LocalSpeeds
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// Speed

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct LocalSpeeds {
    /// Info-header, for sake of the synchronization of time and coordinates
    pub header: std_msgs::msg::rmw::Header,

    /// Speed result
    pub local_speeds: rosidl_runtime_rs::Sequence<super::super::msg::rmw::LocalSpeedsPoint>,

}



impl Default for LocalSpeeds {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !base_msgs__msg__LocalSpeeds__init(&mut msg as *mut _) {
        panic!("Call to base_msgs__msg__LocalSpeeds__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for LocalSpeeds {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__LocalSpeeds__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__LocalSpeeds__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__LocalSpeeds__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for LocalSpeeds {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for LocalSpeeds where Self: Sized {
  const TYPE_NAME: &'static str = "base_msgs/msg/LocalSpeeds";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__base_msgs__msg__LocalSpeeds() }
  }
}


#[link(name = "base_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__base_msgs__msg__LocalTrajectoryPoint() -> *const std::ffi::c_void;
}

#[link(name = "base_msgs__rosidl_generator_c")]
extern "C" {
    fn base_msgs__msg__LocalTrajectoryPoint__init(msg: *mut LocalTrajectoryPoint) -> bool;
    fn base_msgs__msg__LocalTrajectoryPoint__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<LocalTrajectoryPoint>, size: usize) -> bool;
    fn base_msgs__msg__LocalTrajectoryPoint__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<LocalTrajectoryPoint>);
    fn base_msgs__msg__LocalTrajectoryPoint__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<LocalTrajectoryPoint>, out_seq: *mut rosidl_runtime_rs::Sequence<LocalTrajectoryPoint>) -> bool;
}

// Corresponds to base_msgs__msg__LocalTrajectoryPoint
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// Trajectory points

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct LocalTrajectoryPoint {

    // This member is not documented.
    #[allow(missing_docs)]
    pub path_point: super::super::msg::rmw::LocalPathPoint,


    // This member is not documented.
    #[allow(missing_docs)]
    pub speed_point: super::super::msg::rmw::LocalSpeedsPoint,

}



impl Default for LocalTrajectoryPoint {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !base_msgs__msg__LocalTrajectoryPoint__init(&mut msg as *mut _) {
        panic!("Call to base_msgs__msg__LocalTrajectoryPoint__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for LocalTrajectoryPoint {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__LocalTrajectoryPoint__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__LocalTrajectoryPoint__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__LocalTrajectoryPoint__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for LocalTrajectoryPoint {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for LocalTrajectoryPoint where Self: Sized {
  const TYPE_NAME: &'static str = "base_msgs/msg/LocalTrajectoryPoint";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__base_msgs__msg__LocalTrajectoryPoint() }
  }
}


#[link(name = "base_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__base_msgs__msg__LocalTrajectory() -> *const std::ffi::c_void;
}

#[link(name = "base_msgs__rosidl_generator_c")]
extern "C" {
    fn base_msgs__msg__LocalTrajectory__init(msg: *mut LocalTrajectory) -> bool;
    fn base_msgs__msg__LocalTrajectory__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<LocalTrajectory>, size: usize) -> bool;
    fn base_msgs__msg__LocalTrajectory__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<LocalTrajectory>);
    fn base_msgs__msg__LocalTrajectory__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<LocalTrajectory>, out_seq: *mut rosidl_runtime_rs::Sequence<LocalTrajectory>) -> bool;
}

// Corresponds to base_msgs__msg__LocalTrajectory
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// Trajectory

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct LocalTrajectory {
    /// Info header to synchronize the time and coordinates
    pub header: std_msgs::msg::rmw::Header,

    /// Trajectory
    pub local_trajectory: rosidl_runtime_rs::Sequence<super::super::msg::rmw::LocalTrajectoryPoint>,

}



impl Default for LocalTrajectory {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !base_msgs__msg__LocalTrajectory__init(&mut msg as *mut _) {
        panic!("Call to base_msgs__msg__LocalTrajectory__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for LocalTrajectory {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__LocalTrajectory__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__LocalTrajectory__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__LocalTrajectory__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for LocalTrajectory {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for LocalTrajectory where Self: Sized {
  const TYPE_NAME: &'static str = "base_msgs/msg/LocalTrajectory";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__base_msgs__msg__LocalTrajectory() }
  }
}


#[link(name = "base_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__base_msgs__msg__ObsInfo() -> *const std::ffi::c_void;
}

#[link(name = "base_msgs__rosidl_generator_c")]
extern "C" {
    fn base_msgs__msg__ObsInfo__init(msg: *mut ObsInfo) -> bool;
    fn base_msgs__msg__ObsInfo__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<ObsInfo>, size: usize) -> bool;
    fn base_msgs__msg__ObsInfo__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<ObsInfo>);
    fn base_msgs__msg__ObsInfo__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<ObsInfo>, out_seq: *mut rosidl_runtime_rs::Sequence<ObsInfo>) -> bool;
}

// Corresponds to base_msgs__msg__ObsInfo
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// Obstacles

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct ObsInfo {
    /// Length of obstacle
    pub obs_length: f64,

    /// Width of obstacle
    pub obs_width: f64,

    /// Projection of reference line l
    pub l: f64,

    /// Projection of reference line s
    pub s: f64,

    /// Projection of path s
    pub s_2path: f64,

    /// Projection speed of path
    pub ds_dt_2path: f64,

    /// Time into path
    pub t_in: f64,

    /// Time out of path
    pub t_out: f64,

}



impl Default for ObsInfo {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !base_msgs__msg__ObsInfo__init(&mut msg as *mut _) {
        panic!("Call to base_msgs__msg__ObsInfo__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for ObsInfo {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__ObsInfo__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__ObsInfo__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__ObsInfo__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for ObsInfo {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for ObsInfo where Self: Sized {
  const TYPE_NAME: &'static str = "base_msgs/msg/ObsInfo";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__base_msgs__msg__ObsInfo() }
  }
}


#[link(name = "base_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__base_msgs__msg__PlotInfo() -> *const std::ffi::c_void;
}

#[link(name = "base_msgs__rosidl_generator_c")]
extern "C" {
    fn base_msgs__msg__PlotInfo__init(msg: *mut PlotInfo) -> bool;
    fn base_msgs__msg__PlotInfo__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<PlotInfo>, size: usize) -> bool;
    fn base_msgs__msg__PlotInfo__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<PlotInfo>);
    fn base_msgs__msg__PlotInfo__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<PlotInfo>, out_seq: *mut rosidl_runtime_rs::Sequence<PlotInfo>) -> bool;
}

// Corresponds to base_msgs__msg__PlotInfo
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// Plotting information

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct PlotInfo {
    /// Info header to synchronize the time and coordinates
    pub header: std_msgs::msg::rmw::Header,

    /// Trajectory info
    pub trajectory_info: super::super::msg::rmw::LocalTrajectory,

    /// Obstacle information
    pub obs_info: rosidl_runtime_rs::Sequence<super::super::msg::rmw::ObsInfo>,

}



impl Default for PlotInfo {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !base_msgs__msg__PlotInfo__init(&mut msg as *mut _) {
        panic!("Call to base_msgs__msg__PlotInfo__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for PlotInfo {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__PlotInfo__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__PlotInfo__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__msg__PlotInfo__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for PlotInfo {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for PlotInfo where Self: Sized {
  const TYPE_NAME: &'static str = "base_msgs/msg/PlotInfo";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__base_msgs__msg__PlotInfo() }
  }
}


