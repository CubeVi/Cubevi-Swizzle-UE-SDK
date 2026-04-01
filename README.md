<div align="center">
  <img src="doc/src/512x512.png" alt="Logo" width="80" height="80">

  <h3 align="center">CubeVi Swizzle SDK Unreal</h3>

  <p align="center">
    An Unreal Engine Plugin for light field rendering and naked-eye 3D display.
    <br />
    <a href="./README_zh.md">中文文档</a> | <a href="https://cubevi.com/">Website</a> | <a href="https://discord.com/invite/ZzEhKNJE8g">Discord</a>
  </p>
</div>

## 1. Introduction
**CubeSwizzle** is a naked-eye 3D rendering plugin designed specifically for Unreal Engine. It combines the stereoscopic camera rendering (left and right eye) within UE with eye-tracking data obtained from external hardware. By utilizing underlying grating algorithms and custom Shaders, it interleaves and synthesizes the images at the pixel level, ultimately outputting a dispersion-processed image suitable for naked-eye 3D displays.

The plugin supports dynamic focal plane adjustment (Lens Shift) to achieve a zero-parallax effect and provides highly encapsulated Blueprint managers for a "plug-and-play" 3D rendering experience.

Note: This plugin is exclusively designed for use with Hardware [CubeVi PLAY 27-inch 5K Glasses-Free 3D Monitor](https://cubevi.com/blogs/news/cubevi-play-developer-program-application).

## 2. Dependencies
- **Unreal Engine**: UE 5.0 or higher.
- **Operating System**: Windows 64-bit.
- **Environment Configuration**: Relies on hardware configuration files (e.g., `current_device.json`) located in the local `%APPDATA%` directory.
- **⚠️ Critical Conflict Warning**: 
  This plugin integrates `onnxruntime.dll` for eye-tracking inference. To prevent severe memory access conflicts that can cause engine crashes (Fatal Error), you **MUST** disable the following built-in neural network plugins in your UE project via `Edit -> Plugins`:
  - `NNERuntimeORT`
  - `NNERuntimeORTCpu`
  - `NNEDenoiser`

## 3. Quick Start
1. **Install the Plugin**: Copy this plugin folder into the `Plugins` directory of your UE project's root folder.
2. **Resolve Conflicts**: Launch the project, disable the three NNE plugins mentioned above in the Plugin Manager, and restart the engine.
3. **Place Core Assets**:
   - Open the `CubeSwizzle Content` directory in the Content Browser (ensure "Show Plugin Content" is checked).
   - Drag and drop the **`BP_CubeSwizzleManager`** Blueprint into the scene (handles lifecycle and full-screen UI generation).
   - Drag and drop the **`CubeSwizzleStereoRig`** into the scene and aim it at your 3D target.
4. **Play**: Click Play, and the plugin will automatically take over the screen rendering and output the naked-eye 3D image.

### Core Parameters & Settings
Select the `CubeSwizzleStereoRig` in the scene, and you can adjust the following important parameters in the Details Panel:
- **Focus Target**: The visual focal point. Used in conjunction with `Lock Focal Plane To Target`.
- **Lock Focal Plane To Target**: When checked, the camera's Focal Plane (the zero-parallax plane) will be automatically and dynamically locked to the vertical distance between the camera and the `Focus Target`. This is crucial for achieving the "pop-out" 3D effect.
- **Show Debug Plane**: When checked, a translucent plane will be rendered in the scene, representing the exact location of the current focal plane, which is very helpful for debugging and alignment.
- **Follow Target**: The actor the camera will follow. Once set, the stereo rig will follow this target's movement steadily and in real-time.

> **💡 Blueprint Dynamic Binding Tip**:
> If your target object is spawned dynamically at runtime (e.g., a Player Character), you cannot assign it in the Details Panel beforehand.
> **Solution**: In the Blueprint where the target is spawned (or its own BeginPlay), use the `Get Actor Of Class (CubeSwizzleStereoRig)` node to find the rig, then call its `Set Focus Target` or `Set Follow Target` function, passing `Self` to bind it instantly.

## 4. License
This project is licensed under the **Apache License 2.0**. For more details, please refer to the [LICENSE.txt](LICENSE.txt) file located in the root directory.