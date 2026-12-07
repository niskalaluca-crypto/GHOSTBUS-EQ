# GHOSTBUS EQ

A dark, resizable, eight-band parametric equalizer for VST3 and Standalone, built with JUCE 8 and C++17. It includes per-band filter types and slope selection, smoothed stereo processing, a log-frequency response display, a real-time FFT analyzer, host-automatable parameters, and ten factory presets.

## Build on Windows 10/11

1. Install Visual Studio 2022 with the **Desktop development with C++** workload and a recent CMake (3.22+).
2. Install Git and ensure it is on `PATH`. CMake downloads JUCE 8.0.6 with FetchContent on the first configure.
3. From a Visual Studio Developer PowerShell in this directory:

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release --target GHOSTBUS_EQ_VST3 GHOSTBUS_EQ_Standalone
```

The VST3 is normally written under `build/GHOSTBUS_EQ_artefacts/Release/VST3/` (generator-dependent); Standalone is in the corresponding `Standalone` directory. Copy/install the VST3 bundle to `C:\Program Files\Common Files\VST3` and rescan plugins in FL Studio.

Linux/macOS builds use the same CMake configure/build workflow with a supported compiler and platform audio dependencies. This environment-independent repository cannot verify a Windows/FL Studio host session; the project must be compiled on a machine with a C++ toolchain and network access to fetch JUCE.

## Operation

- Drag a band node to change frequency/gain; wheel over it to change Q. Double-click empty graph space to enable the next disabled band. Double-click a node to reset its gain. Right-click a node for band enable/disable and filter-type choices.
- Select a band node to edit exact values in the controls below the graph.
- Select a factory preset from the bottom bar. Parameters are exposed through JUCE's AudioProcessorValueTreeState for host automation and state save/restore.
- Analyzer has freeze, enable, FFT-size, and pre/post display controls.

Supported input/output layouts are mono and stereo. The audio path has no intentional latency. FFT analysis is kept off unless enabled and runs in the audio callback without locks or dynamic allocation.
