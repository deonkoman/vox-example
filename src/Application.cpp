#include "Application.h"

#include <algorithm>
#include <cstdint>
#include <iomanip>

#include "ShaderProgram.h"
#include "Graphics.h"
#include "Blending.h"
#include "Camera.h"
#include "Mesh.h"
#include "Texture.h"
#include "MeshInstance.h"
#include "Vertex.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>
#include <iostream>
#include "AssetManager.h"
#include <glm/gtc/type_ptr.hpp>
#include "imgui_stdlib.h"
#include "ImGuizmo.h"

Application::~Application()
{
    delete camera;

    for (auto& mesh_inst : mesh_instances)
    {
        delete mesh_inst;
    }
}

int Application::Run()
{
    InitWindow();
    InitImGui();

    asset_manager = std::make_unique<AssetManager>();

    LoadBaseAssets();

    camera = new Camera();
    camera->SetPosition({ 256.0f, 128.0f, 256.0f });

    
    
    voxel_world.Init(128, 4, 2, 4, 0, -128);
    voxel_world.SetUserPointer(this);
    
    // mesh initialisation
    voxel_meshes.reserve(voxel_world.GetChunkCount());
    for (int i = 0; i < voxel_world.GetChunkCount(); i++)
    {
        Mesh* mesh_chunk = new Mesh();
        voxel_meshes.push_back(mesh_chunk);
        mesh_instances.push_back(new MeshInstance(mesh_chunk));
    }

    voxel_world.AddBox({ 0.0f, 0.0f, 0.0f }, { 512.0f, 64.0f, 512.0f }, 256, 256);
    voxel_world.AddBox({ 256.0f, 0.0f, 256.0f }, { 320.0f, 128.0f, 512.0f }, 256, 0);
    voxel_world.AddSphere({ 128.0f, 64.0f, 0.0f }, 32.0f, 256, 0);

    voxel_world.SetChunkUpdateEvent([](Vox::Chunk<Vox::Voxel>* this_chunk, int x, int y, int z)
    {
        // not necessary given we can just use a capture, but doing this ensures a pure function friendly way of setting up callbacks
        Application* app = reinterpret_cast<Application*>(this_chunk->GetOwner()->GetUserPointer());

        auto world = this_chunk->GetOwner();
        auto chunk_size = this_chunk->GetChunkSizeCubed();

        glm::vec3 mesh_offset{ (float)(x * chunk_size), (float)(y * chunk_size), (float)(z * chunk_size) };
        Vox::Mesh* chunk_mesh_data = this_chunk->GenerateMesh(mesh_offset);

        app->voxel_meshes.at(Vox::Math::Index3DIn1DArray(x, y, z, world->GetChunkCountX(), world->GetChunkCountY()))->RegenBuffers(chunk_mesh_data->positions, chunk_mesh_data->index_list);

        delete chunk_mesh_data;
    });

    glClearColor(0.06f, 0.06f, 0.2f, 1.f);

    glEnable(GL_MULTISAMPLE);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glPointSize(20);

    while (!glfwWindowShouldClose(window))
    {
        float current_time = glfwGetTime();
        dt = current_time - prev_time;
        prev_time = current_time;

        glfwPollEvents();

        mouse_pos_pre = mouse_pos;

        if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_2))
        {
            glfwGetCursorPos(window, &mouse_pos.x, &mouse_pos.y);
            mouse_vel = { 0.0f, 0.0f };
            if (mouse_pos != mouse_drag_start_pos)
				mouse_vel = mouse_pos - mouse_pos_pre;
        }
        else
        {
            mouse_vel = { 0.0f, 0.0f };
        }

        UpdateImGui();
        Update(dt);

        voxel_world.PollEvents();

        Draw();
        DrawImGui();

        glfwSwapBuffers(window);

        if (glfwGetKey(window, GLFW_KEY_ESCAPE))
            break;
    }

    Close();

    return 1;
}

void Application::Update(float dt)
{
    float cam_speed = 30.0f;

    camera->transform.rotation.y += -mouse_vel.x * 0.05;
    camera->transform.rotation.x += -mouse_vel.y * 0.05;

    glm::ivec3 move_vec {
        glfwGetKey(window, GLFW_KEY_D) - glfwGetKey(window, GLFW_KEY_A),
        glfwGetKey(window, GLFW_KEY_E) - glfwGetKey(window, GLFW_KEY_Q),
        glfwGetKey(window, GLFW_KEY_W) - glfwGetKey(window, GLFW_KEY_S)
    };

    camera->transform.position += camera->GetForwardVector() * dt * cam_speed * (float)move_vec.z;
    camera->transform.position += camera->GetRightVector() * dt * cam_speed * (float)move_vec.x;
    camera->transform.position.y += dt * cam_speed * (float)move_vec.y;

    ImGui::Begin("gah");

    int threshold = voxel_world.GetThreshold();
    ImGui::SliderInt("Threshold", &threshold, INT8_MIN, INT8_MAX);
    if (threshold != voxel_world.GetThreshold())
    {
        voxel_world.SetThreshold((int8_t)threshold);
    }

    //if (ImGui::Button("Regenerate Mesh"))
    //{
    //    auto& chunk = voxel_world.GetChunkAtChunkCoordinate(0, 0, 0);
    //    Vox::Mesh* chunk_mesh_data = chunk.GenerateMesh(0.0f);
    //    chunk_test_mesh->RegenBuffers(chunk_mesh_data->positions, chunk_mesh_data->index_list);
    //    delete chunk_mesh_data;
    //}

    ImGuizmo::SetRect(0, 0, window_width, window_height);
    ImGuizmo::Enable(true);
    
    glm::mat4 identity(1);

    ImGuizmo::Manipulate(glm::value_ptr(camera->GetViewMatrix()), glm::value_ptr(camera->GetPerspectiveMatrix()), ImGuizmo::TRANSLATE, ImGuizmo::WORLD, glm::value_ptr(identity));

    ImGui::End();
}

void Application::Draw()
{
    glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);

    glfwGetWindowSize(window, &window_width, &window_height);

    camera->SetAspectRatioFromResolution((float)window_width, (float)window_height);
    auto vp_matrix = camera->GetVPMatrix();
    //auto v_matrix = camera->GetViewMatrix();
    //auto p_matrix = camera->GetPerspectiveMatrix();

    EnableVertex();

    //auto skybox_shader_program = asset_manager->GetShader("skybox");
    //skybox_shader_program->Use();

    //skybox->Draw(skybox_shader_program, p_matrix * glm::mat4(glm::mat3(v_matrix)));
    
    auto phong_shader_program = asset_manager->GetShader("phong");
    phong_shader_program->Use();

    phong_shader_program->SetFloatUniform("aspect", camera->aspect);
    phong_shader_program->SetVec3Uniform("cam_pos", camera->GetPosition());

    for (auto mesh_inst : mesh_instances)
    {
        mesh_inst->Draw(phong_shader_program, vp_matrix);
    }

    glUseProgram(0);
}

void Application::Close()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();
}

int Application::InitWindow()
{
    if (!glfwInit())
        return -1;

    glfwWindowHint(GLFW_SAMPLES, 4);
    window = glfwCreateWindow(1280, 720, "OpenGL slop", nullptr, nullptr);
    glfwSetWindowUserPointer(window, this);

    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGL())
    {
        glfwTerminate();
        return -1;
    }

    glfwSetFramebufferSizeCallback(window, FramebufferSizeCallback);

    auto mouse_lambda = [](GLFWwindow* window, int button, int action, int mods)
        {
            Application* app = reinterpret_cast<Application*>(glfwGetWindowUserPointer(window));

            // should never happen but always better to be safe
            if (app == nullptr)
                return;

            if (button == GLFW_MOUSE_BUTTON_2)
            {
                if (action == GLFW_PRESS)
                {
                    glfwGetCursorPos(window, &app->mouse_drag_start_pos.x, &app->mouse_drag_start_pos.y);
                    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
                }
                if (action == GLFW_RELEASE)
                {
                    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
                    glfwSetCursorPos(window, (double)app->window_width / 2.0, (double)app->window_height / 2.0);
                }
            }
        };

    glfwSetMouseButtonCallback(window, mouse_lambda);

    return 1;
}

void Application::LoadBaseAssets()
{
    if (asset_manager == nullptr) return;

    asset_manager->LoadShader("phong", "simple_v", "simple_f");
    asset_manager->LoadShader("skybox", "skybox_v", "skybox_f");
    asset_manager->LoadShader("billboard", "billboard_v", "billboard_f");
}

void Application::InitImGui()
{
    // GL 3.0 + GLSL 130
    const char* glsl_version = "#version 130";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

    float main_scale = ImGui_ImplGlfw_GetContentScaleForMonitor(glfwGetPrimaryMonitor()); // Valid on GLFW 3.3+ only
    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

    // Setup Dear ImGui style
    ImGui::StyleColorsDark();
    //ImGui::StyleColorsLight();

    // Setup scaling
    ImGuiStyle& style = ImGui::GetStyle();
    style.ScaleAllSizes(main_scale);
    style.FontScaleDpi = main_scale;

    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);
}

void Application::UpdateImGui()
{
    //if (glfwGetWindowAttrib(window, GLFW_ICONIFIED) != 0)
    //{
    //    ImGui_ImplGlfw_Sleep(10);
    //    continue;
    //}

    // Start the Dear ImGui frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    ImGuizmo::BeginFrame();
}

void Application::DrawImGui()
{
    ImGui::Render();
    int display_w, display_h;
    glfwGetFramebufferSize(window, &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void FramebufferSizeCallback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}
