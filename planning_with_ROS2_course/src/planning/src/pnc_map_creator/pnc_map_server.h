#ifndef __PNC_MAP_SERVER_H__
#define __PNC_MAP_SERVER_H__

#include "rclcpp/rclcpp.hpp"
#include "base_msgs/srv/pnc_map_service.hpp"
#include "pnc_map_creator_straight.h"
#include "pnc_map_creator_sturn.h"

namespace Planning
{
	using base_msgs::srv::PNCMapService;
	using std::placeholders::_1;
	using std::placeholders::_2;

	class PNCMapServer : public rclcpp::Node
	{
	public:
		PNCMapServer();

	private:
		void response_pnc_map_callback(const std::shared_ptr<PNCMapService::Request> request,
																	const std::shared_ptr<PNCMapService::Response> response);

	private:
		// Map creator
		std::shared_ptr<PNCMapCreatorBase> map_creator_;
		// Map distributor
		rclcpp::Publisher<PNCMap>::SharedPtr map_pub_;
		// Map marker-array distributor
		rclcpp::Publisher<MarkerArray>::SharedPtr map_rviz_pub_;
		// Map server
		rclcpp::Service<PNCMapService>::SharedPtr map_server_;
	};
}

#endif	// __PNC_MAP_SERVER_H__