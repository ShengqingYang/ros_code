cmake_minimum_required(VERSION 3.28)
project(reference_line)

# Set dependencies
set(DEPENDS
	"rclcpp"
	"geometry_msgs"
	"nav_msgs"
	"base_msgs"
)

# Add dynamic libraries
add_library(reference_line SHARED
	${CMAKE_CURRENT_SOURCE_DIR}/reference_line_creator.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/reference_line_smoother.cpp
)

set(target
	reference_line
)

# Add dependencies

ament_target_dependencies(${target}
	${DEPENDS}
)

target_link_libraries(${target}
	config_reader
	math_libs
	Eigen3::Eigen
	OsqpEigen::OsqpEigen
)

# Install dynamic libraries, nodes and relevant catalog files

install(TARGETS
	${target}
	LIBRARY DESTINATION lib
)
