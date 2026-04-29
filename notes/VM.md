[GitHub Workflow `release.yml`](https://github.com/isaac-mason/recast-navigation-js/blob/main/.github/workflows/release.yml)
- Ubuntu
- Node 22.x

---

```shell
git clone https://github.com/regnaio/recast-navigation-js.git
git checkout regnaio/idl

# https://www.digitalocean.com/community/tutorials/how-to-install-node-js-on-ubuntu-22-04
curl -sL https://deb.nodesource.com/setup_22.x -o nodesource_setup.sh
sudo bash nodesource_setup.sh
sudo apt install nodejs

npm i -g yarn

sudo apt install cmake -y

git clone https://github.com/isaac-mason/recast-navigation-js.git
cd ./recast-navigation-js/

# from GitHub Workflow `release.yml`
./ci/build-packages.sh

./ci/build-wasm.sh

./ci/build-wasm-debug.sh

# `./packages/recast-navigation-wasm/CMakeLists.txt`
# Build for browser or Node by toggling `ENVIRONMENT='web'|'node'`

```
