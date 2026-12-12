// language: C++, file: main.cpp, target: Windows 10/11 x64, MSVC
#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <iostream>
#include <thread>
#include <chrono>
#include <string>

#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")

HWND g_hGameWnd = nullptr;
HWND g_hOverlayWnd = nullptr;
ID3D11Device* g_pDevice = nullptr;
ID3D11DeviceContext* g_pContext = nullptr;
IDXGISwapChain* g_pSwapChain = nullptr;
ID3D11RenderTargetView* g_pRenderTarget = nullptr;

bool g_Running = true;
bool g_MenuOpen = false;

struct Config {
    bool enabled = true;
    int style = 0;
    float size = 10.0f;
    float thickness = 2.0f;
    float gap = 4.0f;
    bool outline = true;
    ImVec4 color = ImVec4(0.0f, 0.94f, 1.0f, 1.0f);
    ImVec4 outline_color = ImVec4(0.0f, 0.0f, 0.0f, 1.0f);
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

    HRESULT hr = D3D11CreateDeviceAndSwapChain(
        nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0,
        D3D11_SDK_VERSION, &sd, &g_pSwapChain, &g_pDevice, nullptr, &g_pContext);
    if (FAILED(hr)) return false;

    ID3D11Texture2D* pBackBuffer = nullptr;
    g_pSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (LPVOID*)&pBackBuffer);
    if (pBackBuffer) {
        g_pDevice->CreateRenderTargetView(pBackBuffer, nullptr, &g_pRenderTarget);
        pBackBuffer->Release();
    }
    return true;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam)) return true;

    switch (msg) {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    case WM_KEYDOWN:
        if (wParam == VK_RSHIFT) {
            g_MenuOpen = !g_MenuOpen;
            LONG_PTR exStyle = GetWindowLongPtr(hWnd, GWL_EXSTYLE);
            if (g_MenuOpen) SetWindowLongPtr(hWnd, GWL_EXSTYLE, exStyle & ~WS_EX_TRANSPARENT);
            else SetWindowLongPtr(hWnd, GWL_EXSTYLE, exStyle | WS_EX_TRANSPARENT);
        }
        break;
    }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}

void RenderCrosshair(ImDrawList* drawList, ImVec2 center) {
    if (!g_Cfg.enabled) return;

    ImU32 col = ImGui::ColorConvertFloat4ToU32(g_Cfg.color);
    ImU32 outCol = ImGui::ColorConvertFloat4ToU32(g_Cfg.outline_color);
    float s = g_Cfg.size;
    float g = g_Cfg.gap;
    float t = g_Cfg.thickness;
    float t_out = t + 2.0f;

    auto drawLine = [&](ImVec2 p1, ImVec2 p2, ImU32 c, float th) {
        drawList->AddLine(p1, p2, c, th);
    };

    if (g_Cfg.style == 0) { 
        if (g_Cfg.outline) {
            drawLine(ImVec2(center.x - g - s, center.y), ImVec2(center.x - g, center.y), outCol, t_out);
            drawLine(ImVec2(center.x + g, center.y), ImVec2(center.x + g + s, center.y), outCol, t_out);
            drawLine(ImVec2(center.x, center.y - g - s), ImVec2(center.x, center.y - g), outCol, t_out);
            drawLine(ImVec2(center.x, center.y + g), ImVec2(center.x, center.y + g + s), outCol, t_out);
        }
        drawLine(ImVec2(center.x - g - s, center.y), ImVec2(center.x - g, center.y), col, t);
        drawLine(ImVec2(center.x + g, center.y), ImVec2(center.x + g + s, center.y), col, t);
        drawLine(ImVec2(center.x, center.y - g - s), ImVec2(center.x, center.y - g), col, t);
        drawLine(ImVec2(center.x, center.y + g), ImVec2(center.x, center.y + g + s), col, t);
    }
    else if (g_Cfg.style == 1) { 
        if (g_Cfg.outline) drawList->AddCircleFilled(center, s + 1, outCol);
        drawList->AddCircleFilled(center, s, col);
    }
    else if (g_Cfg.style == 2) { 
        if (g_Cfg.outline) drawList->AddCircle(center, s + g, outCol, 0, t_out);
        drawList->AddCircle(center, s + g, col, 0, t);
    }
    else if (g_Cfg.style == 3) { 
        if (g_Cfg.outline) drawList->AddCircle(center, s + g, outCol, 0, t_out);
        drawList->AddCircle(center, s + g, col, 0, t);
        if (g_Cfg.outline) {
            drawLine(ImVec2(center.x - g - s - 5, center.y), ImVec2(center.x - g - s, center.y), outCol, t_out);
            drawLine(ImVec2(center.x + g + s, center.y), ImVec2(center.x + g + s + 5, center.y), outCol, t_out);
            drawLine(ImVec2(center.x, center.y - g - s - 5), ImVec2(center.x, center.y - g - s), outCol, t_out);
            drawLine(ImVec2(center.x, center.y + g + s), ImVec2(center.x, center.y + g + s + 5), outCol, t_out);
        }
        drawLine(ImVec2(center.x - g - s - 5, center.y), ImVec2(center.x - g - s, center.y), col, t);
        drawLine(ImVec2(center.x + g + s, center.y), ImVec2(center.x + g + s + 5, center.y), col, t);
        drawLine(ImVec2(center.x, center.y - g - s - 5), ImVec2(center.x, center.y - g - s), col, t);
        drawLine(ImVec2(center.x, center.y + g + s), ImVec2(center.x, center.y + g + s + 5), col, t);
    }
    else if (g_Cfg.style == 4) { 
        if (g_Cfg.outline) {
            drawLine(ImVec2(center.x - g - s, center.y), ImVec2(center.x - g, center.y), outCol, t_out);
            drawLine(ImVec2(center.x + g, center.y), ImVec2(center.x + g + s, center.y), outCol, t_out);
            drawLine(ImVec2(center.x, center.y - g - s - 5), ImVec2(center.x, center.y - g), outCol, t_out);
        }
        drawLine(ImVec2(center.x - g - s, center.y), ImVec2(center.x - g, center.y), col, t);
        drawLine(ImVec2(center.x + g, center.y), ImVec2(center.x + g + s, center.y), col, t);
        drawLine(ImVec2(center.x, center.y - g - s - 5), ImVec2(center.x, center.y - g), col, t);
    }
}

void UpdateLoop() {
    while (g_Running) {
        g_hGameWnd = FindWindowW(nullptr, L"Rob Run");
        if (!g_hGameWnd) {
            if (g_hOverlayWnd) ShowWindow(g_hOverlayWnd, SW_HIDE);
            std::this_thread::sleep_for(std::chrono::seconds(1));
            continue;
        }

        if (!g_hOverlayWnd) {
            WNDCLASSEXW wc = { sizeof(WNDCLASSEXW) };
            wc.lpfnWndProc = WndProc;
            wc.hInstance = GetModuleHandle(nullptr);
            wc.lpszClassName = L"SuicideCrosshairUI";
            RegisterClassExW(&wc);

            int sw = GetSystemMetrics(SM_CXSCREEN);
            int sh = GetSystemMetrics(SM_CYSCREEN);

            g_hOverlayWnd = CreateWindowExW(
                WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_TOOLWINDOW,
                wc.lpszClassName, L"SUICIDE Crosshair",
                WS_POPUP, 0, 0, sw, sh,
                nullptr, nullptr, wc.hInstance, nullptr);

            SetLayeredWindowAttributes(g_hOverlayWnd, 0, 255, LWA_ALPHA);
            ShowWindow(g_hOverlayWnd, SW_SHOW);
            InitD3D(g_hOverlayWnd);

            IMGUI_CHECKVERSION();
            ImGui::CreateContext();
            ImGuiIO& io = ImGui::GetIO();
            io.IniFilename = nullptr;

            ImGui_ImplWin32_Init(g_hOverlayWnd);
            ImGui_ImplDX11_Init(g_pDevice, g_pContext);

            ImGui::StyleColorsDark();
            ImGuiStyle& style = ImGui::GetStyle();
            style.WindowRounding = 0.0f;
            style.Colors[ImGuiCol_WindowBg] = ImVec4(0.05f, 0.05f, 0.05f, 0.9f);
        }

        if (GetForegroundWindow() == g_hGameWnd || g_MenuOpen) {
            ShowWindow(g_hOverlayWnd, SW_SHOW);
            SetWindowPos(g_hOverlayWnd, HWND_TOPMOST, 0, 0, 
                GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), 
                SWP_NOACTIVATE | SWP_SHOWWINDOW);
        } else {
            ShowWindow(g_hOverlayWnd, SW_HIDE);
        }

        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        ImDrawList* drawList = ImGui::GetBackgroundDrawList();
        ImVec2 center = ImVec2(ImGui::GetIO().DisplaySize.x * 0.5f, ImGui::GetIO().DisplaySize.y * 0.5f);
        RenderCrosshair(drawList, center);

        if (g_MenuOpen) {
            ImGui::Begin("SUICIDE Crosshair Settings", &g_MenuOpen, ImGuiWindowFlags_AlwaysAutoResize);
            ImGui::Checkbox("Enable Crosshair", &g_Cfg.enabled);
            ImGui::Separator();
            
            const char* styles[] = { "Cross", "Dot", "Circle", "Circle + Cross", "T-Shape" };
            ImGui::Combo("Style", &g_Cfg.style, styles, IM_ARRAYSIZE(styles));
            
            ImGui::SliderFloat("Size", &g_Cfg.size, 1.0f, 50.0f);
            ImGui::SliderFloat("Thickness", &g_Cfg.thickness, 1.0f, 10.0f);
            ImGui::SliderFloat("Gap", &g_Cfg.gap, 0.0f, 20.0f);
            
            ImGui::ColorEdit4("Color", (float*)&g_Cfg.color, ImGuiColorEditFlags_NoInputs);
            
            ImGui::Checkbox("Outline", &g_Cfg.outline);
            if (g_Cfg.outline) {
                ImGui::ColorEdit4("Outline Color", (float*)&g_Cfg.outline_color, ImGuiColorEditFlags_NoInputs);
            }

            ImGui::Separator();
            ImGui::Text("Press RIGHT SHIFT to toggle menu");
            ImGui::End();
        }

        ImGui::Render();
        g_pContext->OMSetRenderTargets(1, &g_pRenderTarget, nullptr);
        float clearColor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        g_pContext->ClearRenderTargetView(g_pRenderTarget, clearColor);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
        g_pSwapChain->Present(0, 0);

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    std::thread loop(UpdateLoop);
    loop.detach();
    while (g_Running) std::this_thread::sleep_for(std::chrono::milliseconds(100));
    return 0;
}
