#ifndef __GLOBAL_PLANNER_BASE_H__
#define __GLOBAL_PLANNER_BASE_H__

#include "rclcpp/rclcpp.hpp"
#include "base_msgs/msg/pnc_map.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"
#include "nav_msgs/msg/path.hpp"
#include "config_reader.h"

namespace Planning
{
	using base_msgs::msg::PNCMap;
	using geometry_msgs::msg::PoseStamped;
	using nav_msgs::msg::Path;

	enum class GlobalPlannerType
	{
		NORMAL
	};

	class GlobalPlannerBase
	{
	public:
		virtual Path search_global_path(const PNCMap &pnc_map) = 0; // search global map
		inline Path global_path() const {return global_path_; }     // Obtain global path
		virtual ~GlobalPlannerBase() {}
	protected:
		std::unique_ptr<ConfigReader> global_planner_config_;       // Configuration
		int global_planner_type_ = 0;                               // Type
		Path global_path_;                                          // Global path
	};
} // namespace Planning

#endif // __GLOBAL_PLANNER_BASE_H__