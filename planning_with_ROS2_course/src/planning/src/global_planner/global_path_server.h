#ifndef __GLOBAL_PATH_SERVER_H__
#define __GLOBAL_PATH_SERVER_H__

#include "rclcpp/rclcpp.hpp"
#include "base_msgs/srv/global_path_service.hpp"
#include "geometry_msgs/msg/point.hpp"
#include "visualization_msgs/msg/marker.hpp"
#include "global_planner_normal.h"

namespace Planning
{
	using base_msgs::srv::GlobalPathService;
	using geometry_msgs::msg::Point;
	using visualization_msgs::msg::Marker;

	using std::placeholders::_1;
	using std::placeholders::_2;


	class GlobalPathServer : public rclcpp::Node
	{
	public:
		GlobalPathServer();

	private:
		void response_global_path_callback(const std::shared_ptr<GlobalPathService::Request> request, 
																			const std::shared_ptr<GlobalPathService::Response> response);

		Marker path2marker(const Path & path); // Only converting path into marker type can the response be assigned to rviz

	private:
		// Global path creator
		std::shared_ptr<GlobalPlannerBase> global_planner_base_;
		// Global path distributor
		rclcpp::Publisher<Path>::SharedPtr global_path_pub_;
		// Global path distributor for rviz (Not an array but a single marker)
		rclcpp::Publisher<Marker>::SharedPtr global_path_rviz_pub_;
		// Global path server
		rclcpp::Service<GlobalPathService>::SharedPtr global_path_server_;
	};
} // namespace Planning


#endif // __GLOBAL_PATH_SERVER_H__