#ifndef __LOCAL_SPEEDS_SMOOTHER_H__
#define __LOCAL_SPEEDS_SMOOTHER_H__

#include "rclcpp/rclcpp.hpp"
#include "base_msgs/msg/local_speeds.hpp"
#include "config_reader.h"

#include <cmath>

namespace Planning
{
	using base_msgs::msg::LocalSpeeds;

	class LocalSpeedsSmoother
	{
	private:
		std::unique_ptr<ConfigReader> local_speeds_config_;

	public:
		LocalSpeedsSmoother();
		void smooth_local_speeds(LocalSpeeds speeds);
	};
}

#endif // __LOCAL_SPEEDS_SMOOTHER_H__