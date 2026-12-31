#!/bin/sh

# sh build.sh [release|debug]

if [ -z $1 ] 
then
	BUILD_TYPE=release
else
	BUILD_TYPE=$1
	shift
fi

# create directories
mkdir -p ./build
mkdir -p dist

# clone recast navigation library
# [ ! -d "recastnavigation" ] && git clone https://github.com/isaac-mason/recastnavigation.git
[ ! -d "recastnavigation" ] && git clone https://github.com/recastnavigation/recastnavigation.git
# (cd recastnavigation && git checkout '599fd0f023181c0a484df2a18cf1d75a3553852e')
# `RecastDemo/` stays at the old commit, since the newest one renamed files this build needs, like `ChunkyTriMesh.h`
(cd recastnavigation && git checkout 'b4acaf060c35b1358733a6476f511097c87743f8' && git checkout '599fd0f023181c0a484df2a18cf1d75a3553852e' -- RecastDemo)

# emscripten builds
emcmake cmake -B build -DCMAKE_BUILD_TYPE=$BUILD_TYPE
cmake --build build

# generate typescript definitions
pnpm exec webidl-dts-gen -e -d -i recast-navigation.idl -o ./dist/recast-navigation.d.ts -n Recast

# copy files to dist
cp ./build/recast-navigation.* ./dist/
