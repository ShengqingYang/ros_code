#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};



#[link(name = "base_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__base_msgs__srv__GlobalPathService_Request() -> *const std::ffi::c_void;
}

#[link(name = "base_msgs__rosidl_generator_c")]
extern "C" {
    fn base_msgs__srv__GlobalPathService_Request__init(msg: *mut GlobalPathService_Request) -> bool;
    fn base_msgs__srv__GlobalPathService_Request__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<GlobalPathService_Request>, size: usize) -> bool;
    fn base_msgs__srv__GlobalPathService_Request__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<GlobalPathService_Request>);
    fn base_msgs__srv__GlobalPathService_Request__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<GlobalPathService_Request>, out_seq: *mut rosidl_runtime_rs::Sequence<GlobalPathService_Request>) -> bool;
}

// Corresponds to base_msgs__srv__GlobalPathService_Request
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct GlobalPathService_Request {
    /// Request 1: Type of global planning
    pub global_planner_type: i32,

    /// Request 2: Map
    pub pnc_map: super::super::msg::rmw::PNCMap,

}



impl Default for GlobalPathService_Request {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !base_msgs__srv__GlobalPathService_Request__init(&mut msg as *mut _) {
        panic!("Call to base_msgs__srv__GlobalPathService_Request__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for GlobalPathService_Request {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__srv__GlobalPathService_Request__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__srv__GlobalPathService_Request__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__srv__GlobalPathService_Request__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for GlobalPathService_Request {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for GlobalPathService_Request where Self: Sized {
  const TYPE_NAME: &'static str = "base_msgs/srv/GlobalPathService_Request";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__base_msgs__srv__GlobalPathService_Request() }
  }
}


#[link(name = "base_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__base_msgs__srv__GlobalPathService_Response() -> *const std::ffi::c_void;
}

#[link(name = "base_msgs__rosidl_generator_c")]
extern "C" {
    fn base_msgs__srv__GlobalPathService_Response__init(msg: *mut GlobalPathService_Response) -> bool;
    fn base_msgs__srv__GlobalPathService_Response__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<GlobalPathService_Response>, size: usize) -> bool;
    fn base_msgs__srv__GlobalPathService_Response__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<GlobalPathService_Response>);
    fn base_msgs__srv__GlobalPathService_Response__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<GlobalPathService_Response>, out_seq: *mut rosidl_runtime_rs::Sequence<GlobalPathService_Response>) -> bool;
}

// Corresponds to base_msgs__srv__GlobalPathService_Response
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct GlobalPathService_Response {
    /// Response: Global path
    pub global_path: nav_msgs::msg::rmw::Path,

}



impl Default for GlobalPathService_Response {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !base_msgs__srv__GlobalPathService_Response__init(&mut msg as *mut _) {
        panic!("Call to base_msgs__srv__GlobalPathService_Response__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for GlobalPathService_Response {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__srv__GlobalPathService_Response__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__srv__GlobalPathService_Response__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__srv__GlobalPathService_Response__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for GlobalPathService_Response {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for GlobalPathService_Response where Self: Sized {
  const TYPE_NAME: &'static str = "base_msgs/srv/GlobalPathService_Response";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__base_msgs__srv__GlobalPathService_Response() }
  }
}


#[link(name = "base_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__base_msgs__srv__PNCMapService_Request() -> *const std::ffi::c_void;
}

#[link(name = "base_msgs__rosidl_generator_c")]
extern "C" {
    fn base_msgs__srv__PNCMapService_Request__init(msg: *mut PNCMapService_Request) -> bool;
    fn base_msgs__srv__PNCMapService_Request__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<PNCMapService_Request>, size: usize) -> bool;
    fn base_msgs__srv__PNCMapService_Request__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<PNCMapService_Request>);
    fn base_msgs__srv__PNCMapService_Request__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<PNCMapService_Request>, out_seq: *mut rosidl_runtime_rs::Sequence<PNCMapService_Request>) -> bool;
}

// Corresponds to base_msgs__srv__PNCMapService_Request
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct PNCMapService_Request {
    /// Request: Type of map
    pub map_type: i32,

}



impl Default for PNCMapService_Request {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !base_msgs__srv__PNCMapService_Request__init(&mut msg as *mut _) {
        panic!("Call to base_msgs__srv__PNCMapService_Request__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for PNCMapService_Request {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__srv__PNCMapService_Request__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__srv__PNCMapService_Request__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__srv__PNCMapService_Request__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for PNCMapService_Request {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for PNCMapService_Request where Self: Sized {
  const TYPE_NAME: &'static str = "base_msgs/srv/PNCMapService_Request";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__base_msgs__srv__PNCMapService_Request() }
  }
}


#[link(name = "base_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__base_msgs__srv__PNCMapService_Response() -> *const std::ffi::c_void;
}

#[link(name = "base_msgs__rosidl_generator_c")]
extern "C" {
    fn base_msgs__srv__PNCMapService_Response__init(msg: *mut PNCMapService_Response) -> bool;
    fn base_msgs__srv__PNCMapService_Response__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<PNCMapService_Response>, size: usize) -> bool;
    fn base_msgs__srv__PNCMapService_Response__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<PNCMapService_Response>);
    fn base_msgs__srv__PNCMapService_Response__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<PNCMapService_Response>, out_seq: *mut rosidl_runtime_rs::Sequence<PNCMapService_Response>) -> bool;
}

// Corresponds to base_msgs__srv__PNCMapService_Response
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct PNCMapService_Response {
    /// Response: Map
    pub pnc_map: super::super::msg::rmw::PNCMap,

}



impl Default for PNCMapService_Response {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !base_msgs__srv__PNCMapService_Response__init(&mut msg as *mut _) {
        panic!("Call to base_msgs__srv__PNCMapService_Response__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for PNCMapService_Response {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__srv__PNCMapService_Response__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__srv__PNCMapService_Response__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_msgs__srv__PNCMapService_Response__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for PNCMapService_Response {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for PNCMapService_Response where Self: Sized {
  const TYPE_NAME: &'static str = "base_msgs/srv/PNCMapService_Response";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__base_msgs__srv__PNCMapService_Response() }
  }
}






#[link(name = "base_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_service_type_support_handle__base_msgs__srv__GlobalPathService() -> *const std::ffi::c_void;
}

// Corresponds to base_msgs__srv__GlobalPathService
#[allow(missing_docs, non_camel_case_types)]
pub struct GlobalPathService;

impl rosidl_runtime_rs::Service for GlobalPathService {
    type Request = GlobalPathService_Request;
    type Response = GlobalPathService_Response;

    fn get_type_support() -> *const std::ffi::c_void {
        // SAFETY: No preconditions for this function.
        unsafe { rosidl_typesupport_c__get_service_type_support_handle__base_msgs__srv__GlobalPathService() }
    }
}




#[link(name = "base_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_service_type_support_handle__base_msgs__srv__PNCMapService() -> *const std::ffi::c_void;
}

// Corresponds to base_msgs__srv__PNCMapService
#[allow(missing_docs, non_camel_case_types)]
pub struct PNCMapService;

impl rosidl_runtime_rs::Service for PNCMapService {
    type Request = PNCMapService_Request;
    type Response = PNCMapService_Response;

    fn get_type_support() -> *const std::ffi::c_void {
        // SAFETY: No preconditions for this function.
        unsafe { rosidl_typesupport_c__get_service_type_support_handle__base_msgs__srv__PNCMapService() }
    }
}


