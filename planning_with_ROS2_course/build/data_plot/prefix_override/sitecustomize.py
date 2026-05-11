import sys
if sys.prefix == '/usr':
    sys.real_prefix = sys.prefix
    sys.prefix = sys.exec_prefix = '/home/shengqing/Documents/CommonCodes/ros_code/planning_with_ROS2_course/install/data_plot'
