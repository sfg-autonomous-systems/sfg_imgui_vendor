# SFG ImGui Vendor

A ROS 2 vendor package that provides [Dear ImGui](https://github.com/ocornut/imgui), [ImGuizmo](https://github.com/CedricGuillemet/ImGuizmo), and [stduuid](https://github.com/mariusbancila/stduuid).

In addition to vendoring these third-party libraries, this package provides a set of C++ utilities and wrappers designed to eliminate the boilerplate of setting up an ImGui context with SDL3 and OpenGL3, and to make managing UI element lifecycles safer and easier.

## Provided Utilities

### `MainWindow`

The `MainWindow` class abstracts away the boilerplate required to initialize SDL3, create an OpenGL context, handle DPI scaling, and manage the main application render loop.

* **Threaded by Default:** The window runs its event polling and rendering loop in its own thread upon instantiation.
* **Highly Configurable:** Pass in a combination of custom `Flags` (e.g. `AlwaysOnTop`, `Borderless`, `VSync`, `Resizable`) to easily configure the SDL3 window without touching SDL APIs directly.
* **Clean Teardown:** Handles safe destruction of the ImGui context and SDL windows on exit.

### `GuiElement`

A base class meant to be inherited by downstream UI components.

* **Automatic ID Management:** In immediate mode GUIs, ID collisions are a common bug. `GuiElement` automatically generates a unique `uuid` upon creation.
* **Safe Rendering:** It wraps your custom `render_internal()` logic inside a `PushIdGuard`, ensuring that every element you create has a completely isolated ID stack.

### RAII Guards

C++ RAII wrappers for common ImGui state functions.

* `PushIdGuard`: Wraps `ImGui::PushID()` and `ImGui::PopID()`.
* `DisabledGuard`: Wraps `ImGui::BeginDisabled()` and `ImGui::EndDisabled()`.

## Examples

For reference usage see [sfg_rerun_bridge](https://github.com/sfg-autonomous-systems/sfg_rerun_bridge) or [sfg_trajectory_planner](https://github.com/sfg-autonomous-systems/sfg_trajectory_planner).

## Dependencies

In addition to the dependencies listed in [`package.xml`](package.xml), the following dependencies are required:

* `SDL3`