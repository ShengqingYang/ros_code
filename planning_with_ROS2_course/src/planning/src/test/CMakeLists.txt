cmake_minimum_required(VERSION 3.28)
project(test)

# Set dependencies
set(DEPENDS
	"rclcpp"
)

# Add node
add_executable(osqp_test
	${CMAKE_CURRENT_SOURCE_DIR}/osqp_test/osqp_test.cpp
)

# Add dependencies
ament_target_dependencies(osqp_test
	${DEPENDS}
)

target_link_libraries(osqp_test
	Eigen3::Eigen
	OsqpEigen::OsqpEigen
)

# Install dynamic libraries
install(TARGETS
	osqp_test
	DESTINATION lib/${PLANNING_PACKAGE_NAME}
)