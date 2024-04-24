docker run -it \
    --privileged\
    --network=host \
    --name="magisterka" \
    --volume "$PWD/src:/root/magisterka/src" \
    humble:magisterka \
    /bin/bash
