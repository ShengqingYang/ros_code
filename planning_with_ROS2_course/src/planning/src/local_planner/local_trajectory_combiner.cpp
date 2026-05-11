#include "local_trajectory_combiner.h"

namespace Planning
{
	LocalTrajectoryCombiner::LocalTrajectoryCombiner()
	{
		RCLCPP_INFO(rclcpp::get_logger("LocalTrajectoryCombiner"), "LocalTrajectoryCombiner initialized.");

		// Read configuration files
		trajectory_config_ = std::make_unique<ConfigReader>();
	}

	// synthesis the trajectory
	LocalTrajectory LocalTrajectoryCombiner::combine_trajectory(const LocalPath &path, const LocalSpeeds &speeds)
	{
		const int path_size      = path.local_path.size();
		const int speeds_size    = speeds.local_speeds.size();
		local_trajectory_.header = path.header;
		local_trajectory_.local_trajectory.clear();

		if (path_size < 3 || speeds_size < 3)
		{
			RCLCPP_WARN(rclcpp::get_logger("trajectory"), "Local path or speed empty!");
			return local_trajectory_;
		}

		LocalTrajectoryPoint point_tmp;
		for (int i = 0; i < path_size; ++i)
		{
			// Path assignment
			point_tmp.path_point = path.local_path[i];
			
			// Speed assignment
			if (i < speeds_size)    // The path can be assigned with speed index since the path length is dynamically variable.
			{
				point_tmp.speed_point = speeds.local_speeds[i];
			}

			// Trajectory assignment
			local_trajectory_.local_trajectory.emplace_back(point_tmp);
		}

		RCLCPP_INFO(rclcpp::get_logger("trajectory"), "Trajectory combined, size = %ld", local_trajectory_.local_trajectory.size());
		return local_trajectory_;
	}
}