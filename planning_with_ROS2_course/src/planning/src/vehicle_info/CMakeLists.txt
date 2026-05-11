cmake_minimum_required(VERSION 3.28)
project(vehicle_info)

# Set dependencies
set(DEPENDS
	"rclcpp"
	"geometry_msgs"
	"nav_msgs"
	"base_msgs"
	"tf2"
)

# Add dynamic libraries
add_library(vehicle_info SHARED
	${CMAKE_CURRENT_SOURCE_DIR}/main_car/main_car_info.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/obs_car/obs_car_info.cpp
)

set(target
	vehicle_info
)

# Add dependencies
ament_target_dependencies(${target}
	${DEPENDS}
)

target_link_libraries(${target}
	config_reader
	math_libs
)

# Install dynamic libraries, nodes and relevant catalog files
install(TARGETS
	${target}
	LIBRARY DESTINATION lib
)