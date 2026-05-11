#include "global_path_server.h"

namespace Planning
{
	GlobalPathServer::GlobalPathServer()
	: Node("global_path_server_node")
	{
		RCLCPP_INFO(this->get_logger(), "Global Path Server node has been started.");

		// Create two global path distributors
		global_path_pub_ = this->create_publisher<Path>("global_path", 10);
		global_path_rviz_pub_ = this->create_publisher<Marker>("global_path_rviz", 10);

		// Create global path server
		global_path_server_ = this->create_service<GlobalPathService>(
			"global_path_server",
			std::bind(&GlobalPathServer::response_global_path_callback, this, _1, _2)
		);
	}

	// Global path callback
	void GlobalPathServer::response_global_path_callback(const std::shared_ptr<GlobalPathService::Request> request,
		const std::shared_ptr<GlobalPathService::Response> response)
	{
		// Receive request, multi-states
		switch (request->global_planner_type)
		{
		case static_cast<int>(GlobalPlannerType::NORMAL):
			global_planner_base_ = std::make_shared<GlobalPlannerNormal>();
			break;
		default:
			RCLCPP_WARN(this->get_logger(), "Invalid global planner type! ");
			return ;
		}
		// check whether request is null.
		if (request->pnc_map.midline.points.empty())
		{
			RCLCPP_ERROR(this->get_logger(), "PNC map is empty, global path cannot be created.");
			return ;
		}

		// Search and respond to global paths
		const auto global_path = global_planner_base_->search_global_path(request->pnc_map);
		response->global_path = global_path;

		// distribute global path for global planning
		global_path_pub_->publish(global_path);
		RCLCPP_INFO(this->get_logger(), "Global path published.");

		// distribute global path for rviz
		const auto global_path_rviz = path2marker(global_path);
		global_path_rviz_pub_->publish(global_path_rviz);
		RCLCPP_INFO(this->get_logger(), "Global path for rviz published");

	}

	Marker GlobalPathServer::path2marker(const Path & path)
	{
		Marker path_rviz_;
		path_rviz_.header       = path.header;
		path_rviz_.ns           = "global_path";
		path_rviz_.id           = 0;
		path_rviz_.action       = Marker::ADD;
		path_rviz_.type         = Marker::LINE_STRIP;
		path_rviz_.scale.x      = 0.05;      // Line width
		path_rviz_.color.a      = 1.0;       // Non-transparency
		path_rviz_.color.r      = 0.8;       // Red color
		path_rviz_.color.g      = 0.0;       // Green color
		path_rviz_.color.b      = 0.0;       // Blue color
		path_rviz_.lifetime     = rclcpp::Duration::max(); // Achieve maximal duration
		path_rviz_.frame_locked = true;                    // Fix the coordinate system

		Point p_tmp;

		for (const auto & pose : path.poses)
		{
			p_tmp.x = pose.pose.position.x;
			p_tmp.y = pose.pose.position.y;
			path_rviz_.points.emplace_back(p_tmp);
		}

		return path_rviz_;
	}

} // namespace Planning

int main(int argc, char * argv[])
{
	rclcpp::init(argc, argv);
	auto node = std::make_shared<Planning::GlobalPathServer>();
	rclcpp::spin(node);
	rclcpp::shutdown();
	return 0;
}