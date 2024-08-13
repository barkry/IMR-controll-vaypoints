#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from geometry_msgs.msg import PoseStamped
from geometry_msgs.msg import PoseArray
from nav_msgs.msg import Path
import tf_transformations

class TebPublisher(Node):
    def __init__(self):
        super().__init__('teb_publisher')

        # Create publishers for start, goal, and via positions
        self.start_pub = self.create_publisher(PoseStamped, '/initialpose', 10)
        self.goal_pub = self.create_publisher(PoseStamped, '/goal_pose', 10)
        self.via_pub = self.create_publisher(Path, '/via_points', 10)

        # Create subscriber for the computed path
        self.path_sub = self.create_subscription(Path, '/plan', self.path_callback, 10)

        # Define start, via, and goal points
        self.via_poses = [
            self.create_pose(-1.5, -0.4, 0.0),  # Via point 1

        ]
        self.goal_pose = self.create_pose(-2.5, -1.2, 0.0)  # x, y, theta

        # Set a timer to publish start, via, and goal points in a loop
        self.timer = self.create_timer(1.0, self.publish_start_via_goal)  # Publish every 1 second

    def create_pose(self, x, y, theta):
        pose = PoseStamped()
        pose.header.frame_id = 'map'
        pose.pose.position.x = x
        pose.pose.position.y = y
        
        # Convert theta (yaw) to quaternion
        quaternion = tf_transformations.quaternion_from_euler(0, 0, theta)
        pose.pose.orientation.x = quaternion[0]
        pose.pose.orientation.y = quaternion[1]
        pose.pose.orientation.z = quaternion[2]
        pose.pose.orientation.w = quaternion[3]

        return pose

    def publish_start_via_goal(self):
        # Publish start pose (you can modify this to publish an actual start pose)
        start_pose = self.create_pose(0.0, 0.0, 0.0)  # Define start pose here
        self.start_pub.publish(start_pose)
        self.get_logger().info("Published start position.")

        # Publish via points as a Path
        path = Path()
        path.header.frame_id = 'map'
        path.header.stamp = self.get_clock().now().to_msg()
        path.poses = self.via_poses
        self.via_pub.publish(path)
        self.get_logger().info("Published via points.")

        # Publish goal pose
        self.goal_pub.publish(self.goal_pose)
        self.get_logger().info("Published goal position.")

    def path_callback(self, msg):
        self.get_logger().info("Received planned path.")
        # Handle the received path (e.g., send it to the robot controller)

def main(args=None):
    rclpy.init(args=args)
    teb_trajectory_planner = TebPublisher()
    rclpy.spin(teb_trajectory_planner)
    teb_trajectory_planner.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()
