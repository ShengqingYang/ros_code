#ifndef __PNC_MAP_CREATOR_BASE_H__
#define __PNC_MAP_CREATOR_BASE_H__

#include "rclcpp/rclcpp.hpp"
#include "base_msgs/msg/pnc_map.hpp"
#include "geometry_msgs/msg/point.hpp"
#include "visualization_msgs/msg/marker.hpp"
#include "visualization_msgs/msg/marker_array.hpp"
#include <cmath>
#include "config_reader.h"

namespace Planning
{
	using base_msgs::msg::PNCMap;
	using geometry_msgs::msg::Point;
	using visualization_msgs::msg::Marker;
	using visualization_msgs::msg::MarkerArray;

	// Create map types, strong enumerate
	enum class PNCMapType
	{
		STRAIGHT,
		STURN,
	};

	class PNCMapCreatorBase
	{
	public:
		virtual PNCMap create_pnc_map() = 0;                                           // Generating map
		inline PNCMap      pnc_map()             const {return pnc_map_; }             // Get map
		inline MarkerArray pnc_map_markerarray() const {return pnc_map_markerarray_; } // Get map for rviz

		virtual ~PNCMapCreatorBase() {}

	protected: // Protected type in the class which can be visited by child class whereas invisible for objects.
		std::unique_ptr<ConfigReader> pnc_map_config_;  // Configuration
		int map_type_ = 0;                              // Map type
		PNCMap pnc_map_;                                // Map
		MarkerArray pnc_map_markerarray_;               // Map used for rviz

		Point p_mid_, pl_, pr_;                         // point left, middle, right
		double theta_current_ = 0.0;                    // Current angle
		double len_step_ = 0.0;                         // Length step
		double theta_step_ = 0.0;                       // Angle step
	};
} // namespace Planning

#endif	// __PNC_MAP_CREATOR_BASE_H__