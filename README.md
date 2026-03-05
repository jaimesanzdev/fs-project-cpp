🎮 FS Project C++ Version (Work in Progress)

C++ game project built with SDL3 and CMake.

This repository contains the early-stage architecture and engine
foundation of a 2D game currently under development.
The focus at this stage is on building a clean, modular structure rather
than implementing final gameplay logic.

------------------------------------------------------------------------

🚧 Project Status

Early development phase

Currently implemented:

-   🪟 Window creation and initialization (SDL3)
-   🎮 Input handling system
-   🔁 Basic application loop
-   🖥 Renderer abstraction layer
-   📁 Modular folder structure
-   ⚙️ CMake-based build system

Gameplay logic and final content are not yet implemented.

------------------------------------------------------------------------

🧱 Architecture Overview

The project is structured with separation of responsibilities in mind:

    src/
      app/      → Application entry point and high-level orchestration
      core/     → Input and core abstractions
      render/   → Rendering interface and SDL renderer implementation
      platform/ → SDL platform layer

🎯 Design Goals

-   Clear separation between platform layer and game logic
-   Modular rendering abstraction
-   Minimal coupling between systems
-   Scalable architecture for future gameplay systems
-   Engine-oriented design thinking

------------------------------------------------------------------------

🛠 Tech Stack

-   💻 C++ (modern standard)
-   🎮 SDL3
-   🧰 CMake
-   🌍 Cross-platform oriented structure

------------------------------------------------------------------------

🧩 Build Instructions

macOS / Linux

    cmake -S . -B build
    cmake --build build
    ./build/<executable_name>

Windows

    cmake -S . -B build
    cmake --build build --config Release

Make sure SDL3 is installed or available to CMake.

------------------------------------------------------------------------

🧠 Development Philosophy

This project prioritizes:

-   🏗 Engine-level thinking
-   🧼 Clean architecture
-   📈 Long-term maintainability
-   🔄 Clear system boundaries
-   🧩 Separation between systems and gameplay

The objective is not rapid prototyping, but building a solid foundation
suitable for a publishable title.

------------------------------------------------------------------------

📌 Notes

🔒 This repository is private and represents an active commercial
project under development.

Certain assets and gameplay systems may not be included in this
repository.
