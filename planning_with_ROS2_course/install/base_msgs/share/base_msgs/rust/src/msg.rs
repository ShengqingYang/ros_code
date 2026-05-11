#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};



// Corresponds to base_msgs__msg__PNCMap
/// PNC map

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct PNCMap {
    /// Message header
    pub header: std_msgs::msg::Header,

    /// Width of road
    pub road_length: f64,

    /// Half width of road
    pub road_half_width: f64,

    /// Left boundary
    pub left_boundary: visualization_msgs::msg::Marker,

    /// Right boundary
    pub right_boundary: visualization_msgs::msg::Marker,

    /// Middle line
    pub midline: visualization_msgs::msg::Marker,

}



impl Default for PNCMap {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::PNCMap::default())
  }
}

impl rosidl_runtime_rs::Message for PNCMap {
  type RmwMsg = super::msg::rmw::PNCMap;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        road_length: msg.road_length,
        road_half_width: msg.road_half_width,
        left_boundary: visualization_msgs::msg::Marker::into_rmw_message(std::borrow::Cow::Owned(msg.left_boundary)).into_owned(),
        right_boundary: visualization_msgs::msg::Marker::into_rmw_message(std::borrow::Cow::Owned(msg.right_boundary)).into_owned(),
        midline: visualization_msgs::msg::Marker::into_rmw_message(std::borrow::Cow::Owned(msg.midline)).into_owned(),
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
      road_length: msg.road_length,
      road_half_width: msg.road_half_width,
        left_boundary: visualization_msgs::msg::Marker::into_rmw_message(std::borrow::Cow::Borrowed(&msg.left_boundary)).into_owned(),
        right_boundary: visualization_msgs::msg::Marker::into_rmw_message(std::borrow::Cow::Borrowed(&msg.right_boundary)).into_owned(),
        midline: visualization_msgs::msg::Marker::into_rmw_message(std::borrow::Cow::Borrowed(&msg.midline)).into_owned(),
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      road_length: msg.road_length,
      road_half_width: msg.road_half_width,
      left_boundary: visualization_msgs::msg::Marker::from_rmw_message(msg.left_boundary),
      right_boundary: visualization_msgs::msg::Marker::from_rmw_message(msg.right_boundary),
      midline: visualization_msgs::msg::Marker::from_rmw_message(msg.midline),
    }
  }
}


// Corresponds to base_msgs__msg__ReferlinePoint
/// Reference line points

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct ReferlinePoint {
    /// Position and navigation
    pub pose: geometry_msgs::msg::PoseStamped,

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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::ReferlinePoint::default())
  }
}

impl rosidl_runtime_rs::Message for ReferlinePoint {
  type RmwMsg = super::msg::rmw::ReferlinePoint;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        pose: geometry_msgs::msg::PoseStamped::into_rmw_message(std::borrow::Cow::Owned(msg.pose)).into_owned(),
        rs: msg.rs,
        rtheta: msg.rtheta,
        rkappa: msg.rkappa,
        rdkappa: msg.rdkappa,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        pose: geometry_msgs::msg::PoseStamped::into_rmw_message(std::borrow::Cow::Borrowed(&msg.pose)).into_owned(),
      rs: msg.rs,
      rtheta: msg.rtheta,
      rkappa: msg.rkappa,
      rdkappa: msg.rdkappa,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      pose: geometry_msgs::msg::PoseStamped::from_rmw_message(msg.pose),
      rs: msg.rs,
      rtheta: msg.rtheta,
      rkappa: msg.rkappa,
      rdkappa: msg.rdkappa,
    }
  }
}


// Corresponds to base_msgs__msg__Referline
/// Reference line

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Referline {
    /// Message header to synchronize the time and coordinates
    pub header: std_msgs::msg::Header,

    /// Path
    pub refer_line: Vec<super::msg::ReferlinePoint>,

}



impl Default for Referline {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::Referline::default())
  }
}

impl rosidl_runtime_rs::Message for Referline {
  type RmwMsg = super::msg::rmw::Referline;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        refer_line: msg.refer_line
          .into_iter()
          .map(|elem| super::msg::ReferlinePoint::into_rmw_message(std::borrow::Cow::Owned(elem)).into_owned())
          .collect(),
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
        refer_line: msg.refer_line
          .iter()
          .map(|elem| super::msg::ReferlinePoint::into_rmw_message(std::borrow::Cow::Borrowed(elem)).into_owned())
          .collect(),
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      refer_line: msg.refer_line
          .into_iter()
          .map(super::msg::ReferlinePoint::from_rmw_message)
          .collect(),
    }
  }
}


// Corresponds to base_msgs__msg__LocalPathPoint
/// Local path points

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct LocalPathPoint {

    // This member is not documented.
    #[allow(missing_docs)]
    pub pose: geometry_msgs::msg::PoseStamped,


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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::LocalPathPoint::default())
  }
}

impl rosidl_runtime_rs::Message for LocalPathPoint {
  type RmwMsg = super::msg::rmw::LocalPathPoint;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        pose: geometry_msgs::msg::PoseStamped::into_rmw_message(std::borrow::Cow::Owned(msg.pose)).into_owned(),
        s: msg.s,
        l: msg.l,
        ds_dt: msg.ds_dt,
        dl_ds: msg.dl_ds,
        dl_dt: msg.dl_dt,
        dds_dt: msg.dds_dt,
        ddl_ds: msg.ddl_ds,
        ddl_dt: msg.ddl_dt,
        theta: msg.theta,
        kappa: msg.kappa,
        dkappa: msg.dkappa,
        rs: msg.rs,
        rtheta: msg.rtheta,
        rkappa: msg.rkappa,
        rdkappa: msg.rdkappa,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        pose: geometry_msgs::msg::PoseStamped::into_rmw_message(std::borrow::Cow::Borrowed(&msg.pose)).into_owned(),
      s: msg.s,
      l: msg.l,
      ds_dt: msg.ds_dt,
      dl_ds: msg.dl_ds,
      dl_dt: msg.dl_dt,
      dds_dt: msg.dds_dt,
      ddl_ds: msg.ddl_ds,
      ddl_dt: msg.ddl_dt,
      theta: msg.theta,
      kappa: msg.kappa,
      dkappa: msg.dkappa,
      rs: msg.rs,
      rtheta: msg.rtheta,
      rkappa: msg.rkappa,
      rdkappa: msg.rdkappa,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      pose: geometry_msgs::msg::PoseStamped::from_rmw_message(msg.pose),
      s: msg.s,
      l: msg.l,
      ds_dt: msg.ds_dt,
      dl_ds: msg.dl_ds,
      dl_dt: msg.dl_dt,
      dds_dt: msg.dds_dt,
      ddl_ds: msg.ddl_ds,
      ddl_dt: msg.ddl_dt,
      theta: msg.theta,
      kappa: msg.kappa,
      dkappa: msg.dkappa,
      rs: msg.rs,
      rtheta: msg.rtheta,
      rkappa: msg.rkappa,
      rdkappa: msg.rdkappa,
    }
  }
}


// Corresponds to base_msgs__msg__LocalPath
/// Path

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct LocalPath {
    /// For sake of synchronization of time and coordinates
    pub header: std_msgs::msg::Header,

    /// Path
    pub local_path: Vec<super::msg::LocalPathPoint>,

}



impl Default for LocalPath {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::LocalPath::default())
  }
}

impl rosidl_runtime_rs::Message for LocalPath {
  type RmwMsg = super::msg::rmw::LocalPath;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        local_path: msg.local_path
          .into_iter()
          .map(|elem| super::msg::LocalPathPoint::into_rmw_message(std::borrow::Cow::Owned(elem)).into_owned())
          .collect(),
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
        local_path: msg.local_path
          .iter()
          .map(|elem| super::msg::LocalPathPoint::into_rmw_message(std::borrow::Cow::Borrowed(elem)).into_owned())
          .collect(),
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      local_path: msg.local_path
          .into_iter()
          .map(super::msg::LocalPathPoint::from_rmw_message)
          .collect(),
    }
  }
}


// Corresponds to base_msgs__msg__LocalSpeedsPoint
/// Speed points

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::LocalSpeedsPoint::default())
  }
}

impl rosidl_runtime_rs::Message for LocalSpeedsPoint {
  type RmwMsg = super::msg::rmw::LocalSpeedsPoint;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        t: msg.t,
        s_2path: msg.s_2path,
        ds_dt_2path: msg.ds_dt_2path,
        dds_dt_2path: msg.dds_dt_2path,
        speed: msg.speed,
        acceleration: msg.acceleration,
        dacceleration: msg.dacceleration,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      t: msg.t,
      s_2path: msg.s_2path,
      ds_dt_2path: msg.ds_dt_2path,
      dds_dt_2path: msg.dds_dt_2path,
      speed: msg.speed,
      acceleration: msg.acceleration,
      dacceleration: msg.dacceleration,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      t: msg.t,
      s_2path: msg.s_2path,
      ds_dt_2path: msg.ds_dt_2path,
      dds_dt_2path: msg.dds_dt_2path,
      speed: msg.speed,
      acceleration: msg.acceleration,
      dacceleration: msg.dacceleration,
    }
  }
}


// Corresponds to base_msgs__msg__LocalSpeeds
/// Speed

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct LocalSpeeds {
    /// Info-header, for sake of the synchronization of time and coordinates
    pub header: std_msgs::msg::Header,

    /// Speed result
    pub local_speeds: Vec<super::msg::LocalSpeedsPoint>,

}



impl Default for LocalSpeeds {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::LocalSpeeds::default())
  }
}

impl rosidl_runtime_rs::Message for LocalSpeeds {
  type RmwMsg = super::msg::rmw::LocalSpeeds;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        local_speeds: msg.local_speeds
          .into_iter()
          .map(|elem| super::msg::LocalSpeedsPoint::into_rmw_message(std::borrow::Cow::Owned(elem)).into_owned())
          .collect(),
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
        local_speeds: msg.local_speeds
          .iter()
          .map(|elem| super::msg::LocalSpeedsPoint::into_rmw_message(std::borrow::Cow::Borrowed(elem)).into_owned())
          .collect(),
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      local_speeds: msg.local_speeds
          .into_iter()
          .map(super::msg::LocalSpeedsPoint::from_rmw_message)
          .collect(),
    }
  }
}


// Corresponds to base_msgs__msg__LocalTrajectoryPoint
/// Trajectory points

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct LocalTrajectoryPoint {

    // This member is not documented.
    #[allow(missing_docs)]
    pub path_point: super::msg::LocalPathPoint,


    // This member is not documented.
    #[allow(missing_docs)]
    pub speed_point: super::msg::LocalSpeedsPoint,

}



impl Default for LocalTrajectoryPoint {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::LocalTrajectoryPoint::default())
  }
}

impl rosidl_runtime_rs::Message for LocalTrajectoryPoint {
  type RmwMsg = super::msg::rmw::LocalTrajectoryPoint;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        path_point: super::msg::LocalPathPoint::into_rmw_message(std::borrow::Cow::Owned(msg.path_point)).into_owned(),
        speed_point: super::msg::LocalSpeedsPoint::into_rmw_message(std::borrow::Cow::Owned(msg.speed_point)).into_owned(),
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        path_point: super::msg::LocalPathPoint::into_rmw_message(std::borrow::Cow::Borrowed(&msg.path_point)).into_owned(),
        speed_point: super::msg::LocalSpeedsPoint::into_rmw_message(std::borrow::Cow::Borrowed(&msg.speed_point)).into_owned(),
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      path_point: super::msg::LocalPathPoint::from_rmw_message(msg.path_point),
      speed_point: super::msg::LocalSpeedsPoint::from_rmw_message(msg.speed_point),
    }
  }
}


// Corresponds to base_msgs__msg__LocalTrajectory
/// Trajectory

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct LocalTrajectory {
    /// Info header to synchronize the time and coordinates
    pub header: std_msgs::msg::Header,

    /// Trajectory
    pub local_trajectory: Vec<super::msg::LocalTrajectoryPoint>,

}



impl Default for LocalTrajectory {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::LocalTrajectory::default())
  }
}

impl rosidl_runtime_rs::Message for LocalTrajectory {
  type RmwMsg = super::msg::rmw::LocalTrajectory;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        local_trajectory: msg.local_trajectory
          .into_iter()
          .map(|elem| super::msg::LocalTrajectoryPoint::into_rmw_message(std::borrow::Cow::Owned(elem)).into_owned())
          .collect(),
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
        local_trajectory: msg.local_trajectory
          .iter()
          .map(|elem| super::msg::LocalTrajectoryPoint::into_rmw_message(std::borrow::Cow::Borrowed(elem)).into_owned())
          .collect(),
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      local_trajectory: msg.local_trajectory
          .into_iter()
          .map(super::msg::LocalTrajectoryPoint::from_rmw_message)
          .collect(),
    }
  }
}


// Corresponds to base_msgs__msg__ObsInfo
/// Obstacles

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::ObsInfo::default())
  }
}

impl rosidl_runtime_rs::Message for ObsInfo {
  type RmwMsg = super::msg::rmw::ObsInfo;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        obs_length: msg.obs_length,
        obs_width: msg.obs_width,
        l: msg.l,
        s: msg.s,
        s_2path: msg.s_2path,
        ds_dt_2path: msg.ds_dt_2path,
        t_in: msg.t_in,
        t_out: msg.t_out,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      obs_length: msg.obs_length,
      obs_width: msg.obs_width,
      l: msg.l,
      s: msg.s,
      s_2path: msg.s_2path,
      ds_dt_2path: msg.ds_dt_2path,
      t_in: msg.t_in,
      t_out: msg.t_out,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      obs_length: msg.obs_length,
      obs_width: msg.obs_width,
      l: msg.l,
      s: msg.s,
      s_2path: msg.s_2path,
      ds_dt_2path: msg.ds_dt_2path,
      t_in: msg.t_in,
      t_out: msg.t_out,
    }
  }
}


// Corresponds to base_msgs__msg__PlotInfo
/// Plotting information

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct PlotInfo {
    /// Info header to synchronize the time and coordinates
    pub header: std_msgs::msg::Header,

    /// Trajectory info
    pub trajectory_info: super::msg::LocalTrajectory,

    /// Obstacle information
    pub obs_info: Vec<super::msg::ObsInfo>,

}



impl Default for PlotInfo {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::PlotInfo::default())
  }
}

impl rosidl_runtime_rs::Message for PlotInfo {
  type RmwMsg = super::msg::rmw::PlotInfo;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        trajectory_info: super::msg::LocalTrajectory::into_rmw_message(std::borrow::Cow::Owned(msg.trajectory_info)).into_owned(),
        obs_info: msg.obs_info
          .into_iter()
          .map(|elem| super::msg::ObsInfo::into_rmw_message(std::borrow::Cow::Owned(elem)).into_owned())
          .collect(),
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
        trajectory_info: super::msg::LocalTrajectory::into_rmw_message(std::borrow::Cow::Borrowed(&msg.trajectory_info)).into_owned(),
        obs_info: msg.obs_info
          .iter()
          .map(|elem| super::msg::ObsInfo::into_rmw_message(std::borrow::Cow::Borrowed(elem)).into_owned())
          .collect(),
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      trajectory_info: super::msg::LocalTrajectory::from_rmw_message(msg.trajectory_info),
      obs_info: msg.obs_info
          .into_iter()
          .map(super::msg::ObsInfo::from_rmw_message)
          .collect(),
    }
  }
}


