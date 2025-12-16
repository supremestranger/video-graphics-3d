#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <glm/glm.hpp> // Example of using GLM
#define TINYOBJLOADER_IMPLEMENTATION // Add this to exactly 1 C++ file
#include "tiny_obj_loader.h"
#include "mesh.hpp"

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

gfx::Mesh* loadModel(std::string filepath) {
    std::string warn, err;

    tinyobj::ObjReader reader;

    if (!reader.ParseFromFile(filepath))
    {
        if (!reader.Error().empty()) return nullptr;
    }

    auto& attrib = reader.GetAttrib();
    auto& shapes = reader.GetShapes();

    std::vector<float> positions;
    std::vector<float> normals;
    std::vector<unsigned int> indices;

    size_t index_offset = 0;

    for (const auto& shape : shapes)
    {
        for (size_t f = 0; f < shape.mesh.num_face_vertices.size(); f++)
        {
            size_t fv = shape.mesh.num_face_vertices[f];

            for (size_t v = 0; v < fv; v++)
            {
                tinyobj::index_t idx = shape.mesh.indices[index_offset + v];

                positions.push_back(attrib.vertices[3 * idx.vertex_index + 0]);
                positions.push_back(attrib.vertices[3 * idx.vertex_index + 1]);
                positions.push_back(attrib.vertices[3 * idx.vertex_index + 2]);

                if (idx.normal_index >= 0)
                {
                    normals.push_back(attrib.normals[3 * idx.normal_index + 0]);
                    normals.push_back(attrib.normals[3 * idx.normal_index + 1]);
                    normals.push_back(attrib.normals[3 * idx.normal_index + 2]);
                }
                else
                {
                    normals.push_back(0.0f);
                    normals.push_back(0.0f);
                    normals.push_back(1.0f);
                }

                indices.push_back(static_cast<unsigned int>(index_offset + v));
            }
            index_offset += fv;
        }
    }

    return new gfx::Mesh(positions, normals, indices);
}

GLFWwindow* initGlfw() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Modern OpenGL C++23", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return nullptr;
    }
    std::cout << "GLFW initialized: " << window << std::endl;
    return window;
}

glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 5.0f);
glm::vec3 modelPos = glm::vec3(0.0f, 0.0f, 0.0f);
glm::vec3 mainLight = glm::vec3(2.0f, 2.0f, 2.0f);
glm::vec3 mainLightColor = glm::vec3(1.0f, 1.0f, 0.8f);
float FOV = 60;

int main() {
    // Check if GLM is working
    glm::vec4 testVec(1.0f, 0.0f, 0.0f, 1.0f);
    std::cout << "GLM initialized: " << testVec.x << std::endl;
    tinyobj::ObjReaderConfig reader_config;


    GLFWwindow* window = initGlfw();
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        glfwTerminate();
        return -1;
    }

    std::cout << "OpenGL " << glGetString(GL_VERSION) << std::endl;

    gfx::Shader shader(vertexShaderSource, fragmentShaderSource);

    gfx::Mesh* mesh = loadModel("E:/UnityProjects/gfx/model.obj");
    if (mesh == nullptr) {
        std::cerr << "Error loading model" << std::endl;
        return -1;
    }

    glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);

    while (!glfwWindowShouldClose(window)) {
        processInput(window);

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        glFrontFace(GL_CCW);

        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, modelPos);
        model = glm::rotate(model, (float)glfwGetTime() * 0.5f, glm::vec3(0.0f, 1.0f, 0.0f));

        glm::mat4 view = glm::lookAt(cameraPos, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        glm::mat4 projection = glm::perspective(glm::radians(FOV), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);

        shader.Use();
        shader.SetMat4("model", model);
        shader.SetMat4("view", view);
        shader.SetMat4("projection", projection);
        shader.SetVec3("lightPos", mainLight);
        shader.SetVec3("lightColor", mainLightColor);
        shader.SetVec3("viewPos", cameraPos);

        if (mesh) mesh->Draw();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}