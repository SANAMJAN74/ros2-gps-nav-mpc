# ROS2 Mobile Robot with GPS-Aided Navigation & MPC Control

A ROS2-based autonomous mobile robot that uses GPS/GNSS-aided navigation and Model Predictive Control (MPC) for trajectory tracking, running in Gazebo simulation.

## Overview

This project demonstrates:
- **C++ ROS2 nodes** with proper lifecycle management
- **MPC-based trajectory tracking** controller
- **GPS/GNSS sensor fusion** with Extended Kalman Filter
- **Path planning** (A*/RRT* global + DWA local)
- **Gazebo simulation** with realistic sensor models

## Architecture

```
┌─────────────────────────────────────────────────┐
│                   Nav2 Stack                     │
│  ┌──────────┐  ┌───────────┐  ┌──────────────┐ │
│  │  Global   │  │   Local   │  │   Costmap    │ │
│  │  Planner  │→ │  Planner  │→ │   Manager    │ │
│  │ (A*/RRT*) │  │  (DWA)    │  │              │ │
│  └──────────┘  └─────┬─────┘  └──────────────┘ │
└───────────────────────┼─────────────────────────┘
                        ↓
              ┌─────────────────┐
              │  MPC Controller │  ← Trajectory tracking
              │   (C++ node)    │
              └────────┬────────┘
                       ↓
              ┌─────────────────┐
              │  Robot (Gazebo) │
              │  IMU + GPS +    │
              │  LiDAR sensors  │
              └────────┬────────┘
                       ↓
              ┌─────────────────┐
              │ EKF Localization│  ← GNSS + IMU fusion
              │   (C++ node)    │
              └─────────────────┘
```

## Packages

| Package | Description | Owner |
|---|---|---|
| `robot_description` | URDF model, meshes, launch files | Navigation team |
| `gnss_localization` | EKF-based localization fusing IMU + GNSS | Navigation team |
| `mpc_controller` | Model Predictive Controller for trajectory tracking | Control team |
| `nav_planners` | Global and local path planners (Nav2 plugins) | Both |
| `simulation` | Gazebo worlds, sensor plugins, launch files | Navigation team |

## Requirements

- Ubuntu 22.04
- ROS2 Humble
- Gazebo Fortress
- C++17, CMake 3.22+
- Eigen3 (for MPC math)
- Python 3.10+ (for scripts and testing)

### Mac Users (Docker)

```bash
# Pull ROS2 Humble + Gazebo Docker image
docker pull osrf/ros:humble-desktop

# Run with GUI support
docker run -it --rm \
  -e DISPLAY=host.docker.internal:0 \
  -v $(pwd):/ros2_ws/src/ros2-gps-nav-mpc \
  osrf/ros:humble-desktop bash
```

## Build

```bash
# Source ROS2
source /opt/ros/humble/setup.bash

# Build
cd ~/ros2_ws
colcon build --packages-select robot_description gnss_localization mpc_controller nav_planners simulation

# Source workspace
source install/setup.bash
```

## Run

```bash
# Launch simulation with full navigation stack
ros2 launch simulation full_navigation.launch.py

# Launch just the robot in Gazebo
ros2 launch simulation gazebo.launch.py

# Launch MPC controller standalone (for testing)
ros2 launch mpc_controller mpc_controller.launch.py
```

## Project Status

See the [GitHub Issues](../../issues) and [Project Board](../../projects) for current progress.

## Contributors

- **Maryam** — Control algorithms, MPC, local planning
- **[Husband's name]** — Navigation, localization, infrastructure

## License

MIT
