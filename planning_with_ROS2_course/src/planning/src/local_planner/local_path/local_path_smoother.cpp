#include "local_path_smoother.h"
namespace Planning
{
	LocalPathSmoother::LocalPathSmoother()
	{
		RCLCPP_INFO(rclcpp::get_logger("LocalPathSmoother"), "LocalPathSmoother initialized.");

	}
	void LocalPathSmoother::smooth_local_path(LocalPath &path)
	{
		RCLCPP_INFO(rclcpp::get_logger("local_path"), "local_path smoothed");
		(void)path;
		
	}
}