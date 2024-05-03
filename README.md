
# Nieomija simple simulation


## Clone repository
```bash
git clone --recursive https://github.com/Breakage20/Nieomija.git
git submodule update
```

## Build Docker image
```bash
  bash build_container.sh
```

### With Nvidia GPU
```bash
  bash GPU_create_container.sh
```

## Enter Container
This command could be added to terminator profile with absolute path to script 
  ```bash
  bash open_new.sh
```

## Usage
### Prepare simulation


``` bash
mkdir -p src/YDLidar-SDK/build
cd src/YDLidar-SDK/build
cmake ..
make
make install 

cd ~/magisterka/
colcon build
```



#### Run simulation

```
source install/setup.sh
ros2 launch tortoisebot_bringup simulation2.launch.py
```

Second terminal

```
./open_new
source install/setup.sh
ros2 launch tortoisebot_bringup autobringup.launch.py use_sim_time:=True
```




