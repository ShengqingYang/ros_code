#ifndef __REFERENCE_LINE_SMOOTHER_H__
#define __REFERENCE_LINE_SMOOTHER_H__

#include "rclcpp/rclcpp.hpp"
#include "base_msgs/msg/referline.hpp"
#include <Eigen/Dense>
#include <OsqpEigen/OsqpEigen.h>
#include <cmath>
#include "config_reader.h"

namespace Planning
{
	using base_msgs::msg::Referline;
	class ReferenceLineSmoother
	{
	public:
		ReferenceLineSmoother();
		void smooth_reference_line(Referline & refer_line);

	private:
		std::unique_ptr<ConfigReader> reference_line_config_; // Configuration
		const double w1 = 100.0;
		const double w2 = 10.0;
		const double w3 = 1.0;
	};
}

#endif // __REFERENCE_LINE_SMOOTHER_H__