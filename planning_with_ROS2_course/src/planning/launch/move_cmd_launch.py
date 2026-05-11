from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
		# Start move command node of main car
		car_move_cmd = Node(
			package="planning",
			executable="car_move_cmd",
			name="car_move_cmd",
		)
		# Start move command node of obs cars
		obs_move_cmd = Node(
			package="planning",
			executable="obs_move_cmd",
			name="obs_move_cmd",
		)
	
		return LaunchDescription([car_move_cmd, obs_move_cmd])