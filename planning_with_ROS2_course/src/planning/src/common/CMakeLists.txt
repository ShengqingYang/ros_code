cmake_minimum_required(VERSION 3.28)
project(common)

# Set dependencies
set(CONFIG_DEPENDS
	"rclcpp"
	"yaml-cpp"
	"ament_index_cpp"
)

set(MATH_DEPENDS
	"rclcpp"
	"base_msgs"
	"geometry_msgs"
	"nav_msgs"
)

# Set dynamic library dependencies
add_library(config_reader SHARED
	${CMAKE_CURRENT_SOURCE_DIR}/config_reader/config_reader.cpp
)

add_library(math_libs SHARED
	${CMAKE_CURRENT_SOURCE_DIR}/math/curve.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/math/polynomial_curve.cpp
)

set(config_target
	config_reader
)

set(math_target
	math_libs
)

# Add dependencies
ament_target_dependencies(${config_target} ${CONFIG_DEPENDS})
ament_target_dependencies(${math_target} ${MATH_DEPENDS})

target_link_libraries(${config_target}
	yaml-cpp
)

target_link_libraries(${math_target}
	Eigen3::Eigen
)

# Install dynamic libraries, nodes and relevant catalog files
install(TARGETS ${config_target} ${math_target}
	LIBRARY DESTINATION lib
)