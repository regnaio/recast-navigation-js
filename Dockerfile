# https://github.com/isaac-mason/recast-navigation-js/blob/main/DEVELOPMENT.md
# This project uses node 22.
# This project uses pnpm 10.
# This project uses Python 3
# This project uses Emsdk v4.0.10.

FROM ubuntu:22.04

RUN apt-get update -y && apt-get upgrade -y
RUN apt-get install -y cmake curl git xz-utils

# https://www.digitalocean.com/community/tutorials/how-to-install-node-js-on-ubuntu-22-04
RUN curl -sL https://deb.nodesource.com/setup_22.x -o nodesource_setup.sh
RUN bash nodesource_setup.sh
RUN apt-get install -y nodejs

# https://github.com/npm/cli/issues/9151
RUN npm i --location=global npm@~11.10.0
RUN npm i --location=global npm@latest
RUN npm i --location=global pnpm

# Update version based on ./DEVELOPMENT.md or ./ci/install-emsdk.sh
ARG EMSDK_VERSION=4.0.10

RUN git clone https://github.com/emscripten-core/emsdk.git
RUN cd emsdk && ./emsdk install ${EMSDK_VERSION}
RUN cd emsdk && ./emsdk activate ${EMSDK_VERSION}
RUN cd emsdk && chmod +x ./emsdk_env.sh
RUN cd emsdk && ./emsdk_env.sh

# https://github.com/emscripten-core/emsdk/blob/main/docker/Dockerfile#L65
ENV EMSDK=/emsdk \
  PATH="/emsdk:/emsdk/upstream/emscripten:/emsdk/node/22.16.0_64bit/bin:${PATH}"

WORKDIR /src
