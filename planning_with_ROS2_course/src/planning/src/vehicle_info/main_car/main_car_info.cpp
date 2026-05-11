#include "main_car_info.h"
namespace Planning
{
	MainCar::MainCar()
	{
		RCLCPP_INFO(rclcpp::get_logger("MainCar"), "MainCar initialized.");

		// Read configuration
		vehicle_config_ = std::make_unique<ConfigReader>();
		vehicle_config_->read_vehicles_config();
		// Update basic characteristics
		child_frame_ = vehicle_config_->main_car().frame_;
		length_      = vehicle_config_->main_car().length_;
		width_       = vehicle_config_->main_car().width_;
		theta_       = vehicle_config_->main_car().pose_theta_;
		speed_       = vehicle_config_->main_car().speed_ori_;
		id_          = 0;

		// Initialize location point
		tf2::Quaternion qtn;
		qtn.setRPY(0.0, 0.0, theta_);
		loc_point_.header.frame_id    = vehicle_config_->pnc_map().frame_;
		loc_point_.header.stamp       = rclcpp::Clock().now();
		loc_point_.pose.position.x    = vehicle_config_->main_car().pose_x_;
		loc_point_.pose.position.y    = vehicle_config_->main_car().pose_y_;
		loc_point_.pose.position.z    = 0.0;
		loc_point_.pose.orientation.x = qtn.getX();
		loc_point_.pose.orientation.y = qtn.getY();
		loc_point_.pose.orientation.z = qtn.getZ();
		loc_point_.pose.orientation.w = qtn.getW();
	}

	// Converting locating points to frenet
	void MainCar::vehicle_cartesian_to_frenet(const Referline &refer_line) // projected point parameter of locating points on the reference line
	{
		double rs, rx, ry, rtheta, rkappa, rdkappa;

		// Find the projection point of locating point on reference line
		Curve::find_projection_point(refer_line, loc_point_, rs, rx, ry, rtheta, rkappa, rdkappa);
		RCLCPP_INFO(rclcpp::get_logger("vehicle"), 
								"Main car projection_point: rs = %.2f, rx = %.2f, ry = %.2f, rtheta = %.2f, rkappa = %.2f, rdkappa = %.2f.", 
								rs, rx, ry, rtheta, rkappa, rdkappa);

		// Calculate the parameter of locating point under frenet coordinate system
		Curve::cartesian_to_frenet(	loc_point_.pose.position.x,
																loc_point_.pose.position.y,
																theta_, 
																speed_,
																acceleration_,
																kappa_,
																rs, rx, ry, rtheta, rkappa, rdkappa,
																s_, ds_dt_, dds_dt_, l_, dl_ds_, dl_dt_, ddl_ds_, ddl_dt_
														);
		RCLCPP_INFO(rclcpp::get_logger("vehicle"), 
								"Main car cartesian_to_frenet: s = %.2f, ds_dt = %.2f, dds_dt = %.2f, l = %.2f, dl_ds = %.2f, ddl_ds = %.2f, dl_dt = %.2f, ddl_dt = %.2f",
								s_, ds_dt_, dds_dt_, l_, dl_ds_, dl_dt_, ddl_ds_, ddl_dt_
							);
	}

	// Project to the path
	void MainCar::vehicle_cartesian_to_frenet_2path(
		const LocalPath &local_path, 
		const Referline &refer_line, 
		const std::shared_ptr<VehicleBase> &car)
	{
		// Main car needs no projection onto the path since the main car is just on the path
			// Under the hypothesis: The speed control module of main car is ideal, strictly runs along the planned path
			// which means the unideal case in the reality requires the projection other than the ideal case. 
		(void) local_path;
		(void) refer_line;
		(void) car;
	}
}