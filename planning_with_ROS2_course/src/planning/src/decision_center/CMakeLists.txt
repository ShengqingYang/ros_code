cmake_minimum_required(VERSION 3.28)
project(decision_center)

# Set dependencies
set(DEPENDS
	"rclcpp"
)


# Set dynamic library dependencies
add_library(decision_center SHARED
	${CMAKE_CURRENT_SOURCE_DIR}/decision_center.cpp
)

set(target
	decision_center
)

# Add dependencies
ament_target_dependencies(${target} ${DEPENDS})

target_link_libraries(${target}
	config_reader
	vehicle_info
)

# Install dynamic libraries, nodes and relevant catalog files
install(TARGETS ${target}
	LIBRARY DESTINATION lib
)
