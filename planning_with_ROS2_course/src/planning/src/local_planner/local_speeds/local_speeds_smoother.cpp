#include "local_speeds_smoother.h"
namespace Planning
{
	LocalSpeedsSmoother::LocalSpeedsSmoother()
	{
		RCLCPP_INFO(rclcpp::get_logger("LocalSpeedsSmoother"), "LocalSpeedsSmoother initialized.");

		local_speeds_config_ = std::make_unique<ConfigReader>();
		local_speeds_config_->read_local_path_config();
	}
	void LocalSpeedsSmoother::smooth_local_speeds(LocalSpeeds speeds)
	{
		RCLCPP_INFO(rclcpp::get_logger("local_speed"), "local speed smoothened");
		(void)speeds;
	}
}