cmake_minimum_required(VERSION 3.28)
project(pnc_map_creator)

# Set dependencies
set(DEPENDS
	"rclcpp"
	"geometry_msgs"
	"visualization_msgs"
	"base_msgs"
)

# Add dynamic libraries
add_library(pnc_map_creator SHARED
	${CMAKE_CURRENT_SOURCE_DIR}/pnc_map_straight/pnc_map_creator_straight.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/pnc_map_sturn/pnc_map_creator_sturn.cpp
)

set(lib_targets 
	pnc_map_creator
)

# Add nodes
add_executable(pnc_map_server
	${CMAKE_CURRENT_SOURCE_DIR}/pnc_map_server.cpp
)

set(node_targets
	pnc_map_server
)

set(project_targets
	${lib_targets}
	${node_targets}
)

# Add dependencies
foreach(target ${project_targets})
	ament_target_dependencies(${target} 
		${DEPENDS}
	)
endforeach()

target_link_libraries(${lib_targets}
	config_reader
)

target_link_libraries(${node_targets}
	${lib_targets}
)


# Install dynamic libraries, nodes and relevant catalog files
install(TARGETS
	${lib_targets}
	LIBRARY DESTINATION lib
)

install(TARGETS
	${node_targets}
	DESTINATION lib/${PLANNING_PACKAGE_NAME}
)