#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from nav_msgs.msg import OccupancyGrid
from geometry_msgs.msg import TransformStamped
import numpy as np
import tf2_ros
from tf_transformations import quaternion_from_euler
import math

class MovingObstaclePublisher(Node):
    def __init__(self, radius=0.05, angular_velocity=0.1, footprint_radius=0.2):
        super().__init__('moving_obstacle_publisher')
        self.publisher_ = self.create_publisher(OccupancyGrid, 'obstacle_costmap', 10)
        self.timer = self.create_timer(0.1, self.publish_obstacle)  # Publish every 0.1 seconds for smoother movement
        self.tf_broadcaster = tf2_ros.TransformBroadcaster(self)
        
        self.center_x = 0  # Center x coordinate of the circular path (in meters)
        self.center_y = 0  # Center y coordinate of the circular path (in meters)
        self.radius = radius  # Radius of the circular path (in meters)
        self.angular_velocity = angular_velocity  # Angular velocity (radians per second)
        self.angle = 0.0  # Initial angle
        self.footprint_radius = footprint_radius  # Radius of the obstacle footprint (in meters)
        
        self.size_x = 100  # Size of the costmap in x direction (in cells)
        self.size_y = 100  # Size of the costmap in y direction (in cells)
        self.resolution = 0.05  # Resolution of the costmap (meters per cell)

    def publish_obstacle(self):
        grid = np.zeros((self.size_y, self.size_x), dtype=np.int8)
        
        # Calculate new position based on circular motion
        self.x = self.center_x + self.radius * math.cos(self.angle)
        self.y = self.center_y + self.radius * math.sin(self.angle)
        
        # Convert from world coordinates to grid coordinates
        grid_x = int(self.x / self.resolution)
        grid_y = int(self.y / self.resolution)
        
        # Calculate the footprint in grid cells
        footprint_radius_cells = int(self.footprint_radius / self.resolution)
        
        # Update the obstacle position in the grid with the footprint
        for dx in range(-footprint_radius_cells, footprint_radius_cells + 1):
            for dy in range(-footprint_radius_cells, footprint_radius_cells + 1):
                if 0 <= grid_x + dx < self.size_x and 0 <= grid_y + dy < self.size_y:
                    grid[grid_y + dy, grid_x + dx] = 100  # Set obstacle cost

        # Convert numpy grid to list
        grid_list = grid.flatten().tolist()

        # Create OccupancyGrid message
        obstacle_grid = OccupancyGrid()
        obstacle_grid.header.stamp = self.get_clock().now().to_msg()
        obstacle_grid.header.frame_id = 'map'
        obstacle_grid.info.resolution = self.resolution
        obstacle_grid.info.width = self.size_x
        obstacle_grid.info.height = self.size_y
        obstacle_grid.info.origin.position.x = 0.0
        obstacle_grid.info.origin.position.y = 0.0
        obstacle_grid.info.origin.position.z = 0.0
        obstacle_grid.data = grid_list

        # Publish the OccupancyGrid message
        self.publisher_.publish(obstacle_grid)
        self.get_logger().info(f'Published obstacle at ({self.x:.2f}, {self.y:.2f})')

        # Broadcast the transform for the obstacle
        self.broadcast_tf(self.x, self.y)

        # Move the obstacle
        self.update_position()

    def broadcast_tf(self, x, y):
        t = TransformStamped()

        # Set the transform header
        t.header.stamp = self.get_clock().now().to_msg()
        t.header.frame_id = 'map'
        t.child_frame_id = 'moving_obstacle'

        # Set the transform translation
        t.transform.translation.x = x
        t.transform.translation.y = y
        t.transform.translation.z = 0.0

        # Set the transform rotation (quaternion)
        q = quaternion_from_euler(0, 0, 0)
        t.transform.rotation.x = q[0]
        t.transform.rotation.y = q[1]
        t.transform.rotation.z = q[2]
        t.transform.rotation.w = q[3]

        # Send the transform
        self.tf_broadcaster.sendTransform(t)

    def update_position(self):
        # Update the angle based on angular velocity
        delta_t = 0.1  # Time step in seconds
        self.angle += self.angular_velocity * delta_t
        
        # Keep the angle within the range [0, 2*pi]
        if self.angle >= 2 * math.pi:
            self.angle -= 2 * math.pi

def main(args=None):
    rclpy.init(args=args)
    # Initialize node with specific radius and angular velocity
    node = MovingObstaclePublisher(radius=1.0, angular_velocity=0.1, footprint_radius=0.2)
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()
