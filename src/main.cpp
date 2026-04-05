// main.cpp

#include "AppInit/AppInit.hpp"
#include "imgui/imgui.h"
#include <iostream>
#include "main.hpp"
#include "include/read-json.hpp" // 这里引入所需的头文件

ImVec2 Res(float x, float y, float scale) { // 这是一个简单实现将ImVec2数据类型乘以缩放比的函数
    return ImVec2(x * scale, y * scale);
}

const float DESIGN_W = 1920.0f; // 这里定义了设计稿中的窗口大小（实际上是宽和高）
const float DESIGN_H = 1080.0f;

int main() {
    // 1. 实例化我们的应用
    AppWindow app; // 这里是将AppWindow这个类实例化，具体可见其类定义

    // 2. 初始化窗口 (宽度1280, 高度800)
    if (!app.Init(1920, 1080, "这是一个窗口")) { // 这里通过检查窗口大小是否符合设定分辨率，如果不是，则作为异常退出（return -1就是一场推出的标识符）
        return -1;
    }

    glfwSetWindowAspectRatio(app.GetWindow(), 16, 9); // 这里通过glfwSetWindowAspectRatio这个glfw内置的函数实现了窗口宽高比的锁定

    AppWindow::MyTexture background = app.LoadTexture("../assets/1096686.png"); // 这里通过AppWindow::MyTexture和app实例中的LoadTexture这个函数将资源文件夹中的图片导入（具体可见其函数定义）
    AppWindow::MyTexture test_ch = app.LoadTexture("../assets/1278088.jpg"); // 同上

    LoadStory("story.json"); // 这里是调用LoadStory函数将json文件中的剧情塞到一个结构体中

    // 3. 这里可以加加载字体的代码
    ImGuiIO& io = ImGui::GetIO(); // 这里通过ImGui内置的函数实现了将Windows内置微软雅黑字体导入
    io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\msyh.ttc", 18.0f, nullptr, io.Fonts->GetGlyphRangesChineseSimplifiedCommon());

    ImVec4 clear_color = ImVec4(0.1f, 0.1f, 0.1f, 1.00f); // 背景颜色，后面会通过app实例的EndFrame函数使用

    // 4. 核心主循环！
    while (!app.ShouldClose()) {
        
        // 准备开始渲染新的一帧
        app.BeginFrame(); // 具体渲染管线细节可参考其定义

        // 下面就是UI的定义部分了，如果需要改动UI设计，只需修改以下部分即可

        // 1. 获取主窗口的尺寸（也就是你 GLFW 窗口的大小）
        ImGuiViewport* viewport = ImGui::GetMainViewport();

        float current_w = viewport -> Size.x; // 这里将视口（viewport）中的Size中的x的值赋给current_w（当前实际宽度）
        float current_h = viewport -> Size.y; // 同上

        float scale = current_w / DESIGN_W;  // 这里通过使用实际宽度与设计宽度做比来获取其缩放比，用于后续动态布局

        // 设置下一个窗口的位置和大小，直接对齐主视图
        ImGui::SetNextWindowPos(viewport->Pos); // 这里使用该函数设置下个窗口（背景的窗口）与主视口对其
        ImGui::SetNextWindowSize(viewport->Size);



        // 2. 设置“透明全屏”窗口的标志位
        // ImGuiWindowFlags_NoDecoration 相当于集成了无标题栏、无调整大小、无滚动条、无折叠
        ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoDecoration | 
                                        ImGuiWindowFlags_NoMove | 
                                        ImGuiWindowFlags_NoResize | 
                                        ImGuiWindowFlags_NoSavedSettings | 
                                        ImGuiWindowFlags_NoBringToFrontOnFocus |
                                        ImGuiWindowFlags_NoBackground; 

 
    ImGui::Begin("BackgroundWindow", nullptr, window_flags); // 这里是背景窗口的绘制，windo_flags是前面定义的属性，用于去除标题栏，使其无法调整大小、无法滚动条、无法折叠

    // A. 绘制背景图片
    if (background.DS) {
        ImGui::SetCursorPos(ImVec2(0, 0)); // 这里 （0，0）的意思是覆盖整个Windows窗口
        ImGui::Image((ImTextureID)background.DS, viewport->Size); // 这里通过Image函数，将载入显存的纹理（图片）显示，而Image函数需要传入一个纹理ID，这里的Size是指图片大小为整个视口
    }

    // B. 检测输入（放在背景层之后，UI层之前）
    if (ImGui::IsKeyPressed(ImGuiKey_Space) || ImGui::IsMouseClicked(0)) { // 这里通过检测是否按下空格（Space）或者鼠标被点击（IsMouseClicked）来触发事件
        if (!g_Script.empty() && g_CurrentLine < (int)g_Script.size() - 1) {
            g_CurrentLine++;
        }
    }

    // C. 绘制立绘 (居中)
    if (test_ch.DS) {
        float test_ch_w = 1071.0f * scale;
        float test_ch_h = 893.0f * scale;
        ImGui::SetCursorPos(ImVec2((viewport->Size.x - test_ch_w) * 0.5f, viewport->Size.y - test_ch_h));
        ImGui::Image((ImTextureID)test_ch.DS, ImVec2(test_ch_w, test_ch_h));
    }

    // D. 绘制对话框 (Galgame 核心部分)
    if (!g_Script.empty()) {
        float box_w = viewport->Size.x * 0.8f;
        float box_h = 200.0f * scale;
        // 让对话框水平居中，贴近底部
        ImGui::SetCursorPos(ImVec2((viewport->Size.x - box_w) * 0.5f, viewport->Size.y - box_h - 40.0f));

        // 设置子窗口背景颜色
        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0.6f));
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 10.0f); // 给对话框加点圆角

        // 使用 BeginChild 而不是 Begin
        ImGui::BeginChild("DialogueBox", ImVec2(box_w, box_h), true, ImGuiWindowFlags_NoScrollbar);
            
            ImGui::Indent(20.0f);
            ImGui::Spacing();
            // 显示名字
            ImGui::TextColored(ImVec4(1, 0.8f, 0, 1), u8"角色: %s", g_Script[g_CurrentLine].name.c_str());
            ImGui::Separator();
            ImGui::Spacing();
            // 显示文本
            ImGui::TextWrapped("%s", g_Script[g_CurrentLine].text.c_str());

        ImGui::EndChild();
        
        ImGui::PopStyleVar();
        ImGui::PopStyleColor();
    }

        ImGui::End(); // 结束 BackgroundWindow


        // 结束渲染并把画面提交给显卡
        app.EndFrame(clear_color);
    }

    // 5. 退出程序，清理内存
    app.Cleanup();
    return 0;
}