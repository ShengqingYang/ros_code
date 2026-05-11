#ifndef __REFERENCE_LINE_CREATOR_H__
#define __REFERENCE_LINE_CREATOR_H__

#include "rclcpp/rclcpp.hpp"
#include "base_msgs/msg/referline_point.hpp"
#include "base_msgs/msg/referline.hpp"
#include "nav_msgs/msg/path.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"
#include <cmath>

#include "config_reader.h"
#include "curve.h"
#include "reference_line_smoother.h"

namespace Planning
{
	using base_msgs::msg::Referline;
	using base_msgs::msg::ReferlinePoint;
	using geometry_msgs::msg::PoseStamped;
	using nav_msgs::msg::Path;

	class ReferenceLineCreator
	{
	public:
		ReferenceLineCreator();

		Referline create_reference_line(const Path & global_path, const PoseStamped &target_point); // Generate reference line
		Path referline_to_rviz();

	public:
		inline Referline reference_line() const { return refer_line_; }        // Get reference line
		inline Path reference_line_rviz() const { return refer_line_rviz_; }   // Get reference line for rviz
		inline int match_point_index()    const { return match_point_index_; } // Get match point
		inline int front_index()          const { return front_index_; }       // Get index of the most front point
		inline int back_index()           const { return back_index_; }        // Get index of the most last point

	private:
		std::unique_ptr<ConfigReader> reference_line_config_;        // Configuration
		Referline refer_line_;                                       // Reference line
		Path refer_line_rviz_;                                       // Reference line for rviz
		std::shared_ptr<ReferenceLineSmoother> refer_line_smoother_; // Reference line smoother
		int last_match_point_index_ = -1;                            // index of the last match point in the global path
		int match_point_index_      = -1;                            // Index of current match point in the global path
		int front_index_            = -1;                            // Index of the most front point in the global path
		int back_index_             = -1;                            // Index of the most last point in the global path
	};
}

#endif // __REFERENCE_LINE_CREATOR_H__