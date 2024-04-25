 FROM osrf/ros:humble-desktop

LABEL org.opencontainers.image.authors="blazej135g@gmail.com"
# Update
RUN apt-get update -y
RUN apt-get upgrade -y 
RUN apt-get autoremove -y
# Install dependencies
RUN apt install -y \
    libasio-dev git python3-pip \
    ros-humble-gazebo-* \
    ros-humble-cartographer \
    ros-humble-cartographer-ros \
    ros-humble-navigation2 \
    ros-humble-nav2-bringup \
    ros-humble-joint-state-publisher \
    ros-humble-slam-toolbox \
    nano 
# Create workspace
# Create workspace
RUN mkdir -p /root/magisterka/src
WORKDIR /root/magisterka
RUN echo "source /opt/ros/humble/setup.sh" >> ~/.bashrc
