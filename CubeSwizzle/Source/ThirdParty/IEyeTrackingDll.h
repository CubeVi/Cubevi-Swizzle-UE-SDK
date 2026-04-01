#pragma once
#ifdef __cplusplus
#include <cstdint>
#else
#include <stdint.h>
#endif



#ifdef EYETRACKING_EXPORTS
#define EYETRACKING_API __declspec(dllexport)
#else
#define EYETRACKING_API __declspec(dllimport)
#endif

#ifdef __cplusplus
extern "C" {
#endif
    


    // 启动眼球追踪（完全等效于MyStartEyeTracking）
    EYETRACKING_API bool StartEyeTracking(int32_t cam0Index, int32_t cam1Index);
    
    // 启动眼球追踪(推荐使用)
    EYETRACKING_API bool MyStartEyeTracking();

    // 启动眼球追踪（完全等效于MyStartEyeTracking）
    EYETRACKING_API bool StartEyeTrackingByVidPid(const char* cam0VidPid, const char* cam1VidPid);

    // 设置ip和port
    EYETRACKING_API void SetServerIpAndPort(const char* ip, int32_t port);

    // 设置cam的timeout(单位: 毫秒)
    EYETRACKING_API void SetCameraTimeoutMs(int32_t timeoutms);

    // 获取眼球位置数据
    EYETRACKING_API int32_t GetEyePositionData(char* buffer, int32_t bufferSize);

    EYETRACKING_API void SetPredictTimeMs(float predictTimeMs);

    // 停止眼球追踪
    EYETRACKING_API void StopEyeTracking();
    
    // 获取最后一个错误信息。返回值是复制的长度，若<0表示失败，此时不会pop。
    EYETRACKING_API int32_t MyGetLastErrorAndPop(char* buffer, int32_t bufferSize);
    
    // 检查是否有错误
    EYETRACKING_API bool HasError();
    
    // 清空错误队列
    EYETRACKING_API void ClearErrors();

    // 检查是否已连接(描述底层连接状态)
    EYETRACKING_API bool IsConnected();

    // 检查是否正在运行
    EYETRACKING_API bool IsRunning();

    // 获取x0. 返回值是Array长度。
    EYETRACKING_API int32_t GetX0Array(float* buffer, int32_t bufferSize);

    // 测试这个过程，这里可以利用testJsonPath对应的json作为输入而非实时的眼球位置数据来计算x0参数
    EYETRACKING_API int32_t GetTestX0Array(float* buffer, int32_t bufferSize, const char* testJsonPath, int32_t testJsonPathSize);

    // 设置onnx模型路径(用于计算x0_2)
    EYETRACKING_API int32_t SetOnnxPath(const char* onnxPath, int32_t onnxPathSize);
    // 设置json文件路径(用于计算x0_1)
    EYETRACKING_API int32_t SetConfigJsonPath(const char* jsonPath, int32_t jsonPathSize);

    /**
     *     设置dll的配置文件路径（这样部分选项可以从文件里面读取，不需要额外设置）
     *     优先级：主动调用Set, 例如SetServerIpAndPort = 调用该SetDllConfigPath配置所有相关选项 > 默认配置文件的值 >我们硬编码的默认值。
     *     同优先级下以最后调用为准。
     *     配置文件的默认路径：%APPDATA%/OpenstageAI/configs/eye_tracking_dll_config.json
     * 
     * 返回值：1表示成功，-1表示失败
     */
    EYETRACKING_API int32_t SetDllConfigPath(const char* configPath, int32_t configPathSize);

    // 设置摄像头参数（已弃用）
    EYETRACKING_API void SetCameraParameters(int32_t camIndex, int32_t width, int32_t height, int32_t fps);

    // 检查摄像头是否可用（已弃用, 总是返回true）
    EYETRACKING_API bool IsCameraAvailable(int32_t camIndex);
    // 设置模型路径(已弃用)
    EYETRACKING_API void SetModelPath(const char* modelPath);
    
    // 尝试重新连接摄像头（已弃用）
    EYETRACKING_API bool TryReconnectCamera(int32_t camIndex);
    
    // 根据VID/PID获取摄像头索引（已弃用）
    EYETRACKING_API int32_t GetCameraIndexByVidPid(const char* vidPid);
    
    // 根据VID/PID和序号获取摄像头索引（0表示第一个匹配的）（已弃用）
    EYETRACKING_API int32_t GetCameraIndexByVidPidAndOrder(const char* vidPid, int32_t order);
    
    // 获取所有摄像头的VID/PID信息（已弃用）
    EYETRACKING_API int32_t GetAllCameraVidPid(char* buffer, int32_t bufferSize);
    
    // 检查指定VID/PID的摄像头是否可用（已弃用, 总是返回true）
    EYETRACKING_API bool IsCameraAvailableByVidPid(const char* vidPid);
#ifdef __cplusplus
}
#endif
