sous linux
installer les lib suivante:
sudo apt install -y libasio-dev
sudo apt install -y cmake
sudo apt install libcurl4-openssl-dev

pour initialiser le projet faut faire ca pour que tous soit bien installe
    git clone https://github.com/CrowCpp/Crow.git
    cd Crow
    mkdir build
    cd build
    cmake ..
    make
pour compiler faire make #voir le makefile


pour executer ./transport_api