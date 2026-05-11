from launch import LaunchDescription
from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue
from launch.substitutions import Command
from launch.actions import GroupAction
from launch_ros.actions import PushRosNamespace
from ament_index_python.packages import get_package_share_directory
import os

def generate_launch_description():
		# Get the path to planning
		planning_dir = get_package_share_directory('planning')
		# Get the path to the main car
		car_path = os.path.join(planning_dir, 'urdf/main_car', 'car.xacro')
		obs_car_path = os.path.join(planning_dir, "urdf/obs_car", "obs_car.xacro")
		# Location of rviz files
		rviz_conf_path = os.path.join(planning_dir, 'rviz', 'planning.rviz')

		# xacro command to process the urdf file
		car_para = ParameterValue(Command(['xacro ', car_path]), value_type=str)
		obs_car_para = ParameterValue(Command(['xacro ', obs_car_path]), value_type=str)
		
		# Start the publisher node to load the file content of urdf files.
		car_state_pub = Node(
			package="robot_state_publisher",
			executable="robot_state_publisher",
			name="car_state_pub",
			output="screen",
			parameters=[{"robot_description": car_para}],
		)

		obs_car_state_pub = Node(
			package="robot_state_publisher",
			executable="robot_state_publisher",
			name="obs_car_state_pub",
			output="screen",
			parameters=[{"robot_description": obs_car_para}],
		)

		# Start the tools: joint_state_publisher and rviz2
		# car_joint_state_pub_gui = Node(
		# 	package="joint_state_publisher_gui",
		# 	executable="joint_state_publisher_gui",
		# 	name="car_joint_state_pub",
		# )

		car_joint_state_pub = Node(
			package="joint_state_publisher",
			executable="joint_state_publisher",
			name="car_joint_state_pub",
		)

		obs_car_joint_state_pub = Node(
			package="joint_state_publisher",
			executable="joint_state_publisher",
			name="obs_car_joint_state_pub",
		)

		rviz2 = Node(
			package="rviz2",
			executable="rviz2",
			arguments=["-d", rviz_conf_path],
		)

		# Start painter node to visualize the path
		data_plot = Node(
			package="data_plot",
			executable="data_plot",
			name="data_plot",
		)
		
		# Start map server node
		pnc_map_server = Node(
			package="planning",
			executable="pnc_map_server",
			name="pnc_map_server",
		)

		# start global path node
		global_path_server = Node(
			package="planning",
			executable="global_path_server",
			name="global_path_server",
		)

		# Start planning node
		planning_process = Node(
			package="planning",
			executable="planning_process",
			name="planning_process",
		)
		
		# Group the nodes under the same namespace
		car_main = GroupAction(
			actions=[
				PushRosNamespace("car"),
				car_state_pub,
				car_joint_state_pub,
			]
		)
	
		obs_car = GroupAction(
			actions=[
				PushRosNamespace("obs_car"),
				obs_car_state_pub,
				obs_car_joint_state_pub,
			]
		)

		planning = GroupAction(
			actions=[
				PushRosNamespace("planning"),
				planning_process,
				pnc_map_server,
				global_path_server
			]
		)

		return LaunchDescription([
			car_main,
			obs_car,
			rviz2,
			data_plot,
			planning,
		])