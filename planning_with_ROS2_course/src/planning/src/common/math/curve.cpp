#include "curve.h"

namespace Planning
{
	double Curve::NormalizeAngle(const double &angle)   // Constrain the angle into [-pi, pi)
	{
		double a = std::fmod(angle + M_PI, 2.0 * M_PI);
		if (a < 0.0)
		{
			a += (2.0 * M_PI);
		}
		return a - M_PI;
	}

	// Cartesian coordinate system to frenet
	void Curve::cartesian_to_frenet(const double &x, 
																	const double &y, 
																	const double &theta, 
																	const double &speed, 
																	const double &a, 
																	const double &kappa, 
																	const double &rs, 
																	const double &rx, 
																	const double &ry, 
																	const double &rtheta, 
																	const double &rkappa, 
																	const double &rdkappa, 
																	double &s, 
																	double &ds_dt, 
																	double &dds_dt, 
																	double &l, 
																	double &dl_ds, 
																	double &dl_dt, 
																	double &ddl_ds, 
																	double &ddl_dt
																)
	{
		// Calculate s
		s = rs;

		// Calculate l
		const double dx = x - rx;
		const double dy = y - ry;

		const double cos_theta_r = std::cos(rtheta);
		const double sin_theta_r = std::sin(rtheta);

		const double cross_r_x   = cos_theta_r * dy - sin_theta_r * dx;

		l = std::copysign(std::hypot(dx, dy), cross_r_x);  // Copy the sign of the second argument to the first

		// Calculate l'
		const double delta_theta             = theta - rtheta;
		const double tan_delta_theta         = std::tan(delta_theta);
		const double cos_delta_theta         = std::cos(delta_theta);
		const double sin_delta_theta         = std::sin(delta_theta);
		const double one_minus_kappa_times_l = 1 - rkappa * l;
		dl_ds = one_minus_kappa_times_l * tan_delta_theta;

		// Calculate l''
		const double kappa_l_prime = rdkappa * l + rkappa * dl_ds;
		const double delta_theta_prime = one_minus_kappa_times_l / cos_delta_theta * kappa - rkappa;
		ddl_ds = -kappa_l_prime * tan_delta_theta + one_minus_kappa_times_l / (cos_delta_theta * cos_delta_theta) * delta_theta_prime;

		// Calculate ds / dt
		ds_dt = speed * cos_delta_theta / one_minus_kappa_times_l;

		// Calculate d(ds)/dt
		dds_dt = (a * cos_delta_theta - (ds_dt * ds_dt) * (dl_ds * delta_theta_prime - kappa_l_prime)) / one_minus_kappa_times_l;

		// Calculate dl/dt
		dl_dt = speed * sin_delta_theta;

		// d(dl)/dt
		ddl_dt = a * sin_delta_theta;

	}

	// Frenet to cartesian
	void Curve::frenet_to_cartesian(const double &s, 
																	const double &ds_dt, 
																	const double &dds_dt, 
																	const double &l, 
																	const double &dl_ds, 
																	const double &ddl_ds, 
																	const double &rs, 
																	const double &rx, 
																	const double &ry, 
																	const double &rtheta, 
																	const double &rkappa, 
																	const double &rdkappa,
																	double &x, 
																	double &y, 
																	double &theta, 
																	double &speed, 
																	double &a, 
																	double &kappa 
																)
	{
		// Check whether the distance of s and rs is near enough
		if (std::fabs(rs - s) > delta_s_min)
		{
			RCLCPP_ERROR(rclcpp::get_logger("math"), "Reference point s and projection rs do not match! rs = %.2f, s = %.2f", rs, s);
			return ;
		}

		// Calculate x, y
		const double cos_theta_r = std::cos(rtheta);
		const double sin_theta_r = std::sin(rtheta);
		x = rx - sin_theta_r * l;
		y = ry + cos_theta_r * l;

		// Calculate theta
		const double one_minus_kappa_times_l = 1 - kappa * l;
		const double tan_delta_theta         = dl_ds / one_minus_kappa_times_l;
		const double delta_theta             = std::atan2(dl_ds, one_minus_kappa_times_l);
		const double cos_delta_theta         = std::cos(delta_theta);

		theta = NormalizeAngle(delta_theta + rtheta);

		// Calculate kappa
		const double kappa_l_prime = rdkappa * l + rkappa * dl_ds;
		kappa = ((ddl_ds + kappa_l_prime *tan_delta_theta) * (cos_delta_theta * cos_delta_theta) / one_minus_kappa_times_l + rkappa) * 
						cos_delta_theta / one_minus_kappa_times_l;

		// Calculate speed
		speed = std::hypot(ds_dt * one_minus_kappa_times_l, ds_dt * dl_ds);

		// Calculate acceleration
		const double delta_theta_prime = one_minus_kappa_times_l / cos_delta_theta * kappa - rkappa;
		a = dds_dt * one_minus_kappa_times_l / cos_delta_theta + 
				(ds_dt * ds_dt) / cos_delta_theta * (dl_ds * delta_theta_prime - kappa_l_prime);

	}

	// Find match point index (using the last frame)
	int Curve::find_match_point(const Path & path, const int & last_match_point_index, const PoseStamped & target_point)
	{
		const int path_size = path.poses.size();
		if (path_size < 1)
		{
			return path_size - 1;
		}

		// Find minimal distance
		double min_dis = std::numeric_limits<double>::max();
		int closest_index = -1;
		for (int i = 0; i < path_size; ++i)
		{
			double dis = std::hypot(path.poses[i].pose.position.x - target_point.pose.position.x, 
															path.poses[i].pose.position.y - target_point.pose.position.y);
			if (dis < min_dis)
			{
				if (std::abs(last_match_point_index - i) > 100)
				{
					continue; 
				}
				min_dis       = dis;
				closest_index = i;
			}
		}
		return closest_index;
	}
	
	// Find match point index (using reference line)
	int Curve::find_match_point(const Referline &path, const PoseStamped &target_point)
	{
		const int path_size = path.refer_line.size();
		if (path_size < 1)
		{
			return path_size - 1;
		}

		// Find minimal distance
		double min_dis = std::numeric_limits<double>::max();
		int closest_index = -1;
		for (int i = 0; i < path_size; ++i)
		{
			double dis = std::hypot(path.refer_line[i].pose.pose.position.x - target_point.pose.position.x, 
															path.refer_line[i].pose.pose.position.y - target_point.pose.position.y);
			if (dis < min_dis)
			{
				min_dis       = dis;
				closest_index = i;
			}
		}
		return closest_index;
	}

	// Find match point indice along the local path
	int Curve::find_match_point(const LocalPath & path, const PoseStamped &target_point)
	{
		const int path_size = path.local_path.size();
		if (path_size < 1)
		{
			return path_size - 1;
		}

		// Find minimal distance
		double min_dis = std::numeric_limits<double>::max();
		int closest_index = -1;
		for (int i = 0; i < path_size; ++i)
		{
			double dis = std::hypot(path.local_path[i].pose.pose.position.x - target_point.pose.position.x, 
															path.local_path[i].pose.pose.position.y - target_point.pose.position.y);
			if (dis < min_dis)
			{
				min_dis       = dis;
				closest_index = i;
			}
		}
		return closest_index;
	}

	// Find match point index based on rs
	int Curve::find_match_point(const Referline &path, const double &rs)
	{
		const int path_size = path.refer_line.size();
		if (path_size < 1)
		{
			return path_size - 1;
		}

		double min_delta_s = std::numeric_limits<double>::max();
		int closest_index = -1;
		for (int i = 0; i < path_size; ++i)
		{
			double delta_s = std::fabs(rs - path.refer_line[i].rs);
			if (delta_s < min_delta_s)
			{
				min_delta_s   = delta_s;
				closest_index = i;
			}
		}
		return closest_index;
	}

	// Find projection points (reference line)
	void Curve::find_projection_point(const Referline &referline, 
																		const PoseStamped &target_point, 
																		double &rs,
																		double &rx, 
																		double &ry, 
																		double &rtheta, 
																		double &rkappa,
																		double &rdkappa
																	)
	{
		const int match_index = find_match_point(referline, target_point);
		if (match_index < 0)
		{
			return ;
		}
		rx      = referline.refer_line[match_index].pose.pose.position.x;
		ry      = referline.refer_line[match_index].pose.pose.position.y;
		rs      = referline.refer_line[match_index].rs;
		
		rtheta  = referline.refer_line[match_index].rtheta;
		rkappa  = referline.refer_line[match_index].rkappa;
		rdkappa = referline.refer_line[match_index].rdkappa;
	}

	// Find projection points (path)
	void Curve::find_projection_point(const LocalPath &path, 
																		const PoseStamped &target_point, 
																		double &rs, 
																		double &rx, 
																		double &ry, 
																		double &rtheta, 
																		double &rkappa, 
																		double &rdkappa
																	)
	{
		const int match_index = find_match_point(path, target_point);
		if (match_index < 0)
		{
			return ;
		}
		rx      = path.local_path[match_index].pose.pose.position.x;
		ry      = path.local_path[match_index].pose.pose.position.y;
		rs      = path.local_path[match_index].rs;
		
		rtheta  = path.local_path[match_index].rtheta;
		rkappa  = path.local_path[match_index].rkappa;
		rdkappa = path.local_path[match_index].rdkappa;
	}

	// Calculate projection parameters (reference line)
	void Curve::cal_projection_param(Referline & refer_line)
	{
		const int path_size = refer_line.refer_line.size();
		if (path_size < 3)
		{
			RCLCPP_ERROR(rclcpp::get_logger("math"), "Refer_line too short");
			return ;
		}

		// Calculate rs
		double rs = 0.0;
		for (int i =0; i < path_size; ++i)
		{
			if (i == 0)
			{
				rs = 0.0;
			}
			else
			{
				rs += std::hypot(refer_line.refer_line[i].pose.pose.position.y - 
												refer_line.refer_line[i - 1].pose.pose.position.y, 
												refer_line.refer_line[i].pose.pose.position.x - 
												refer_line.refer_line[i - 1].pose.pose.position.x
											);
			}
			refer_line.refer_line[i].rs = rs;
		}

		// Calculate navigation angle
		for (int i = 0; i < path_size - 1; ++i)
		{
			if (i < path_size - 1)
			{
				refer_line.refer_line[i].rtheta = std::atan2(refer_line.refer_line[i + 1].pose.pose.position.y - 
												refer_line.refer_line[i].pose.pose.position.y, 
												refer_line.refer_line[i + 1].pose.pose.position.x - 
												refer_line.refer_line[i].pose.pose.position.x);
			}
			else
			{
				refer_line.refer_line[i].rtheta = std::atan2(refer_line.refer_line[i].pose.pose.position.y - 
												refer_line.refer_line[i - 1].pose.pose.position.y, 
												refer_line.refer_line[i].pose.pose.position.x - 
												refer_line.refer_line[i - 1].pose.pose.position.x);
			}
		}

		// Calculate curvature
		for (int i = 0; i < path_size; ++i)
		{
			if (i < path_size - 1)
			{
				const double dis = std::hypot(refer_line.refer_line[i + 1].pose.pose.position.y - 
												refer_line.refer_line[i].pose.pose.position.y, 
												refer_line.refer_line[i + 1].pose.pose.position.x - 
												refer_line.refer_line[i].pose.pose.position.x
											);
				if (dis <= kMathEpsilon)
				{
					refer_line.refer_line[i].rkappa =  0.0;
				}
				else
				{
					refer_line.refer_line[i].rkappa = (refer_line.refer_line[i + 1].rtheta - refer_line.refer_line[i].rtheta) / dis;
				}
			}
			else
			{
				const double dis = std::hypot(refer_line.refer_line[i].pose.pose.position.y - 
												refer_line.refer_line[i - 1].pose.pose.position.y, 
												refer_line.refer_line[i].pose.pose.position.x - 
												refer_line.refer_line[i - 1].pose.pose.position.x
											);
				
				if (dis <= kMathEpsilon)
				{
					refer_line.refer_line[i].rkappa =  0.0;
				}
				else
				{
					refer_line.refer_line[i].rkappa = (refer_line.refer_line[i].rtheta - refer_line.refer_line[i - 1].rtheta) / dis;
				}
			}
		}

		// Calculate derivative of curvature
		for (int i =0; i < path_size; ++i)
		{
			if (i < path_size - 1)
			{
				const double dis = std::hypot(refer_line.refer_line[i + 1].pose.pose.position.y - 
												refer_line.refer_line[i].pose.pose.position.y, 
												refer_line.refer_line[i + 1].pose.pose.position.x - 
												refer_line.refer_line[i].pose.pose.position.x
											);
				if (dis <= kMathEpsilon)
				{
					refer_line.refer_line[i].rdkappa =  0.0;
				}
				else
				{
					refer_line.refer_line[i].rdkappa = (refer_line.refer_line[i + 1].rkappa - refer_line.refer_line[i].rkappa) / dis;
				}
			}
			else
			{
				const double dis = std::hypot(refer_line.refer_line[i].pose.pose.position.y - 
												refer_line.refer_line[i - 1].pose.pose.position.y, 
												refer_line.refer_line[i].pose.pose.position.x - 
												refer_line.refer_line[i - 1].pose.pose.position.x
											);
				
				if (dis <= kMathEpsilon)
				{
					refer_line.refer_line[i].rdkappa =  0.0;
				}
				else
				{
					refer_line.refer_line[i].rdkappa = (refer_line.refer_line[i].rkappa - refer_line.refer_line[i - 1].rkappa) / dis;
				}
			}
		}


	}

	// Calculate projection point parameters (reference line)
	void Curve::cal_projection_param(LocalPath &local_path)
	{
		const int path_size = local_path.local_path.size();
		if (path_size < 3)
		{
			RCLCPP_ERROR(rclcpp::get_logger("math"), "Refer_line too short");
			return ;
		}

		// Calculate rs
		double rs = 0.0;
		for (int i =0; i < path_size; ++i)
		{
			if (i == 0)
			{
				rs = 0.0;
			}
			else
			{
				rs += std::hypot(local_path.local_path[i].pose.pose.position.y - 
												local_path.local_path[i - 1].pose.pose.position.y, 
												local_path.local_path[i].pose.pose.position.x - 
												local_path.local_path[i - 1].pose.pose.position.x
											);
			}
			local_path.local_path[i].rs = rs;
		}

		// Calculate navigation angle ad curvature which can be assigned directly 
		// since the calculation is ready at conversion from cartesian to frenet
		for (int i = 0; i < path_size; ++i)
		{
			local_path.local_path[i].rtheta = local_path.local_path[i].theta;
			local_path.local_path[i].rkappa = local_path.local_path[i].kappa;

		}

		// Calculate the derivative of curvature
		for (int i =0; i < path_size; ++i)
		{
			if (i < path_size - 1)
			{
				const double dis = std::hypot(local_path.local_path[i + 1].pose.pose.position.y - 
												local_path.local_path[i].pose.pose.position.y, 
												local_path.local_path[i + 1].pose.pose.position.x - 
												local_path.local_path[i].pose.pose.position.x
											);
				if (dis <= kMathEpsilon)
				{
					local_path.local_path[i].rdkappa =  0.0;
				}
				else
				{
					local_path.local_path[i].rdkappa = (local_path.local_path[i + 1].rkappa - local_path.local_path[i].rkappa) / dis;
				}
			}
			else
			{
				const double dis = std::hypot(local_path.local_path[i].pose.pose.position.y - 
												local_path.local_path[i - 1].pose.pose.position.y, 
												local_path.local_path[i].pose.pose.position.x - 
												local_path.local_path[i - 1].pose.pose.position.x
											);
				
				if (dis <= kMathEpsilon)
				{
					local_path.local_path[i].rdkappa =  0.0;
				}
				else
				{
					local_path.local_path[i].rdkappa = (local_path.local_path[i].rkappa - local_path.local_path[i - 1].rkappa) / dis;
				}
			}
		}
	}
}