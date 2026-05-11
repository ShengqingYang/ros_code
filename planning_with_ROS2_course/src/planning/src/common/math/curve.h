#ifndef __CURVE_H__
#define __CURVE_H__

#include "rclcpp/rclcpp.hpp"
#include "base_msgs/msg/referline.hpp"
#include "base_msgs/msg/local_path.hpp"
#include "nav_msgs/msg/path.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"
#include <cmath>
#include <Eigen/Dense>

namespace Planning
{
	using base_msgs::msg::LocalPath;
	using base_msgs::msg::Referline;
	using geometry_msgs::msg::PoseStamped;
	using nav_msgs::msg::Path;             // For global path

	constexpr double delta_s_min  = 1.0;
	constexpr double kMathEpsilon = 1.0e-6;

	class Curve
	{
	public:
		Curve() = default;

		// Angle constraining func
		static double NormalizeAngle(const double & angle); // Constrain the angle within [-pi, pi)

		// Cartesian coordinate system to frenet coordinate system
		static void cartesian_to_frenet(// Input 1: target point under cartesian coordinate system:
																		const double & x,       // x
																		const double & y,       // y
																		const double & theta,   // theta
																		const double & speed,   // speed
																		const double & a,       // acceleration
																		const double & kappa,   // curvature
																		// Input 2: Projection point of target point under cartesian coordinate system: 
																		const double & rs,      // rs
																		const double & rx,      // rx
																		const double & ry,      // ry
																		const double & rtheta,  // rtheta
																		const double & rkappa,  // rkappa
																		const double & rdkappa, // rdkappa
																		// Output: Parameter of target point under Frenet coordinate system
																		double & s,             // s
																		double & ds_dt,         // ds/dt
																		double & dds_dt,        // dds/dt
																		double & l,             // l
																		double & dl_ds,         // dl_ds
																		double & dl_dt,         // dl/dt
																		double & ddl_ds,        // ddl/ds
																		double & ddl_dt         // ddl/dt
																	);

		// Frenet coordinate system to cartesian coordinate system
		static void frenet_to_cartesian(// Input 1: Parameter of target point under Frenet coordinate system
																		const double & s,        // s
																		const double & ds_dt,    // ds/dt
																		const double & dds_dt,   // dds/dt
																		const double & l,        // l
																		const double & dl_ds,    // dl_ds
																		const double & ddl_ds,   // ddl/ds
																		// Input 2: target point under cartesian coordinate system:
																		const double & rs,            // rs
																		const double & rx,            // rx
																		const double & ry,            // ry
																		const double & rtheta,        // rtheta
																		const double & rkappa,        // rkappa
																		const double & rdkappa,        // rdkappa
																		// Output: Projection point of target point under cartesian coordinate system: 
																		double & x,       // x
																		double & y,       // y
																		double & theta,   // theta
																		double & speed,   // speed
																		double & a,       // acceleration
																		double & kappa    // curvature
																	);

		// Find match point index
		static int find_match_point(const Path & path, const int & last_match_point_index, const PoseStamped & target_point); // Using he last frame
		static int find_match_point(const Referline & referline, const PoseStamped & target_point);                           // Find match point along the reference line
		static int find_match_point(const LocalPath & localpath, const PoseStamped & target_point);                           // Find match point along the reference line
		static int find_match_point(const Referline & path, const double &rs);                                                // Find match index based on rs

		// Find projection points
		static void find_projection_point(// Input
																			const Referline &referline, 
																			const PoseStamped &target_point,
																			// Output: target point under cartesian coordinate system:
																			double &rs,
																			double &rx, 
																			double &ry, 
																			double &rtheta, 
																			double &rkappa,
																			double &rdkappa
																		);

		// Find projection points
		static void find_projection_point(// Input
																			const LocalPath &path, 
																			const PoseStamped &target_point,
																			// Output: target point under cartesian coordinate system:
																			double &rs,
																			double &rx, 
																			double &ry, 
																			double &rtheta, 
																			double &rkappa,
																			double &rdkappa
																		);

		// Calculate projection point parameters
		static void cal_projection_param(Referline & refer_line); // Reference line
		static void cal_projection_param(LocalPath & local_path); // Reference line
	};

}

#endif // __curve_h__