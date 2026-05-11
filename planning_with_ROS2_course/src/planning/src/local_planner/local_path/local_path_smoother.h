#ifndef __LOCAL_PATH_SMOOTHER_H__
#define __LOCAL_PATH_SMOOTHER_H__

#include "rclcpp/rclcpp.hpp"
#include "base_msgs/msg/local_path.hpp"
#include <cmath>
#include "config_reader.h"


namespace Planning
{
	using base_msgs::msg::LocalPath;
	class LocalPathSmoother
	{
	public:
		LocalPathSmoother();
		void smooth_local_path(LocalPath & path);
	private:
		std::unique_ptr<ConfigReader> local_path_config_;
	};
}

#endif // __LOCAL_PATH_SMOOTHER_H__