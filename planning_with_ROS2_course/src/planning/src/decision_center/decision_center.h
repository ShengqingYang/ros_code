#ifndef __DECISION_CENTER_H__
#define __DECISION_CENTER_H__

#include "rclcpp/rclcpp.hpp"
#include "config_reader.h"
#include "vehicle_info_base.h"
#include "main_car_info.h"
#include "obs_car_info.h"

namespace Planning
{
	// 
	constexpr double min_speed = 0.03;
	enum class SLPointType  // Type of lane change points
	{
		LEFT_PASS,    // Round from left
		RIGHT_PASS,   // Round from right
		STOP,         // Stop point
		START,        // Start point of the whole process
		END           // End point of the whole process
	};

	enum class STPointType
	{
		GIVE_WAY,      // Let go
		RUSH_OUT,      // Rush out
		STOP,          // Stop point
		START,         // Start point of the entire process
		END            // End point of the entire process
	};

	struct SLPoint
	{
		double s_ = 0.0;
		double l_ = 0.0;
		int type_ = 0;
	};

	struct STPoint
	{
		double t_           = 0.0;
		double s_2path_     = 0.0;
		double ds_dt_2path_ = 0.0;
		double t0_          = 0.0;  // Start time point
		double s0_          = 0.0;  // Start location point
		int type_           = 0;
	};

	class DecisionCenter
	{
	public:
		DecisionCenter();
		void make_path_decision(const std::shared_ptr<VehicleBase> & car, 
														const std::vector<std::shared_ptr<VehicleBase>> & obses);  // Path decision

		void make_speed_decision(const std::shared_ptr<VehicleBase> & car, 
														const std::vector<std::shared_ptr<VehicleBase>> & obses);  // Speed decision
		
		inline std::vector<SLPoint> sl_points() const { return sl_points_; }               // Path change point
		inline std::vector<STPoint> st_points() const { return st_points_; }               // Speed change point
	private:
		std::unique_ptr<ConfigReader> decision_config_;
		std::vector<SLPoint> sl_points_;                  // Path change point
		std::vector<STPoint> st_points_;                  // Speed change point

	};
} // namespace Planning

#endif // __DECISION_CENTER_H__