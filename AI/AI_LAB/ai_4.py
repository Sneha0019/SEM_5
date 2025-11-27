import numpy as np
import heapq
import random
import matplotlib.pyplot as plt

def heuristic(a, b):
    return abs(a[0] - b[0]) + abs(a[1] - b[1])

def a_star(maze, start, goal):
    size = len(maze)
    neighbors = [(0, 1), (1, 0), (0, -1), (-1, 0)]

    open_list = []
    heapq.heappush(open_list, (0, start))
    came_from = {}
    g_score = {start: 0}
    f_score = {start: heuristic(start, goal)}

    while open_list:
        current_f, current = heapq.heappop(open_list)

        if current == goal:
            path = []
            while current in came_from:
                path.append(current)
                current = came_from[current]
            path.reverse()
            return path

        for dx, dy in neighbors:
            neighbor = (current[0] + dx, current[1] + dy)
            if 0 <= neighbor[0] < size and 0 <= neighbor[1] < size and maze[neighbor] == 0:
                tentative_g_score = g_score[current] + 1

                if neighbor not in g_score or tentative_g_score < g_score[neighbor]:
                    came_from[neighbor] = current
                    g_score[neighbor] = tentative_g_score
                    f_score[neighbor] = tentative_g_score + heuristic(neighbor, goal)
                    heapq.heappush(open_list, (f_score[neighbor], neighbor))

    return None

def show_maze(maze, path=None):
    plt.figure(figsize=(10, 10))
    plt.imshow(maze, cmap='binary')
    plt.xticks([])
    plt.yticks([])

    if path:
        x_coords = [x for x, y in path]
        y_coords = [y for x, y in path]
        plt.plot(y_coords, x_coords, color='red', linewidth=2)

    plt.title("Maze with A* Path")
    plt.show()

def initialize_grid(size):
    grid = np.ones((size, size), dtype=int)
    return grid

def generate_maze(grid, x, y, size):
    directions = [(0, 2), (0, -2), (2, 0), (-2, 0)]
    random.shuffle(directions)

    for dx, dy in directions:
        nx, ny = x + dx, y + dy

        if 0 <= nx < size and 0 <= ny < size and grid[nx, ny] == 1:
            grid[x + dx // 2, y + dy // 2] = 0
            grid[nx, ny] = 0
            generate_maze(grid, nx, ny, size)

def create_maze(size):
    grid = initialize_grid(size)
    grid[1, 1] = 0
    generate_maze(grid, 1, 1, size)
    grid[0, 1] = 0
    grid[size - 1, size - 1] = 0
    return grid

def solve_maze(maze):
    start = (0, 1)
    goal = (len(maze) - 1, len(maze) - 1)
    path = a_star(maze, start, goal)
    if path:
        show_maze(maze, path)
    else:
        print("No path found")

size = 30
maze = create_maze(size)
solve_maze(maze)