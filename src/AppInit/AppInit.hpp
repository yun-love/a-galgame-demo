#pragma once // 防止头文件被重复包含

// 引入所需的库
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_vulkan.h"
#include <stdio.h>
#include <stdlib.h>
#define GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

// 把原来散落的全局变量，全部变成类的“成员变量”
class AppWindow {
public:
    // 公开给 main.cpp 调用的接口
    bool Init(int width, int height, const char* title);
    void Cleanup();
    
    // 渲染循环控制
    void BeginFrame();
    void EndFrame(ImVec4 clear_color);
    bool ShouldClose();
    
    // 获取 GLFW 窗口指针 (为了 main 函数里可能要用)
    GLFWwindow* GetWindow() { return window; }

        struct MyTexture {
        VkImage         Image = VK_NULL_HANDLE;
        VkDeviceMemory  Memory = VK_NULL_HANDLE;
        VkImageView     View = VK_NULL_HANDLE;
        VkSampler       Sampler = VK_NULL_HANDLE;
        VkDescriptorSet DS = VK_NULL_HANDLE; // 给 ImGui 用的 ID
        int             Width, Height;
    };

    MyTexture LoadTexture(const char* path);
    void ReleaseTexture(MyTexture& tex);

private:
    // 私有内部函数
    void SetupVulkan(ImVector<const char*> instance_extensions);
    void SetupVulkanWindow(VkSurfaceKHR surface, int width, int height);

    // 原来的全局变量现在变成了私有成员
    GLFWwindow*             window = nullptr;
    VkAllocationCallbacks*  g_Allocator = nullptr;
    VkInstance              g_Instance = VK_NULL_HANDLE;
    VkPhysicalDevice        g_PhysicalDevice = VK_NULL_HANDLE;
    VkDevice                g_Device = VK_NULL_HANDLE;
    uint32_t                g_QueueFamily = (uint32_t)-1;
    VkQueue                 g_Queue = VK_NULL_HANDLE;
    VkPipelineCache         g_PipelineCache = VK_NULL_HANDLE;
    VkDescriptorPool        g_DescriptorPool = VK_NULL_HANDLE;

    ImGui_ImplVulkanH_Window g_MainWindowData;
    uint32_t                 g_MinImageCount = 2;
    bool                     g_SwapChainRebuild = false;


};