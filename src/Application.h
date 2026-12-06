#pragma once

#include <memory>
#include <glm/glm.hpp>
#include <vector>

#include "glm/fwd.hpp"
#include "imgui.h"
#include "ImGuizmo.h"
#include "Lights.h"
#include "AssetManager.h"

#include "Vox/Vox.h"

class Texture;
class Camera;
class Mesh;
class MeshInstance;
class Skybox;
class ShaderProgram;
struct GLFWwindow;

class Application
{
public:
    GLFWwindow* window = nullptr;
    int window_width = 1280;
    int window_height = 720;

    float dt;
    float prev_time = 0.0f;

    bool cursor_enabled = false;

    glm::dvec2 mouse_pos;
	glm::dvec2 mouse_pos_pre;
	glm::dvec2 mouse_drag_start_pos;
	glm::vec2 mouse_vel{ 0.0f, 0.0f };

    Camera* camera = nullptr;

    std::unique_ptr<AssetManager> asset_manager;

    std::vector<MeshInstance*> mesh_instances;
    std::vector<Mesh*> voxel_meshes;

    Vox::Grid<Vox::Voxel> voxel_world;
    //Mesh* chunk_test_mesh = nullptr;

    Application() = default;
    ~Application();
    Application(const Application &) = delete;
    Application(Application &&) = delete;
    Application &operator=(const Application &) = delete;
    Application &operator=(Application &&) = delete;

    int Run();
    void Update(float dt);
    void Draw();
    void Close();
    
    int InitWindow();
    void LoadBaseAssets();

    void InitImGui();
    void UpdateImGui();
    void DrawImGui();
};

void FramebufferSizeCallback(GLFWwindow* window, int width, int height);