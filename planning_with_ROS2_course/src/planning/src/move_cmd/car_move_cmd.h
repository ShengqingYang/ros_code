#ifndef __CAR_MOVE_CMD_H__
#define __CAR_MOVE_CMD_H__

#include "rclcpp/rclcpp.hpp"
#include "base_msgs/msg/local_trajectory.hpp"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "tf2_ros/transform_broadcaster.h"
#include <cmath>
#include "config_reader.h"
#include "main_car_info.h"

namespace Planning
{
	using namespace std::chrono_literals;
	using std::placeholders::_1;

	using base_msgs::msg::LocalTrajectory;
	using geometry_msgs::msg::TransformStamped;
	using tf2_ros::TransformBroadcaster;

	struct car_param
	{
		double pos_x_ = 0.0;      // Position x
		double pos_y_ = 0.0;      // Position y
		double theta_ = 0.0;      // theta
		double speed_ = 0.0;      // speed
	};

	class CarMoveCmd : public rclcpp::Node
	{
	public:
		CarMoveCmd();
	
	private:
		void car_broadcast_tf(const LocalTrajectory::SharedPtr trajectory);     // Broadcasting the coordinate transform of main car

	private:
		std::unique_ptr<ConfigReader> move_cmd_config_;                         // Configuration
		std::shared_ptr<TransformBroadcaster> broadcaster_;                     // Broadcasting
		rclcpp::Subscription<LocalTrajectory>::SharedPtr local_trajectory_sub_; // Trajectory subscription
		std::shared_ptr<VehicleBase> car_;                                      // Main car object, used for initializing
		car_param car_param_;                                                   // Main car parameters
	};
}

#endif // __CAR_MOVE_CMD_H__