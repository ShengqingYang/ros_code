#include "decision_center.h"

namespace Planning
{
	DecisionCenter::DecisionCenter()
	{
		RCLCPP_INFO(rclcpp::get_logger("DecisionCenter"), "DecisionCenter initialized.");
		decision_config_ = std::make_unique<ConfigReader>();
		decision_config_->read_decision_config();
	}

	// Path decision
	void DecisionCenter::make_path_decision(const std::shared_ptr<VehicleBase> &car, const std::vector<std::shared_ptr<VehicleBase>> &obses)
	{
		if (obses.empty())  // No obstacles
		{
			return;
		}

		// initializing
		sl_points_.clear();

		// Left boundary
		const double left_bound_l = decision_config_->pnc_map().road_half_width_ * 1.5;

		// Right boundary
		const double right_bound_l = -decision_config_->pnc_map().road_half_width_ / 2.0;

		// Calculate the range of obstacles
		const double dis_time = static_cast<double>(decision_config_->local_path().path_size_ - 50);

		// The smallest lane change distance, Start lane change with 30 points in advance
		const double least_length = std::max(car->ds_dt() * dis_time, 30.0);

		// End length of reference line
		const double referline_end_length = decision_config_->refer_line().front_size_ * decision_config_->pnc_map().segment_len_;

		// Calculate lane change points in terms of each obstacle
		SLPoint p;
		for (const auto & obs : obses)
		{
			const double obs_dis_s = obs->s() - car->s(); // Distance from obastacle
			if (obs_dis_s > referline_end_length || // If the distance is farther than the end of the reference line, then not to regard.
					obs_dis_s < -least_length)          // If the distance between the car in the front and the car behind is too short, then regardless.
			{
				continue;
			}

			if (obs->l() > right_bound_l && obs->l() < left_bound_l &&                         // If the obstacle is located in the middle of the road
					fabs(obs->dl_dt()) < min_speed && obs->ds_dt() < car->ds_dt() / 2.0)           // Side speed is 0, vertical speed is too slow
			{
				p.s_ = obs->s() + obs->ds_dt() * obs_dis_s / (car->ds_dt() - obs->ds_dt());      // Virtual obstacle location
				const double obs_left_bound_l  = obs->l() + obs->width() / 2.0;                  // Left boundary of obstacle
				const double obs_right_bound_l = obs->l() - obs->width() / 2.0;                  // Right boundary of obstacle
				const double left_width        = left_bound_l - obs_left_bound_l;                // Width of left side
				const double right_width       = obs_right_bound_l - right_bound_l;              // Width of right side

				// If car can pass through left side
				if (left_width > car->width() + decision_config_->decision().safe_dis_l_ * 2.0)  // If the left width is enough
				{
					p.l_    = (left_bound_l + obs_left_bound_l) / 2.0;
					p.type_ = static_cast<int>(SLPointType::LEFT_PASS);
					sl_points_.emplace_back(p);
				}
				else                                                                             // If the left width is not enough
				{
					// If car can pass through right side
					if (right_width > car->width() + decision_config_->decision().safe_dis_l_ * 2.0)
					{
						p.l_    = (right_bound_l + obs_right_bound_l) / 2.0;
						p.type_ = static_cast<int>(SLPointType::RIGHT_PASS);
						sl_points_.emplace_back(p);
					}
					else
					{
						// Both sides cannot pass
						p.l_ = 0.0;
						p.s_ = obs->s() - decision_config_->decision().safe_dis_s_;
						p.type_ = static_cast<int>(SLPointType::STOP);
						sl_points_.emplace_back(p);
						RCLCPP_INFO(rclcpp::get_logger("decision_center"), "----------------- Stop obs, p: (s = %.2f, l = %.2f)", p.s_, p.l_);
						break;   // Obstacles too far away are not in need of consideration
					}
				}
			}
		}
		if (sl_points_.empty())
		{
			return ;
		}
		// Dealing the head and tail
		SLPoint p_start;                                      // Start point of the entire process
		p_start.s_ = sl_points_[0].s_ - least_length;
		p_start.l_ = 0.0;
		p_start.type_ = static_cast<int>(SLPointType::START);
		sl_points_.emplace(sl_points_.begin(), p_start);      // Insert from the head

		if (sl_points_.back().type_ != static_cast<int>(SLPointType::STOP))
		{
			SLPoint p_end;
			p_end.s_    = sl_points_.back().s_ + least_length;
			p_end.l_    = 0.0;
			p_end.type_ = static_cast<int>(SLPointType::STOP);
			sl_points_.emplace_back(p_end);
		}
		
	}
	void DecisionCenter::make_speed_decision(const std::shared_ptr<VehicleBase> &car, const std::vector<std::shared_ptr<VehicleBase>> &obses)
	{
		if (obses.empty())
		{
			return ;
		}

		st_points_.clear();
		const double ori_dis_time = static_cast<double>(decision_config_->local_speeds().speed_size_ - 50); // Time point starting to consider the obstacles, 50 frames
		const double ori_dis      = ori_dis_time * decision_config_->main_car().speed_ori_;                 // Distance starting to consider the obstacles, 50m
		const double real_brake_time = (ori_dis_time + static_cast<double>(decision_config_->local_speeds().speed_size_)) / 2.0;  // Real brake time, get the mean value of 10 and 100

		STPoint p;

		// Calculate speed change points in terms of each obstacle
		for (const auto & obs : obses)
		{
			const double obs_dis_s = obs->s_2path() + car->speed();
			const double follow_safe_dis = std::max(obs->ds_dt_2path() * 50.0, decision_config_->decision().safe_dis_s_);
			if (obs_dis_s > ori_dis ||                                  // The obstacle has not come into the consideration distance
					obs_dis_s < -decision_config_->decision().safe_dis_s_)  // Or the car is located in front of the car
			{
				continue;
			}

			double t_in;  // Get in time
			double t_out; // Get out time

			if (fabs(obs->l_2path()) < obs->width() / 2.0)   // If obstacles are occupying the path
			{
				if (fabs(obs->dl_dt_2path()) < min_speed)      // Whereas the flank speed is 0 (or very low)
				{
					if (obs->ds_dt_2path() > car->speed() + 0.5) // If the forwards speed of obstacle car is greater than main car
					{
						continue;  // Then ignorable
					}

					// Calculate the starting st, get-in time and get-out time
					obs->update_t0();  // Start timing
					p.t0_ = obs->t0();
					p.s0_ = obs_dis_s + obs->ds_dt_2path() * p.t0_ - ori_dis;

					t_in  = 0.0;                                           // Get-in from the beginning
					t_out = decision_config_->local_speeds().speed_size_;  // Get-out at the end of timing

					RCLCPP_INFO(rclcpp::get_logger("decision_center"), "--------------------- obs_dis_s = %.2f, p.t0 = %.2f, p.s0 = %.2f, t_in = %.2f, t_out = %.2f",
											obs_dis_s, p.t0_, p.s0_, t_in, t_out);

					// Calculate the st-points
					p.t_ = p.t0_ + real_brake_time;
					p.s_2path_ = obs_dis_s - follow_safe_dis + obs->ds_dt_2path() * p.t_;
					p.ds_dt_2path_ = obs->ds_dt_2path();
					p.type_ = static_cast<int>(STPointType::STOP);         // Following point is also a stop point

					st_points_.emplace_back(p);

					RCLCPP_INFO(rclcpp::get_logger("decision_center"), "--------------------- stop or follow obs, p: (s = %.2f, t = %.2f, ds_dt = %.2f)", 
											p.s_2path_, p.t_, p.ds_dt_2path_);

					obs->update_t_in_out(p.t_, t_in, t_out);
					break;      // More further obstacle is not in need of consideration
				}
			}
			else            // Obstacles are not occupying the path
			{
				if (fabs(obs->dl_dt_2path()) < min_speed)   // If obstacle has no transverse speed
				{
					continue;
				}

				if (decision_config_->main_car().speed_ori_ < min_speed)  // If the main car has a very very low speed
				{
					continue;
				}

				const double car_dis_time = obs_dis_s / decision_config_->main_car().speed_ori_;  // The duration that the main car reaches the position of obstacle
				const double obs_dis_time = (0.0 - obs->l_2path()) / obs->dl_dt_2path();          // Both l_2path() and dl_dt_2path() have plus/minus sign
				if (obs_dis_time < 0.0)                                                           // A minus sign means a diverging obstacle
				{
					continue;
				}

				// Settle the initial s and t
				obs->update_t0();    // Timing
				p.t0_ = obs->t0();
				p.s0_ = obs_dis_s - ori_dis;

				// Calculate get-in time and get-out time
				const double delta_t = decision_config_->decision().safe_dis_s_ / decision_config_->main_car().speed_ori_; // Safe time interval
				const double half_through_time = fabs(obs->length() / 2.0 / obs->dl_dt_2path());                         // Pass time of half length of the car
				t_in  = obs_dis_time - half_through_time;
				t_out = obs_dis_time + half_through_time;

				RCLCPP_INFO(rclcpp::get_logger("decision_center"), 
					"------------------ obs_dis_s = %.2f, p.to = %.2f, p.s0 = %.2f, car_dis_time = %.2f, obs_dis_time = %.2f, t_in = %.2f, t_out = %.2f, delta_t = %.2f",
					obs_dis_s, p.t0_, p.s0_, car_dis_time, obs_dis_time, t_in, t_out, delta_t);

				// Calculate the st points
				if (car_dis_time > obs_dis_time && car_dis_time < t_out + delta_t)     // Let go
				{
					p.t_           = t_out;
					p.s_2path_     = obs_dis_s - decision_config_->decision().safe_dis_s_;
					p.ds_dt_2path_ = decision_config_->main_car().speed_ori_;
					p.type_        = static_cast<int>(STPointType::GIVE_WAY);
					st_points_.emplace_back(p);
					RCLCPP_INFO(rclcpp::get_logger("decision_center"), "---------------- give way, p:(s = %.2f, t = %.2f, ds_dt = %.2f)", p.s_2path_, p.t_, p.ds_dt_2path_);
				}
				else if(car_dis_time < obs_dis_time && car_dis_time > t_in - delta_t)  // Rush out
				{
					p.t_           = t_in;
					p.s_2path_     = obs_dis_s + decision_config_->decision().safe_dis_s_;
					p.ds_dt_2path_ = decision_config_->main_car().speed_ori_;
					p.type_        = static_cast<int>(STPointType::RUSH_OUT);
					st_points_.emplace_back(p);
					RCLCPP_INFO(rclcpp::get_logger("decision_center"), "------------------ rush out, p: (s = %.2f, t = %.2f, ds_dt = %.2f)", p.s_2path_, p.t_, p.ds_dt_2path_);
				}

				obs->update_t_in_out(p.t_, t_in, t_out);
			}
		}
		if (st_points_.empty())
		{
			return ;
		}

		// Start point of the entire process
		STPoint p_start;
		p_start.t_           = st_points_[0].t0_;
		p_start.s_2path_     = st_points_[0].s0_;
		p_start.ds_dt_2path_ = decision_config_->main_car().speed_ori_;
		p_start.type_        = static_cast<int>(STPointType::START);
		st_points_.emplace(st_points_.begin(), p_start);                // Insert from the beginning

		// End point of the entire process
		STPoint p_end;
		p_end.t_           = decision_config_->local_speeds().speed_size_;
		p_end.s_2path_     = st_points_.back().s_2path_ + st_points_.back().ds_dt_2path_ * (p_end.t_ - st_points_.back().t_);
		p_end.ds_dt_2path_ = st_points_.back().ds_dt_2path_;
		p_end.type_        = static_cast<int>(STPointType::END);
		st_points_.emplace_back(p_end);                                 // Insert from the end

		RCLCPP_INFO(rclcpp::get_logger("decision_center"), 
			"---------------- p_start: (s = %.2f, t = %.2f, ds_dt = %.2f), p_end: (s = %.2f, t = %.2f, ds_dt = %.2f)",
			p_start.s_2path_, p_start.t_, p_start.ds_dt_2path_,
			p_end.s_2path_, p_end.t_, p_end.ds_dt_2path_
		);
	}
} // namespace Planning