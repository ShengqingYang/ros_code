cmake_minimum_required(VERSION 3.28)
project(local_planner)

# Set dependencies
set(DEPENDS
	"rclcpp"
	"geometry_msgs"
	"nav_msgs"
	"base_msgs"
	"tf2"
)

# Set dynamic library dependencies

add_library(local_planner SHARED
	${CMAKE_CURRENT_SOURCE_DIR}/local_path/local_path_planner.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/local_path/local_path_smoother.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/local_speeds/local_speeds_planner.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/local_speeds/local_speeds_smoother.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/local_trajectory_combiner.cpp
)

set(target
	local_planner
)

# Add dependencies to the target
ament_target_dependencies(${target} ${DEPENDS})

target_link_libraries(${target}
	config_reader
	math_libs
	vehicle_info
	decision_center
)

# Install dynamic libraries, nodes and relevant catalog files
install(TARGETS
	${target}
	LIBRARY DESTINATION lib
)