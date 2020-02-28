#install code development packages
apt-get install -y git wget curl zsh vim

#install vscode
wget -q 'https://go.microsoft.com/fwlink/?LinkID=760868' -O code.deb
dpkg -i code.deb

#install clang and llvm toolchain
wget https://apt.llvm.org/llvm.sh
chmod +x llvm.sh
./llvm.sh 9
rm llvm.sh
apt-get install -y clang-format clang-tidy clang-tools clang clangd libc++-dev libc++1 libc++abi-dev libc++abi1 libclang-dev llvm-dev llvm-runtime llvm

# Dependencies for Google Test library
apt-get install -y autotools-dev libtool

#build and install googletest, googlemock
wget https://github.com/google/googletest/archive/release-1.10.0.tar.gz
tar xzf release-1.10.0.tar.gz
cd googletest-release-1.10.0
cmake -DBUILD_SHARED_LIBS=ON .
make

sudo cp -rf googletest/include/gtest /usr/include
sudo cp -rf googlemock/include/gmock /usr/include
sudo cp lib/libg* /usr/lib/

#install doxygen
sudo apt-get install -y doxygen

# Install gmp library
apt-get install -y libgmp3-dev

# Install shellcheck
apt-get install -y xz-utils
cd /tmp || exit 1
wget "https://storage.googleapis.com/shellcheck/shellcheck-stable.linux.x86_64.tar.xz"
tar --xz -xvf shellcheck-stable.linux.x86_64.tar.xz
cp shellcheck-stable/shellcheck /usr/bin/

# Install lint tools
apt-get install -y cppcheck

pip install pylint

