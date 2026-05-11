cmake_minimum_required(VERSION 3.28)
project(base_msgs)

if(EXISTS "/usr/bin/python3")
	set(Python3_EXECUTABLE "/usr/bin/python3" CACHE FILEPATH "Python interpreter for ROS build tooling" FORCE)
endif()

# Set the standard to C++ and C
if (NOT CMAKE_C_STANDARD)
	set(CMAKE_C_STANDARD 99)
endif()
if (NOT CMAKE_CXX_STANDARD)
	set(CMAKE_CXX_STANDARD 17)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU" OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

if (POLICY CMP0148)
	cmake_policy(SET CMP0148 OLD)
endif()

if (NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE Release)
endif()
# Optimizing the publishing information
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O2 -DNDEBUG")

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rosidl_default_generators REQUIRED)
find_package(visualization_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
# uncomment the following section in order to fill in
# further dependencies manually.
# find_package(<dependency> REQUIRED)

# Add dependencies
rosidl_generate_interfaces(${PROJECT_NAME}
	"srv/GlobalPathService.srv"
	"srv/PNCMapService.srv"
	"msg/PNCMap.msg"
	"msg/ReferlinePoint.msg"
	"msg/Referline.msg"
	"msg/LocalPathPoint.msg"
	"msg/LocalPath.msg"
	"msg/LocalSpeedsPoint.msg"
	"msg/LocalSpeeds.msg"
	"msg/LocalTrajectoryPoint.msg"
	"msg/LocalTrajectory.msg"
	"msg/ObsInfo.msg"
	"msg/PlotInfo.msg"

	DEPENDENCIES 
	std_msgs 
	geometry_msgs 
	nav_msgs 
	visualization_msgs
)


if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
