# About

This repo is a small project that serves as an example and reference for using GDExtension with Godot CPP. I found that there aren't good references for GDExtension projects that aren't completely trivial, and a lot of the APIs you need to use in order to get these projects to work are difficult to find and understand.

With this project, you can see a working, non-trivial example of just about every major pattern you would need in order to implement something in GDExtension:

- Creating signals for nodes
- Connecting to signals
- Exposing public methods to GDScript
- Exposing virtual methods to GDScript
- Calling GDScript virtual methods in c++
- Exposing c++ enums to GDScript
- Exposing static methods to GDScript
- How to handle RefCounted objects
- Exposing c++ properties in the editor
- Custom c++ Resources
- Taking input from GDScript
- Multithreading in c++
- Semaphores in c++
- Using your GDExtension objects in GDScript

Additionally, the code is overly commented in order to explain in detail the purpose of the code and useful tricks to work with GDExtension more efficiently. To supplement the comments, more general commentary is provided at the bottom of this README as a more general overview.

# Getting Started

Start by cloning this repo:

```bash
git clone https://github.com/jnlongnecker/godot-cpp-marbles
cd godot-cpp-marbles
```

Add the project in the Godot project launcher (found in godot-cpp-marbles/project/project.godot), then run the project with the play button in the editor.

# Setup for Editing

Run the following commands to build the GDExtension and make edits to the code:

```bash
cd godot-cpp
scons
cd ../
scons
```

# Tutorial

