cmake_minimum_required(VERSION 3.28)
project(global_planner)

# Set dependencies
set(DEPENDS
	"rclcpp"
	"geometry_msgs"
	"nav_msgs"
	"visualization_msgs"
	"base_msgs"
)

# Add dynamic library dependencies

add_library(global_planner SHARED
	${CMAKE_CURRENT_SOURCE_DIR}/global_planner_normal/global_planner_normal.cpp
)

# Add nodes
add_executable(global_path_server
	${CMAKE_CURRENT_SOURCE_DIR}/global_path_server.cpp
)

set(project_targets
	global_planner
	global_path_server
)

# Add dependencies

foreach(target ${project_targets})
	ament_target_dependencies(${target} ${DEPENDS})
endforeach()

target_link_libraries(global_planner
	config_reader
)

target_link_libraries(global_path_server
	global_planner
)

# Install dynamic libraries, nodes and relevant catalog files
install(TARGETS
	global_planner
	LIBRARY DESTINATION lib
)

install(TARGETS
	global_path_server
	DESTINATION lib/${PLANNING_PACKAGE_NAME}
)