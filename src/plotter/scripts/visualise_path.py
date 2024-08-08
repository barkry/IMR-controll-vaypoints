#!/usr/bin/env python3

import matplotlib.pyplot as plt
import numpy as np

def read_path_from_file(file_path):
    path = []
    with open(file_path, 'r') as file:
        for line_number, line in enumerate(file, 1):
            parts = line.strip().split(',')
            if len(parts) != 7:
                print(f"Skipping malformed line {line_number}: {line.strip()}")
                continue
            try:
                x, y, z, ox, oy, oz, ow = map(float, parts)
                path.append((x, y, z, ox, oy, oz, ow))
            except ValueError as e:
                print(f"Error converting line {line_number} to floats: {line.strip()} - {e}")
    return path

def plot_path_with_orientation(path, interval=10):
    if not path:
        print("No path data to plot.")
        return
    
    print(f"Plotting {len(path)} points.")
    
    try:
        x_coords = [pose[0] for pose in path]
        y_coords = [pose[1] for pose in path]
    except IndexError as e:
        print(f"IndexError while extracting coordinates: {e}")
        for i, pose in enumerate(path):
            print(f"Pose {i}: {pose}")
        return

    plt.figure()
    plt.plot(x_coords, y_coords, marker='o', linestyle='-', color='b')
    
    # Add arrows for orientation at every interval point
    for i in range(0, len(path), interval):
        try:
            x, y, _, ox, oy, oz, ow = path[i]
            angle = 2 * np.arctan2(oz, ow)
            dx = np.cos(angle)
            dy = np.sin(angle)
            plt.arrow(x, y, dx * 0.1, dy * 0.1, head_width=0.05, head_length=0.1, fc='r', ec='r')
        except IndexError as e:
            print(f"IndexError while processing pose {i}: {e}")
            print(f"Pose {i}: {path[i]}")
    
    plt.title('Received Global Plan Path with Orientation')
    plt.xlabel('X position (meters)')
    plt.ylabel('Y position (meters)')
    plt.grid(True)
    plt.axis('equal')  # Equal scaling for both axes
    plt.show()

def main():
    path_file = 'recorded_global_plan.txt'  # Ensure this matches the file path from the recording script
    path = read_path_from_file(path_file)
    if path:
        print(f"Read {len(path)} points from file.")
    plot_path_with_orientation(path)

if __name__ == '__main__':
    main()
