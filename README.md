# GHOSTBUS EQ

A dark, resizable, eight-band parametric equalizer for VST3 and Standalone, built with JUCE 8 and C++17. It includes per-band filter types and slope selection, smoothed stereo processing, a log-frequency response display, a real-time FFT analyzer, host-automatable parameters, and ten factory presets.

## Preview the interface on Windows 10/11

The Standalone application opens the full plugin editor without requiring FL Studio or installing the VST3. Install Visual Studio 2022 with **Desktop development with C++**, CMake 3.22+, Git, and a working internet connection (the first configure downloads JUCE 8.0.6).

Open PowerShell in the cloned repository and run:

```powershell
.\preview.ps1
```

The script configures the CMake build, compiles the Standalone app in Release mode, then launches it automatically. If you want to explicitly select Visual Studio 2022, run:

```powershell
.\preview.ps1 -Generator "Visual Studio 17 2022"
```

The standalone application is built by CMake target `GHOSTBUS_EQ_Standalone`; the convenient `GHOSTBUS_EQ_Preview` target can also be built directly after configuring:

```powershell
cmake --build build --config Release --target GHOSTBUS_EQ_Preview
```

To capture and share the actual interface, launch the preview and press **Win+Shift+S** to use the Windows Snipping Tool. The editor opens at 1100 × 650 and can be resized. Its graph, band nodes, analyzer, band controls, and bottom toolbar are part of the same editor shown in Standalone and in the VST3 host.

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
