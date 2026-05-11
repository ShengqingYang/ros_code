#ifndef __LOCAL_TRAJECTORY_COMBINER_H__
#define __LOCAL_TRAJECTORY_COMBINER_H__

#include "rclcpp/rclcpp.hpp"
#include "base_msgs/msg/local_path.hpp"
#include "base_msgs/msg/local_speeds.hpp"
#include "base_msgs/msg/local_trajectory.hpp"
#include "base_msgs/msg/local_trajectory_point.hpp"
#include "config_reader.h"

namespace Planning
{
	using base_msgs::msg::LocalPath;
	using base_msgs::msg::LocalSpeeds;
	using base_msgs::msg::LocalTrajectory;
	using base_msgs::msg::LocalTrajectoryPoint;

	class LocalTrajectoryCombiner
	{
	public:
		LocalTrajectoryCombiner();
		LocalTrajectory combine_trajectory(const LocalPath & path, const LocalSpeeds & speed);
		inline LocalTrajectory local_trajectory() const { return local_trajectory_; } // Get trajectory
	
	private:
		std::unique_ptr<ConfigReader> trajectory_config_;  // Trajectory configuration
		LocalTrajectory               local_trajectory_;   // Trajectory

	};
}

#endif // __LOCAL_TRAJECTORY_COMBINER_H__