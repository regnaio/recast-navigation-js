```shell
# https://www.digitalocean.com/community/tutorials/how-to-install-node-js-on-ubuntu-22-04
curl -sL https://deb.nodesource.com/setup_22.x -o nodesource_setup.sh
sudo bash nodesource_setup.sh
sudo apt install nodejs

npm i -g yarn

sudo apt install cmake -y

git clone https://github.com/isaac-mason/recast-navigation-js.git
cd ./recast-navigation-js/
./ci/build-packages.sh


```
