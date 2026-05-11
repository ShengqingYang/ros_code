#include "local_path_planner.h"

namespace Planning
{
	LocalPathPlanner::LocalPathPlanner()
	{
		RCLCPP_INFO(rclcpp::get_logger("LocalPathPlanner"), "LocalPathPlanner initialized.");

		// Load configuration files
		local_path_config_ = std::make_unique<ConfigReader>();
		local_path_config_->read_local_path_config();
		local_path_smoother_ = std::make_shared<LocalPathSmoother>();

	}

	// Create local path
	LocalPath LocalPathPlanner::create_local_path(const Referline &reference_line, 
																								const std::shared_ptr<VehicleBase> &car, 
																								const std::shared_ptr<DecisionCenter> &decision)
	{
		// Initialize local path
		init_local_path();

		// Calculate the sl values to generate the path
		double point_s = car->s();
		LocalPathPoint point_tmp;
		for (int i = 0; i < local_path_config_->local_path().path_size_; ++i)
		{
			// Start point of planning
			point_s += car->ds_dt();      // Here: dt is the step of each frame, Unit of speed here is m/frame instead of m/s
			if (point_s > reference_line.refer_line.back().rs) // If the point is out of the front point of reference line, the jump.
			{
				break;
			}

			// Assign point_tmp with s and ds_dt as well as initialize l and dl_ds
			point_tmp.s      = point_s;
			point_tmp.ds_dt  = car->ds_dt();
			point_tmp.dds_dt = car->dds_dt();

			point_tmp.l      = 0.0;
			point_tmp.dl_ds  = 0.0;
			point_tmp.ddl_ds = 0.0;

			// Calculate l and dl_ds
			const int sl_points_size = decision->sl_points().size();
			for (int j = 0; j < sl_points_size - 1; ++j)
			{
				// Confirm the start state and end state of each segment
				const double start_s      = decision->sl_points()[j].s_;
				const double start_l      = decision->sl_points()[j].l_;
				const double start_dl_ds  = 0.0;
				const double start_ddl_ds = 0.0;

				const double end_s      = decision->sl_points()[j + 1].s_;
				const double end_l      = decision->sl_points()[j + 1].l_;
				const double end_dl_ds  = 0.0;
				const double end_ddl_ds = 0.0;

				// If s of the temporary point is located in segment, then calculate the 5-order polynomial
				if (point_s >= start_s && point_s < end_s)
				{
					const double point_s_2 = point_s * point_s;
					const double point_s_3 = point_s_2 * point_s;
					const double point_s_4 = point_s_3 * point_s;
					const double point_s_5 = point_s_4 * point_s;

					const Eigen::Vector<double, 6> a = PolynomialCurve::quintic_polynomial(start_s, start_l, start_dl_ds, start_ddl_ds,
																																								end_s, end_l, end_dl_ds, end_ddl_ds);

					point_tmp.l = a(0) + a(1) * point_s + a(2) * point_s_2 + a(3) * point_s_3 + a(4) * point_s_4 + a(5) * point_s_5;
					point_tmp.dl_ds = a(1) + 2.0 * a(2) * point_s + 3.0 * a(3) * point_s_2 + 4.0 * a(4) * point_s_3 + 5.0 * a(5) * point_s_4;
					point_tmp.ddl_ds = 2.0 * a(2) + 6.0 * a(3) * point_s + 12.0 * a(4) * point_s_2 + 20.0 * a(5) * point_s_3;
				}
			}
			// Fill the points into the local_path container
			local_path_.local_path.emplace_back(point_tmp);
		}

		// Smoothen the path
		local_path_smoother_->smooth_local_path(local_path_);

		// Convert sl-coordinate system to cartesian coordinate system
		tf2::Quaternion qtn;
		for (auto & point : local_path_.local_path)
		{
			// Calculate the projection
			const double rs = point.s;
			const int match_index = Curve::find_match_point(reference_line, rs);

			const double rx      = reference_line.refer_line[match_index].pose.pose.position.x;
			const double ry      = reference_line.refer_line[match_index].pose.pose.position.y;
			const double rtheta  = reference_line.refer_line[match_index].rtheta;
			const double rkappa  = reference_line.refer_line[match_index].rkappa;
			const double rdkappa = reference_line.refer_line[match_index].rdkappa;

			// Calculate the path point parameter under cartesian coordinate system
			double x, y, theta, kappa, speed, a;
			Curve::frenet_to_cartesian(point.s, point.ds_dt, point.dds_dt,
																point.l, point.dl_ds, point.ddl_ds,
																rs, rx, ry, rtheta, rkappa, rdkappa,
																x, y, theta, speed, a, kappa);
			point.pose.header = local_path_.header;
			point.pose.pose.position.x = x;
			point.pose.pose.position.y = y;
			point.theta                = theta;
			point.kappa                = kappa;

			qtn.setRPY(0.0, 0.0, theta);
			point.pose.pose.orientation.x = qtn.getX();
			point.pose.pose.orientation.y = qtn.getY();
			point.pose.pose.orientation.z = qtn.getZ();
			point.pose.pose.orientation.w = qtn.getW();
		}


		// Calculate the projection point parameters along the path for sake of speed planning
		Curve::cal_projection_param(local_path_);


		RCLCPP_INFO(rclcpp::get_logger("local_path"), "Local path created, size = %ld", local_path_.local_path.size());

		return local_path_;
	}

	// Convert path to rviz
	Path LocalPathPlanner::path_to_rviz()
	{
		local_path_rviz_.header = local_path_.header;
		local_path_rviz_.poses.clear();

		PoseStamped point_tmp;
		point_tmp.header = local_path_rviz_.header;
		for (const auto & point : local_path_.local_path)
		{
			point_tmp.pose = point.pose.pose;
			local_path_rviz_.poses.emplace_back(point_tmp);
		}
		return local_path_rviz_;
	}

	// Initialize local path
	void LocalPathPlanner::init_local_path()
	{
		local_path_.header.frame_id = local_path_config_->pnc_map().frame_;  // Coordinate
		local_path_.header.stamp    = rclcpp::Clock().now();                 // Update time stamp for each frame
		local_path_.local_path.clear();                                      // Clear each frame before operation
	}
}