<div align="center">
  <img src="doc/src/512x512.png" alt="Logo" width="80" height="80">

  <h3 align="center">CubeVi Swizzle SDK Unreal</h3>

  <p align="center">
    一款用于光场渲染和裸眼 3D 显示的虚幻引擎插件。
    <br />
    <a href="./README.md">English</a> | <a href="https://cubevi.com/">Website</a> | <a href="https://discord.com/invite/ZzEhKNJE8g">Discord</a>
  </p>
</div>

## 1. 项目介绍 (Introduction)
**CubeSwizzle** 是一个专为 Unreal Engine 设计的裸眼 3D 渲染插件。它将 UE 内部渲染的立体相机画面（左右眼）与外部硬件获取的眼动追踪数据相结合，通过底层光栅算法和自定义 Shader，在像素级别对画面进行交织合成，最终输出适用于裸眼 3D 屏幕的色散处理画面。

该插件支持动态焦平面调整 (Lens Shift)，实现了零视差效果，并提供了高度封装的蓝图管理器，实现“即插即用”的 3D 渲染体验。

注意：此插件专为配合硬件 [CubeVi PLAY 27英寸5K裸眼3D显示器](https://cubevi.com/blogs/news/cubevi-play-developer-program-application) 使用而设计.  

## 2. 项目依赖 (Dependencies)
- **Unreal Engine**: UE 5.0 或更高版本。
- **操作系统**: Windows 64-bit。
- **环境配置**: 依赖本地 `%APPDATA%` 目录下的硬件配置文件 (`current_device.json` 等)。
- **⚠️ 关键冲突警告**: 
  本插件底层集成了 `onnxruntime.dll` 用于眼动追踪推理。为避免冲突导致引擎闪退，**必须**在 UE 项目的 `Edit -> Plugins` 中禁用以下引擎自带的神经网络插件：
  - `NNERuntimeORT`
  - `NNERuntimeORTCpu`
  - `NNEDenoiser`

## 3. 快速使用 (Quick Start)
1. **安装插件**：将本插件文件夹复制到你的 UE 项目根目录的 `Plugins` 文件夹下。
2. **解决冲突**：启动项目，在插件管理器中禁用上述提到的三个 NNE 插件并重启引擎。
3. **放置核心资产**：
   - 在内容浏览器中打开 `CubeSwizzle Content` 目录（确保勾选了 "Show Plugin Content"）。
   - 将 **`BP_CubeSwizzleManager`** 蓝图拖入场景中（负责生命周期和全屏 UI 生成）。
   - 将 **`CubeSwizzleStereoRig`** 拖入场景，并将其对准你需要展示的 3D 目标。
4. **运行**：点击 Play，插件将自动接管屏幕渲染并输出裸眼 3D 画面。

### 核心参数说明与设置
选中场景中的 `CubeSwizzleStereoRig`，在细节面板中可调整以下重要参数：
- **Focus Target**：视觉焦点目标。配合 `Lock Focal Plane To Target` 使用。
- **Lock Focal Plane To Target**：勾选后，相机的焦平面（Focal Plane，即零视差平面）将自动实时锁定为相机到 `Focus Target` 的垂直距离。这是实现物体跳出屏幕效果的关键。
- **Show Debug Plane**：勾选后，在场景中会显示一个半透明的平面，代表当前焦平面所在的确切位置，方便调试和对齐。
- **Follow Target**：相机跟随目标。设置后，立体相机将实时、稳定地跟随该物体移动。

> **💡 蓝图动态绑定提示**：
> 如果你的目标物体是运行时动态生成的（比如玩家角色），你无法在细节面板中预先指定它。
> **解决方法**：在目标物体生成后的蓝图中，使用 `Get Actor Of Class (CubeSwizzleStereoRig)` 节点找到相机，然后调用其 `Set Focus Target` 或 `Set Follow Target` 函数，将自身 (`Self`) 传入即可完成快捷绑定。

## 4. 许可证 (License)
本项目采用 **Apache License 2.0** 许可证。详情请参阅项目根目录下的 [LICENSE.txt](LICENSE.txt) 文件。