#include "planning_process.h"

int main(int argc, char * argv[])
{
	rclcpp::init(argc, argv);
	RCLCPP_INFO(rclcpp::get_logger("planning_process_main"), "Starting the planning node...");
	auto node = std::make_shared<Planning::PlanningProcess>();
	if (!node->process())
	{
		RCLCPP_ERROR(node->get_logger(), "Planning process failed to execute.");
		rclcpp::shutdown();
		return 1;
	}
	rclcpp::spin(node);
	rclcpp::shutdown();
	return 0;
}