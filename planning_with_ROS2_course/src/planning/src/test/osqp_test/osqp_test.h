#ifndef __OSQP_TEST_H__
#define __OSQP_TEST_H__

#include "rclcpp/rclcpp.hpp"
#include <Eigen/Dense>
#include <OsqpEigen/OsqpEigen.h>

namespace Planning
{
	class OsqpTest : public rclcpp::Node
	{
	public:
		OsqpTest();
		void test_problem();
	};

} // namespace Planning

#endif // __OSQP_TEST_H__