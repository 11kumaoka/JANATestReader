

Simple Physics Simulation + Simple detector Simulation in eic-shell
```
git clone https://github.com/atolosadelgado/tutorial_dd4hep_24.git
cd tutorial_dd4hep_24/
cmake -B build -S . -DCMAKE_INSTALL_PREFIX=install
cmake --build build -- install
export LD_LIBRARY_PATH=$PWD/install/lib:$LD_LIBRARY_PATH
ddsim --compactFile compact/simple_detector.xml --runType run --enableGun --gun.particle pi+ --gun.energy 10*GeV --gun.direction "0 0 1" --gun.position "0 0 -10*cm" --outputFile simple_tracker.edm4hep.root -N 100
```

Test JANA2 run using jason file
```
cd JANA2/src/example
git clone https://github.com/11kumaoka/JANATestReader
./eic-shell
cd ../../
mkdir build
cd build
cmake ..
make install
cd src/exampleJANATestReader
jana -Pplugins=JANATestReader data.json
```


