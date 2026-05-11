#include "pnc_map_server.h"

namespace Planning
{
	// Constructor
	PNCMapServer::PNCMapServer() : Node("pnc_map_server_node")
	{
		RCLCPP_INFO(this->get_logger(), "PNCMapServer node has been initialized.");

		// Map distribution parameters
		map_pub_ = this->create_publisher<PNCMap>("pnc_map", 10);
		map_rviz_pub_ = this->create_publisher<MarkerArray>("pnc_map_markerarray", 10);
		// Map server parameters
		map_server_ = this->create_service<PNCMapService>(
			"pnc_map_server", 
			std::bind(&PNCMapServer::response_pnc_map_callback, this, _1, _2)
		);	
	}
	
	// Responses and distributes map
	void PNCMapServer::response_pnc_map_callback(const std::shared_ptr<PNCMapService::Request> request,
																							const std::shared_ptr<PNCMapService::Response> response)
	{
		// Receive requests, multistates, namely the pointer of parent class points to the objects from child-classes
		switch (request->map_type)
		{
		case static_cast<int>(PNCMapType::STRAIGHT):
			map_creator_ = std::make_shared<PNCMapCreatorStraight>();
			break;
		case static_cast<int>(PNCMapType::STURN):
			map_creator_ = std::make_shared<PNCMapCreatorSTurn>();
			break;
		default:
			RCLCPP_WARN(this->get_logger(), "Invalid map type! ");
			return ;
		}

		// Create and respond to map
		const auto pnc_map = map_creator_->create_pnc_map();
		response->pnc_map = pnc_map;

		// Distribute map, used for planning
		map_pub_->publish(pnc_map);
		RCLCPP_INFO(this->get_logger(), "pnc_map_published");

		// Distribute map, used for rviz
		const auto pnc_map_markerarray = map_creator_->pnc_map_markerarray();
		map_rviz_pub_->publish(pnc_map_markerarray);  // Display for rviz2
		RCLCPP_INFO(this->get_logger(), "pnc_map for rviz2 published");

	}
} // namespace Planning

int main(int argc, char * argv[])
{
	rclcpp::init(argc, argv);
	auto node = std::make_shared<Planning::PNCMapServer>();
	rclcpp::spin(node);
	rclcpp::shutdown();
	return 0;
}