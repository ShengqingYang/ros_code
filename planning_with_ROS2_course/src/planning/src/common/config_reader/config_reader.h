#ifndef __CONFIG_READER_H__
#define __CONFIG_READER_H__

#include "rclcpp/rclcpp.hpp"
#include <yaml-cpp/yaml.h>
#include <ament_index_cpp/get_package_share_directory.hpp>
#include <unordered_map>

namespace Planning
{
	enum class ScenarioType
	{
		LANE_FOLLOW,
		STATIC_OBS,
		ONLANE_OBS,
		DYNAMIC_OBS
	};

	struct ScenarioStruct
	{
		int type_    = 0;           // Scenario
		int obs_num_ = 0;           // Number of obstacles
	};

	struct VehicleStruct     // The architecture of this struct should be consistent with the architecture of the yaml file
	{
		int id_            = 0;
		std::string frame_ = "";
		double length_     = 0.0;
		double width_      = 0.0;
		double pose_x_     = 0.0;
		double pose_y_     = 0.0;
		double pose_theta_ = 0.0;
		double speed_ori_  = 0.0;
	};

	struct PNCMapStruct
	{
		std::string frame_ = "";
		int type_ = 0;
		double road_length_ = 0.0;
		double road_half_width_ = 0.0;
		double segment_len_ = 0.0;
		double speed_limit_ = 0.0;
	};

	struct GlobalPathStruct
	{
		int type_ = 0;
	};

	struct ReferLineStruct
	{
		int type_ = 0;
		int front_size_ = 0;
		int back_size_ = 0;
	};

	struct LocalPathStruct
	{
		int curve_type_ = 0;
		int path_size_ = 0;
	};

	struct LocalSpeedsStruct
	{
		int speed_size_ = 0;
	};

	struct DecisionStruct
	{
		double safe_dis_l_ = 0.0;
		double safe_dis_s_ = 0.0;
	};

	struct ProcessStruct
	{
		double obs_dis_ = 0.0;
	};

	class ConfigReader
	{
	public:
		ConfigReader();

		// scenario
		void read_scenario_config();
		inline ScenarioStruct scenario() { return scenario_; }

		// Vehicle config reader
		void read_vehicle_config(VehicleStruct & vehicle, const std::string & name);
		void read_vehicles_config();

		inline VehicleStruct main_car() const { return main_car_; }
		inline VehicleStruct obs_car1() const { return obs_car1_; }
		inline VehicleStruct obs_car2() const { return obs_car2_; }
		inline VehicleStruct obs_car3() const { return obs_car3_; }

		inline std::unordered_map<int, VehicleStruct> obs_pair() const { return obs_pair_; }

		// PNC map config reader
		void read_pnc_map_config();
		inline PNCMapStruct pnc_map() const { return pnc_map_; }

		// Global path config reader
		void read_global_path_config();
		inline GlobalPathStruct global_path() const { return global_path_; }

		// Refer line config reader
		void read_reference_line_config();
		inline ReferLineStruct refer_line() const { return refer_line_; }

		// Local path config reader
		void read_local_path_config();
		inline LocalPathStruct local_path() const { return local_path_; }

		// Local speeds config reader
		void read_local_speeds_config();
		inline LocalSpeedsStruct local_speeds() const { return local_speeds_; }

		// Decision config reader
		void read_decision_config();
		inline DecisionStruct decision() const { return decision_; }

		// Planning process config reader
		void read_planning_process_config();
		inline ProcessStruct process() const { return process_; }

		// Move cmd config reader
		void read_move_cmd_config();

	private:
		YAML::Node scenario_config;
		YAML::Node planning_config;

		// Scenario
		ScenarioStruct scenario_;

		// Instantiate vehicles
		VehicleStruct main_car_;
		VehicleStruct obs_car1_;
		VehicleStruct obs_car2_;
		VehicleStruct obs_car3_;
		std::unordered_map<int, VehicleStruct> obs_pair_;

		// Instantiate map
		PNCMapStruct pnc_map_;

		// Instantiate lines
		GlobalPathStruct global_path_;

		// Instantiate refer line
		ReferLineStruct refer_line_;

		// Instantiate local path
		LocalPathStruct local_path_;

		// Instantiate local speeds
		LocalSpeedsStruct local_speeds_;

		// Instantiate decision
		DecisionStruct decision_;

		// Instantiate process
		ProcessStruct process_;
	};
} // Namespace Planning

#endif // __CONFIG_READER_H__