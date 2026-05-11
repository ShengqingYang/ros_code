#ifndef __PLANNING_PROCESS_H__
#define __PLANNING_PROCESS_H__

#include "rclcpp/rclcpp.hpp"

#include "base_msgs/msg/pnc_map.hpp"
#include "base_msgs/srv/global_path_service.hpp"
#include "base_msgs/srv/pnc_map_service.hpp"
#include "base_msgs/msg/local_trajectory.hpp"

#include "base_msgs/msg/obs_info.hpp"
#include "base_msgs/msg/plot_info.hpp"

#include "nav_msgs/msg/path.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"
#include "tf2_ros/static_transform_broadcaster.h"
#include "tf2_ros/buffer.h"
#include "tf2_ros/transform_listener.h"
#include "tf2/LinearMath/Quaternion.h"


#include "config_reader.h"
#include "main_car_info.h"
#include "obs_car_info.h"
#include "reference_line_creator.h"
#include "decision_center.h"
#include "local_path_planner.h"
#include "local_speeds_planner.h"
#include "local_trajectory_combiner.h"

#include <vector>
#include <cmath>
#include <algorithm>

namespace Planning
{
	using namespace std::chrono_literals;
	using base_msgs::msg::LocalTrajectory;
	using base_msgs::msg::ObsInfo;
	using base_msgs::msg::PlotInfo;
	using base_msgs::msg::PNCMap;
	using base_msgs::srv::GlobalPathService;
	using base_msgs::srv::PNCMapService;
	using nav_msgs::msg::Path;
	using geometry_msgs::msg::PoseStamped;
	using tf2_ros::Buffer;
	using tf2_ros::StaticTransformBroadcaster;
	using tf2_ros::TransformListener;

	class PlanningProcess : public rclcpp::Node
	{
	public:
		PlanningProcess();
		bool process();

	private:
		bool planning_init();                                             // initialize process
		void vehicle_spawn(const std::shared_ptr<VehicleBase> & vehicle); // Spawn vehicles
		void get_location(const std::shared_ptr<VehicleBase> & vehicle);  // Listen location of cars

		template <typename T> 
		bool connect_server(const T & client);   // connect to the server based on the type of client. 
		bool map_request();                      // Send map request 
		bool global_path_request();              // Send global path request
		void planning_callback();                // Call back function of the entire process


	public:
		inline PNCMap pnc_map()       const { return pnc_map_; }
		inline Path global_path()     const { return global_path_; } 

	private:
		std::unique_ptr<ConfigReader> process_config_;           // Configuration
		std::shared_ptr<VehicleBase> car_;                       // Main car
		std::vector<std::shared_ptr<VehicleBase>> obses_spawn_;  // All obstacles simulating perspective signals
		std::vector<std::shared_ptr<VehicleBase>> obses_;        // All obstacles in need of consideration
		double obs_dis_ = 0.0;                                   // Considering the distance among obstacles

		std::shared_ptr<StaticTransformBroadcaster> tf_broadcaster_; // Coordinates broadcaster
		std::unique_ptr<Buffer>                     buffer_;         // Buffered objects
		std::shared_ptr<TransformListener>          tf_listener_;    // Location listener

		PNCMap pnc_map_;                                      // Map
		Path global_path_;                                    // Global planning
		rclcpp::Client<PNCMapService>::SharedPtr map_client_; // Map request client, whereas the input data is from server side.
		rclcpp::Client<GlobalPathService>::SharedPtr global_path_client_; // Global path request client

		std::shared_ptr<ReferenceLineCreator> refer_line_creator_; // Reference line creator
		rclcpp::Publisher<Path>::SharedPtr refer_line_pub_;        // Reference line publisher

		std::shared_ptr<DecisionCenter> decider_;                  // Decider

		std::shared_ptr<LocalPathPlanner> local_path_planner_;     // Local path decider
		std::shared_ptr<LocalSpeedsPlanner> local_speeds_planner_; // Speed decider
		rclcpp::Publisher<Path>::SharedPtr local_path_pub_;        // Path publisher

		// Trajectory synthesis, in fact there is no concept of local or global.
		std::shared_ptr<LocalTrajectoryCombiner> local_trajectory_combiner_;
		rclcpp::Publisher<LocalTrajectory>::SharedPtr local_trajectory_pub_;

		// Painter publisher
		rclcpp::Publisher<PlotInfo>::SharedPtr plot_info_pub_;
		
		// Trajectory publisher
		rclcpp::TimerBase::SharedPtr timer_;                       // timer

	};
} // Namespace planning
#endif // __PLANNING_PROCESS_H__