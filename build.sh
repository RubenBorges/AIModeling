cmake -DCMAKE_BUILD_TYPE=Release -GNinja . -B build-release --clean-first
cd build-release && ninja