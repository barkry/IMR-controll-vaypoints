#!/usr/bin/env python3

import matplotlib.pyplot as plt

def read_path_from_file(file_path):
    path = []
    with open(file_path, 'r') as file:
        for line in file:
            x, y, _, _, _, _, _ = map(float, line.strip().split(','))
            path.append((x, y))
    return path

def plot_path(path):
    if not path:
        print("No path data to plot.")
        return
    
    x_coords, y_coords = zip(*path)
    
    plt.figure()
    plt.plot(x_coords, y_coords, marker='o', linestyle='-', color='b')
    plt.title('Robot Path')
    plt.xlabel('X position (meters)')
    plt.ylabel('Y position (meters)')
    plt.grid(True)
    plt.axis('equal')  # Equal scaling for both axes
    plt.show()

def main():
    path_file = 'recorded_path.txt'  # Ensure this matches the file path from the recording script
    path = read_path_from_file(path_file)
    plot_path(path)

if __name__ == '__main__':
    main()
