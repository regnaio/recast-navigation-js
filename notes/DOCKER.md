```shell
clear && docker build --platform linux/amd64 -f Dockerfile -t recast-dev .

clear && docker run -it --rm --platform linux/amd64 --name recast-dev-container --entrypoint /bin/bash -v ${PWD}:/src recast-dev

./ci/build-packages.sh

./ci/build-wasm.sh

./ci/build-wasm-debug.sh

# `./packages/recast-navigation-wasm/CMakeLists.txt`
# Build for browser or Node by toggling `ENVIRONMENT='web'|'node'`

```
