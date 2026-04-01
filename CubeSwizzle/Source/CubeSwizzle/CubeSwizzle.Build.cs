// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.IO;

public class CubeSwizzle : ModuleRules
{
	public CubeSwizzle(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;
		
		PublicIncludePaths.AddRange(
			new string[] {
				// ... add public include paths required here ...
			}
			);
				
		
		PrivateIncludePaths.AddRange(
			new string[] {
				// ... add other private include paths required here ...
			}
			);
			
		
		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"Json",
				"JsonUtilities",
				"Projects", // 用于 IPluginManager
				// ... add other public dependencies that you statically link with here ...
			}
			);
			
		
		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"CoreUObject",
				"Engine",
				"Slate",
				"SlateCore",
				// ... add private dependencies that you statically link with here ...	
			}
			);
		
		
		DynamicallyLoadedModuleNames.AddRange(
			new string[]
			{
				// ... add any modules that your module loads dynamically here ...
			}
			);

		// =====================================================================
		//  ThirdParty Library Integration (EyeTracking)
		// =====================================================================
		
		// 1. 定义第三方库的基础路径: Plugins/CubeSwizzle/Source/ThirdParty
		string ThirdPartyPath = Path.GetFullPath(Path.Combine(ModuleDirectory, "../ThirdParty"));
		
		// 2. 添加头文件包含路径
		PublicIncludePaths.Add(ThirdPartyPath);

		// 3. 链接静态库 (.lib)
		if (Target.Platform == UnrealTargetPlatform.Win64)
		{
			// 添加 LIB 文件
			string LibPath = Path.Combine(ThirdPartyPath, "facetrack_websockets_dll.lib");
			PublicAdditionalLibraries.Add(LibPath);

			// 4. 确保 DLL 被拷贝到 Binaries 目录 (以便运行时能加载)
			string[] DllNames = { 
				"facetrack_websockets_dll.dll", 
				"onnxruntime.dll", 
				"onnxruntime_providers_shared.dll" 
			};

			// 为了在编辑器中运行 (Editor)
			string EditorBinariesDir = Path.GetFullPath(Path.Combine(ModuleDirectory, "../../Binaries/Win64"));
			
			// 重点：使用 "$(TargetOutputDir)" 宏！这告诉 UBT 在打包(Cook)时，
			// 把 DLL 复制到最终生成的可执行文件 (.exe) 所在的同级目录中。
			string PackagedBinariesDir = "$(TargetOutputDir)";

			foreach(string DllName in DllNames)
			{
				string SourceDllPath = Path.Combine(ThirdPartyPath, DllName);
				
				// 1. 添加为 RuntimeDependency，确保打包时拷贝到最终的 Exe 旁边
				RuntimeDependencies.Add(Path.Combine(PackagedBinariesDir, DllName), SourceDllPath);
				
				// 2. 为了以防万一，同时也拷贝到插件自身的 Binaries 目录
				RuntimeDependencies.Add(Path.Combine(EditorBinariesDir, DllName), SourceDllPath);
			}
		}
	}
}
