```shell
# Unsure if `--platform` needs to be specified for Docker

# Works for MacBook Pro
clear && docker build --platform linux/amd64 -f Dockerfile -t recast-dev .
clear && docker run -it --rm --platform linux/amd64 --name recast-dev-container --entrypoint /bin/bash -v ${PWD}:/src recast-dev

# Works for Mac Studio
clear && docker build --platform linux/arm64 -f Dockerfile -t recast-dev .
clear && docker run -it --rm --platform linux/arm64 --name recast-dev-container --entrypoint /bin/bash -v ${PWD}:/src recast-dev

# WARNING: Remove stale ./emsdk/ after updating version!
rm -rf ./emsdk/

rm -rf ./node_modules/

./ci/build-packages.sh # not needed, since we only care about WASM

./ci/build-wasm.sh # only one needed

./ci/build-wasm-debug.sh # generally don't use, noticeably slows down navmesh generation

# `./packages/recast-navigation-wasm/CMakeLists.txt`
# Build for browser or Node by toggling `-s ENVIRONMENT='web'|'node'`

# Outputs built to ./packages/recast-navigation-wasm/dist/

# `./packages/recast-navigation-wasm/dist/recast-navigation.d.ts`
# Delete first line: `export default Recast;`

```
