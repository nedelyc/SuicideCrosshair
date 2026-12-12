// language: C++, file: main.cpp, target: Windows 10/11 x64, MSVC
#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <iostream>
#include <string>

#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")

HWND g_hWnd = nullptr;
ID3D11Device* g_pDevice = nullptr;
ID3D11DeviceContext* g_pContext = nullptr;
IDXGISwapChain* g_pSwapChain = nullptr;
ID3D11RenderTargetView* g_pRenderTarget = nullptr;
bool g_Running = true;
bool g_MenuOpen = true;

struct Config {
    bool enabled = true;
    int style = 0;
    float size = 10.0f;
    float thickness = 2.0f;
    float gap = 4.0f;
    float opacity = 1.0f;
    ImVec4 color = ImVec4(0.0f, 0.94f, 1.0f, 1.0f);
    ImVec4 outline_color = ImVec4(0.0f, 0.0f, 0.0f, 1.0f);
    bool outline = true;
    bool hitmarker = true;
} g_Cfg;

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

bool InitD3D(HWND hWnd) {
    DXGI_SWAP_CHAIN_DESC sd = {};
    sd.BufferCount = 2;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = hWnd;
    sd.SampleDesc.Count = 1;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0,
        D3D11_SDK_VERSION, &sd, &g_pSwapChain, &g_pDevice, nullptr, &g_pContext);

    ID3D11Texture2D* pBackBuffer = nullptr;
    g_pSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (LPVOID*)&pBackBuffer);
    if (pBackBuffer) {
        g_pDevice->CreateRenderTargetView(pBackBuffer, nullptr, &g_pRenderTarget);
        pBackBuffer->Release();
    }
    return true;
}

void SetupImGuiStyle() {
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 0.0f;
    style.FrameRounding = 2.0f;
    style.ScrollbarRounding = 2.0f;
    style.GrabRounding = 2.0f;
    
    ImVec4* colors = style.Colors;
    colors[ImGuiCol_Text] = ImVec4(0.88f, 0.88f, 0.88f, 1.00f);
    colors[ImGuiCol_WindowBg] = ImVec4(0.07f, 0.07f, 0.08f, 1.00f);
    colors[ImGuiCol_Border] = ImVec4(0.16f, 0.16f, 0.20f, 1.00f);
    colors[ImGuiCol_FrameBg] = ImVec4(0.04f, 0.04f, 0.04f, 1.00f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.10f, 0.10f, 0.12f, 1.00f);
    colors[ImGuiCol_Button] = ImVec4(0.07f, 0.07f, 0.08f, 1.00f);
    colors[ImGuiCol_ButtonHovered] = ImVec4(0.00f, 0.94f, 1.00f, 0.20f);
    colors[ImGuiCol_ButtonActive] = ImVec4(0.00f, 0.94f, 1.00f, 0.40f);
    colors[ImGuiCol_Header] = ImVec4(0.00f, 0.94f, 1.00f, 0.20f);
    colors[ImGuiCol_HeaderHovered] = ImVec4(0.00f, 0.94f, 1.00f, 0.30f);
    colors[ImGuiCol_HeaderActive] = ImVec4(0.00f, 0.94f, 1.00f, 0.40f);
    colors[ImGuiCol_CheckMark] = ImVec4(0.00f, 0.94f, 1.00f, 1.00f);
    colors[ImGuiCol_SliderGrab] = ImVec4(0.00f, 0.94f, 1.00f, 1.00f);
    colors[ImGuiCol_SliderGrabActive] = ImVec4(0.00f, 1.00f, 1.00f, 1.00f);
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam)) return true;

    switch (msg) {
    case WM_DESTROY: PostQuitMessage(0); return 0;
    case WM_KEYDOWN:
        if (wParam == VK_RSHIFT) g_MenuOpen = !g_MenuOpen;
        break;
    }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}

void RenderCrosshair(ImDrawList* drawList, ImVec2 center) {
    if (!g_Cfg.enabled) return;
    
    ImU32 col = ImGui::ColorConvertFloat4ToU32(ImVec4(g_Cfg.color.x, g_Cfg.color.y, g_Cfg.color.z, g_Cfg.opacity));
    ImU32 outCol = ImGui::ColorConvertFloat4ToU32(ImVec4(0, 0, 0, g_Cfg.opacity));
    float s = g_Cfg.size;
    float g = g_Cfg.gap;
    float t = g_Cfg.thickness;
    float t_out = t + 2.0f;

    auto line = [&](ImVec2 p1, ImVec2 p2, ImU32 c, float th) { drawList->AddLine(p1, p2, c, th); };

    if (g_Cfg.style == 0) { // Cross
        if (g_Cfg.outline) {
            line(ImVec2(center.x - g - s, center.y), ImVec2(center.x - g, center.y), outCol, t_out);
            line(ImVec2(center.x + g, center.y), ImVec2(center.x + g + s, center.y), outCol, t_out);
            line(ImVec2(center.x, center.y - g - s), ImVec2(center.x, center.y - g), outCol, t_out);
            line(ImVec2(center.x, center.y + g), ImVec2(center.x, center.y + g + s), outCol, t_out);
        }
        line(ImVec2(center.x - g - s, center.y), ImVec2(center.x - g, center.y), col, t);
        line(ImVec2(center.x + g, center.y), ImVec2(center.x + g + s, center.y), col, t);
        line(ImVec2(center.x, center.y - g - s), ImVec2(center.x, center.y - g), col, t);
        line(ImVec2(center.x, center.y + g), ImVec2(center.x, center.y + g + s), col, t);
    } else if (g_Cfg.style == 1) { // Dot
        if (g_Cfg.outline) drawList->AddCircleFilled(center, s + 1, outCol);
        drawList->AddCircleFilled(center, s, col);
    } else if (g_Cfg.style == 2) { // Circle
        if (g_Cfg.outline) drawList->AddCircle(center, s + g, outCol, 0, t_out);
        drawList->AddCircle(center, s + g, col, 0, t);
    }
}

void UpdateLoop() {
    while (g_Running) {
        if (!g_hWnd) {
            WNDCLASSEXW wc = { sizeof(WNDCLASSEXW) };
            wc.lpfnWndProc = WndProc;
            wc.hInstance = GetModuleHandle(nullptr);
            wc.lpszClassName = L"SuicideOverlay";
            RegisterClassExW(&wc);

            int sw = GetSystemMetrics(SM_CXSCREEN);
            int sh = GetSystemMetrics(SM_CYSCREEN);

            g_hWnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_TOOLWINDOW,
                L"SuicideOverlay", L"SUICIDE", WS_POPUP, 0, 0, sw, sh, nullptr, nullptr, wc.hInstance, nullptr);
            
            SetLayeredWindowAttributes(g_hWnd, 0, 255, LWA_ALPHA);
            ShowWindow(g_hWnd, SW_SHOW);
            InitD3D(g_hWnd);

            IMGUI_CHECKVERSION();
            ImGui::CreateContext();
            ImGui::GetIO().IniFilename = nullptr;
            ImGui_ImplWin32_Init(g_hWnd);
            ImGui_ImplDX11_Init(g_pDevice, g_pContext);
            SetupImGuiStyle();
        }

        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        ImVec2 center = ImVec2(ImGui::GetIO().DisplaySize.x * 0.5f, ImGui::GetIO().DisplaySize.y * 0.5f);
        RenderCrosshair(ImGui::GetBackgroundDrawList(), center);

        if (g_MenuOpen) {
            ImGui::SetNextWindowSize(ImVec2(350, 400), ImGuiCond_FirstUseEver);
            ImGui::Begin("SUICIDE // Config", &g_MenuOpen, ImGuiWindowFlags_NoCollapse);
            
            if (ImGui::BeginTabBar("SettingsTabs")) {
                if (ImGui::BeginTabItem("Crosshair")) {
                    ImGui::Checkbox("Enable Crosshair", &g_Cfg.enabled);
                    ImGui::Separator();
                    
                    const char* styles[] = { "Cross", "Dot", "Circle" };
                    ImGui::Combo("Style", &g_Cfg.style, styles, IM_ARRAYSIZE(styles));
                    ImGui::SliderFloat("Size", &g_Cfg.size, 1.0f, 50.0f);
                    ImGui::SliderFloat("Thickness", &g_Cfg.thickness, 1.0f, 10.0f);
                    ImGui::SliderFloat("Gap", &g_Cfg.gap, 0.0f, 30.0f);
                    
                    ImGui::Separator();
                    ImGui::ColorEdit4("Main Color", (float*)&g_Cfg.color, ImGuiColorEditFlags_NoInputs);
                    ImGui::Checkbox("Outline", &g_Cfg.outline);
                    
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem("Visuals")) {
                    ImGui::SliderFloat("Opacity", &g_Cfg.opacity, 0.1f, 1.0f);
                    ImGui::Checkbox("Hitmarker", &g_Cfg.hitmarker);
                    ImGui::EndTabItem();
                }
                ImGui::EndTabBar();
            }
            ImGui::End();
        }

        ImGui::Render();
        g_pContext->OMSetRenderTargets(1, &g_pRenderTarget, nullptr);
        float clearColor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        g_pContext->ClearRenderTargetView(g_pRenderTarget, clearColor);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
        g_pSwapChain->Present(0, 0);

        Sleep(16);
    }
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    ShowWindow(GetConsoleWindow(), SW_HIDE);
    CreateThread(nullptr, 0, (LPTHREAD_START_ROUTINE)UpdateLoop, nullptr, 0, nullptr);
    
    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}
