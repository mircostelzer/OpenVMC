# OpenVMC

OpenVMC is a small virtual MIDI controller built with [JUCE](https://github.com/juce-framework/JUCE). It puts a set of note buttons, percussion triggers, toggle controls, and rotary MIDI controls on one screen, so you can send MIDI to another application without a hardware controller.

This is a personal learning project: a way to explore JUCE, MIDI, and custom interface components while building something useful. The code is shared as an open source contribution and is released under the [MIT License](LICENSE). The project is still evolving, and its starter layout is currently defined in code.

## Features

- **Note buttons** send Note On when pressed and Note Off when released.
- **Percussion buttons** send a short Note On/Note Off pair when pressed.
- **Toggle buttons** send a Control Change (CC) value of 127 when switched on and 0 when switched off.
- **Rotary controls** send CC values from 0 to 127 as they move.
- **Play and Edit modes** let you use the controls or change note assignments and slider CC assignments from the interface.
- **A custom dark interface** draws the controls with a shared color theme and JUCE LookAndFeel implementation.

MIDI messages are sent on channel 1. The default scene contains two rows of five note buttons, five toggle buttons, five percussion buttons, and five rotary controls.

## Using the controller

1. Start OpenVMC and a MIDI-capable application that can receive MIDI.
2. Connect that application to OpenVMC's virtual MIDI output.
3. Use the controls in **Play** mode. Click **Edit**, then right-click a note or percussion button to choose its note, or a rotary control to choose its CC number. Click **Play** to return to sending MIDI.

The current Windows setup requires loopMIDI to open the virtual connection and looks specifically for a MIDI output named `loopMIDI Port`, so create a port with that name in loopMIDI before starting the app. On Linux, OpenVMC creates a virtual output named `My virtual MIDI port`. MIDI port setup is platform-specific in the current implementation.

## Build

OpenVMC is a JUCE GUI application maintained as a Projucer project in [`VirtualMIDIController.jucer`](VirtualMIDIController.jucer). JUCE itself is not included in this repository.

1. Install JUCE and open `VirtualMIDIController.jucer` with Projucer.
2. Set the JUCE module paths for your machine. The paths stored in the project file point to the original development setup and may need updating.
3. Generate the project files for your platform, then build with the generated IDE or build system.

The project currently includes Linux Makefile and Visual Studio 2026 exporters. A compatible JUCE installation is required; the project uses JUCE's GUI and MIDI modules.

### Build scripts

After generating the platform exporter in Projucer, use the platform script to build the application.

**Windows**

Run the build from a Developer PowerShell for Visual Studio so that MSBuild is available (you can also run the script from a Powershell session where MSBuild is available from PATH):

```powershell
.\Scripts\build_windows.ps1
```

The script builds the `Release`/`x64` configuration by default. Other values can be supplied as parameters:

```powershell
.\Scripts\build_windows.ps1 -Configuration Debug -Platform x64
```

**Linux**

Generate the Linux Makefile exporter in Projucer, then run:

```bash
./Scripts/build_linux.sh
```

The Linux script builds the `Release` configuration using the Makefile in `Builds/LinuxMakefile`.

### Package scripts

Build the application first, then package it for distribution. Pass the package version as required by the script.

**Windows**

```powershell
.\Scripts\package_windows.ps1 -Version 1.0.0
```

This creates `Dist/VirtualMIDIController-windows-x64/` and `Dist/VirtualMIDIController-1.0.0-windows-x64.zip`.

**Linux**

```bash
./Scripts/package_linux.sh 1.0.0
```

This creates `Dist/VirtualMIDIController-linux-x64/` and `Dist/VirtualMIDIController-1.0.0-linux-x64.tar.gz`. It also writes `dependencies.txt` with the executable's shared-library dependencies and fails if any required library is missing.

## Project structure

- `Source/Main.cpp` starts the JUCE application and creates its window.
- `Source/ControllerComponent.*` creates the default control layout and translates UI events into MIDI messages.
- `Source/GUI/SceneComponent.*` lays out the control groups and switches between Play and Edit modes.
- `Source/GUI/Groups/` contains reusable groups for buttons and sliders, including the event forwarding to the controller.
- `Source/GUI/Buttons/` implements note, percussion, and toggle button behaviours.
- `Source/GUI/MidiSlider.*` implements the rotary CC control; 
- `MidiEditable.*` interface for the editing behaviour;
- `MidiButtonListener.h` and `MidiSliderListener.h` define the callbacks for the controller to receive events from the controls.
- `Source/GUI/MidiLookAndFeel.*` and `MidiTheme.h` define the custom drawing and shared colors.

The component structure keeps the interface, control behavior, and MIDI output handling in separate pieces, while using JUCE components and listener callbacks to connect them. The initial arrangement is intentionally simple and provides a foundation for further learning and contributions.

## Future Work

The project is still evolving, and the following features are planned for future development:
- A more flexible layout system, allowing users to create and save custom scenes.
- Further refinements of the controls and interface, including more control types and improved visual feedback.
- Support for additional MIDI message types, such as pitch bend and aftertouch.
- Cross-platform testing and improvements, especially for Linux and macOS.

## Contributing

Suggestions, bug reports, and contributions are welcome. Since this is an actively developing personal project, please describe the behavior you observed and the platform you are using when reporting an issue.
