#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};




// Corresponds to base_msgs__srv__GlobalPathService_Request

// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct GlobalPathService_Request {
    /// Request 1: Type of global planning
    pub global_planner_type: i32,

    /// Request 2: Map
    pub pnc_map: super::msg::PNCMap,

}



impl Default for GlobalPathService_Request {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::srv::rmw::GlobalPathService_Request::default())
  }
}

impl rosidl_runtime_rs::Message for GlobalPathService_Request {
  type RmwMsg = super::srv::rmw::GlobalPathService_Request;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        global_planner_type: msg.global_planner_type,
        pnc_map: super::msg::PNCMap::into_rmw_message(std::borrow::Cow::Owned(msg.pnc_map)).into_owned(),
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      global_planner_type: msg.global_planner_type,
        pnc_map: super::msg::PNCMap::into_rmw_message(std::borrow::Cow::Borrowed(&msg.pnc_map)).into_owned(),
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      global_planner_type: msg.global_planner_type,
      pnc_map: super::msg::PNCMap::from_rmw_message(msg.pnc_map),
    }
  }
}


// Corresponds to base_msgs__srv__GlobalPathService_Response

// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct GlobalPathService_Response {
    /// Response: Global path
    pub global_path: nav_msgs::msg::Path,

}



impl Default for GlobalPathService_Response {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::srv::rmw::GlobalPathService_Response::default())
  }
}

impl rosidl_runtime_rs::Message for GlobalPathService_Response {
  type RmwMsg = super::srv::rmw::GlobalPathService_Response;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        global_path: nav_msgs::msg::Path::into_rmw_message(std::borrow::Cow::Owned(msg.global_path)).into_owned(),
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        global_path: nav_msgs::msg::Path::into_rmw_message(std::borrow::Cow::Borrowed(&msg.global_path)).into_owned(),
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      global_path: nav_msgs::msg::Path::from_rmw_message(msg.global_path),
    }
  }
}


// Corresponds to base_msgs__srv__PNCMapService_Request

// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct PNCMapService_Request {
    /// Request: Type of map
    pub map_type: i32,

}



impl Default for PNCMapService_Request {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::srv::rmw::PNCMapService_Request::default())
  }
}

impl rosidl_runtime_rs::Message for PNCMapService_Request {
  type RmwMsg = super::srv::rmw::PNCMapService_Request;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        map_type: msg.map_type,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      map_type: msg.map_type,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      map_type: msg.map_type,
    }
  }
}


// Corresponds to base_msgs__srv__PNCMapService_Response

// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct PNCMapService_Response {
    /// Response: Map
    pub pnc_map: super::msg::PNCMap,

}



impl Default for PNCMapService_Response {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::srv::rmw::PNCMapService_Response::default())
  }
}

impl rosidl_runtime_rs::Message for PNCMapService_Response {
  type RmwMsg = super::srv::rmw::PNCMapService_Response;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        pnc_map: super::msg::PNCMap::into_rmw_message(std::borrow::Cow::Owned(msg.pnc_map)).into_owned(),
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        pnc_map: super::msg::PNCMap::into_rmw_message(std::borrow::Cow::Borrowed(&msg.pnc_map)).into_owned(),
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      pnc_map: super::msg::PNCMap::from_rmw_message(msg.pnc_map),
    }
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


