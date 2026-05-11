cmake_minimum_required(VERSION 3.28)
project(planning_process)

# Set dependencies
set(DEPENDS
	"rclcpp"
	"nav_msgs"
	"base_msgs"
	"tf2"
	"tf2_ros"
)

# Set nodes
add_executable(planning_process
	${CMAKE_CURRENT_SOURCE_DIR}/planning_process_main.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/planning_process.cpp
)
set(target
	planning_process
)

# Add dependencies
ament_target_dependencies(${target}
	${DEPENDS}
)

target_link_libraries(${target}
	config_reader
	decision_center
	vehicle_info
	reference_line
	local_planner
)

# Install dynamic libraries, nodes and relevant catalog files
install(TARGETS
	${target}
	DESTINATION lib/${PLANNING_PACKAGE_NAME}
)