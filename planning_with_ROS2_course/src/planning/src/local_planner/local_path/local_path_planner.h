#ifndef __LOCAL_PATH_PLANNER_H__
#define __LOCAL_PATH_PLANNER_H__

#include "rclcpp/rclcpp.hpp"
#include "base_msgs/msg/local_path.hpp"
#include "base_msgs/msg/local_path_point.hpp"
#include "base_msgs/msg/referline.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"
#include "nav_msgs/msg/path.hpp"
#include "tf2/LinearMath/Quaternion.h"
#include <cmath>

#include "config_reader.h"
#include "curve.h"
#include "polynomial_curve.h"
#include "main_car_info.h"
#include "decision_center.h"
#include "local_path_smoother.h"

namespace Planning
{
	using base_msgs::msg::LocalPath;
	using base_msgs::msg::LocalPathPoint;
	using base_msgs::msg::Referline;
	using geometry_msgs::msg::PoseStamped;
	using nav_msgs::msg::Path;

	class LocalPathPlanner
	{
	public:
		LocalPathPlanner();

		// Create local path
		LocalPath create_local_path(const Referline & reference_line,
																const std::shared_ptr<VehicleBase> & car,
																const std::shared_ptr<DecisionCenter> & decision
															);

		// Convert path into rviz data
		Path path_to_rviz();

	private:
		// Initialize the local path
		void init_local_path();

	public:
		inline Path local_path_rviz() const { return local_path_rviz_; }
		inline LocalPath local_path() const { return local_path_; }


	private:
		std::unique_ptr<ConfigReader> local_path_config_;          // Configuration loader
		Path local_path_rviz_;                                   // Local path for rviz
		LocalPath local_path_;                                   // Local path
		std::shared_ptr<LocalPathSmoother> local_path_smoother_; // Local path smoother

	};
}

#endif // __LOCAL_PATH_PLANNER_H__