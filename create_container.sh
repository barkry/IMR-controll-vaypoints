xhost +local:root

docker stop magisterka || true && docker rm magisterka || true

docker run -it \
    --env="DISPLAY=$DISPLAY" \
    --env="QT_X11_NO_MITSHM=1" \
    --volume="/tmp/.X11-unix:/tmp/.X11-unix:rw" \
    --volume "$PWD:/root/magisterka" \
    --privileged \
    --network=host \
    --name="magisterka" \
    humble:magisterka \
    /bin/bash
