#include "reference_line_creator.h"

namespace Planning
{
	ReferenceLineCreator::ReferenceLineCreator()
	{
		RCLCPP_INFO(rclcpp::get_logger("ReferenceLineCreator"), "ReferenceLineCreator initialized.");
		
		// Read configuration files
		reference_line_config_ = std::make_unique<ConfigReader>();
		reference_line_config_->read_reference_line_config();

		// Create smoother
		refer_line_smoother_ = std::make_shared<ReferenceLineSmoother>();

	}

	Referline ReferenceLineCreator::create_reference_line(const Path & global_path, const PoseStamped &target_point)
	{
		// Check if the global path is empty, if so then return empty reference line.
		if (global_path.poses.empty())
		{
			return refer_line_;
		}

		// Find match points
		match_point_index_ = Curve::find_match_point(global_path, last_match_point_index_, target_point);
		last_match_point_index_ = match_point_index_;                    // Refresh the match_point
		if (match_point_index_ < 0)
		{
			RCLCPP_ERROR(rclcpp::get_logger("reference_line"), "Find match_point_index failed");
			return refer_line_;
		}
		// Calculate the index of the most front point and the most last point in the global path
		const int global_path_size_ = global_path.poses.size();
		front_index_ = global_path_size_ - 1 >= match_point_index_ + reference_line_config_->refer_line().front_size_ ?
									(match_point_index_ + reference_line_config_->refer_line().front_size_) :
									(global_path_size_ - 1);
		back_index_  = (0 <= match_point_index_ - reference_line_config_->refer_line().back_size_) ?
									(match_point_index_ - reference_line_config_->refer_line().back_size_) : 0;
		
		// Fill the reference line
		refer_line_.header.frame_id = reference_line_config_->pnc_map().frame_;
		refer_line_.header.stamp    = rclcpp::Clock().now();
		refer_line_.refer_line.clear();

		ReferlinePoint point_tmp;

		for (int i = back_index_; i <= front_index_; ++i)
		{
			point_tmp.pose = global_path.poses[i];
			refer_line_.refer_line.emplace_back(point_tmp);
		}

		// Smoothen the reference line
		refer_line_smoother_->smooth_reference_line(refer_line_);

		// Calculate the parameter of projection point
		Curve::cal_projection_param(refer_line_);

		RCLCPP_INFO(rclcpp::get_logger("reference_line"), 
								"Reference line created, match point idex = %d, front index = %d, back index = %d, size = %ld", 
								match_point_index_, front_index_, back_index_, refer_line_.refer_line.size());

		return refer_line_;
	}

	Path ReferenceLineCreator::referline_to_rviz()
	{
		refer_line_rviz_.header = refer_line_.header;
		refer_line_rviz_.poses.clear();

		PoseStamped point_tmp;

		for (const auto & point : refer_line_.refer_line)
		{
			point_tmp.header = refer_line_rviz_.header;
			point_tmp.pose   = point.pose.pose;
			refer_line_rviz_.poses.emplace_back(point_tmp);
		}
		return refer_line_rviz_;
	}
}