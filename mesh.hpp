#include <glad/glad.h>
#include <vector>
#include <memory>
#include <string>
#include "glm/glm.hpp">
#include <glm/gtc/type_ptr.hpp>

const char* vertexShaderSource = R"(
#version 460 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec3 FragPos;
out vec3 Normal;

void main()
{
    FragPos = vec3(model * vec4(aPos, 1.0));
    Normal = mat3(transpose(inverse(model))) * aNormal;
    gl_Position = projection * view * vec4(FragPos, 1.0);
}
)";

const char* fragmentShaderSource = R"(
#version 460 core
in vec3 FragPos;
in vec3 Normal;

uniform vec3 lightPos;
uniform vec3 lightColor;
uniform vec3 viewPos;

out vec4 FragColor;

void main()
{
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor;
    
    vec3 ambient = 0.1 * lightColor;
    vec3 result = ambient + diffuse;
    
    FragColor = vec4(result, 1.0);
}
)";

namespace gfx {
    class Shader {
    public:
        Shader(const char* vertexCode, const char* fragmentCode);
        ~Shader();
        void Use();
        void SetMat4(const std::string& name, const glm::mat4& mat);
        void SetVec3(const std::string& name, const glm::vec3& vec);

    private:
        GLuint ID;
    };

    Shader::Shader(const char* vertexCode, const char* fragmentCode) {
        GLuint vertex = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertex, 1, &vertexCode, nullptr);
        glCompileShader(vertex);

        GLuint fragment = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragment, 1, &fragmentCode, nullptr);
        glCompileShader(fragment);

        ID = glCreateProgram();
        glAttachShader(ID, vertex);
        glAttachShader(ID, fragment);
        glLinkProgram(ID);

        glDeleteShader(vertex);
        glDeleteShader(fragment);
    }

    Shader::~Shader() {
        glDeleteProgram(ID);
    }

    void Shader::Use() {
        glUseProgram(ID);
    }

    void Shader::SetMat4(const std::string& name, const glm::mat4& mat) {
        glUniformMatrix4fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE, glm::value_ptr(mat));
    }

    void Shader::SetVec3(const std::string& name, const glm::vec3& vec) {
        glUniform3fv(glGetUniformLocation(ID, name.c_str()), 1, glm::value_ptr(vec));
    }
    class Mesh
    {
    public:
        Mesh(const std::vector<float>& positions,
            const std::vector<float>& normals,
            const std::vector<unsigned int>& indices);

        ~Mesh();
        void Draw();

    private:
        GLuint VAO;
        std::unique_ptr<GLuint[]> buffers;
        size_t indexCount;
    };

    Mesh::Mesh(const std::vector<float>& positions,
        const std::vector<float>& normals,
        const std::vector<unsigned int>& indices)
        : buffers(std::make_unique<GLuint[]>(3))
        , indexCount(indices.size())
    {
        glCreateVertexArrays(1, &VAO);
        glCreateBuffers(3, buffers.get());

        glNamedBufferStorage(buffers[0], positions.size() * sizeof(float),
            positions.data(), GL_DYNAMIC_STORAGE_BIT);
        glNamedBufferStorage(buffers[1], normals.size() * sizeof(float),
            normals.data(), GL_DYNAMIC_STORAGE_BIT);
        glNamedBufferStorage(buffers[2], indices.size() * sizeof(unsigned int),
            indices.data(), GL_DYNAMIC_STORAGE_BIT);

        glVertexArrayVertexBuffer(VAO, 0, buffers[0], 0, 3 * sizeof(float));
        glVertexArrayVertexBuffer(VAO, 1, buffers[1], 0, 3 * sizeof(float));
        glVertexArrayElementBuffer(VAO, buffers[2]);

        glEnableVertexArrayAttrib(VAO, 0);
        glEnableVertexArrayAttrib(VAO, 1);

        glVertexArrayAttribFormat(VAO, 0, 3, GL_FLOAT, GL_FALSE, 0);
        glVertexArrayAttribFormat(VAO, 1, 3, GL_FLOAT, GL_FALSE, 0);

        glVertexArrayAttribBinding(VAO, 0, 0);
        glVertexArrayAttribBinding(VAO, 1, 1);
    }

    Mesh::~Mesh()
    {
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(3, buffers.get());
    }

    void Mesh::Draw()
    {
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indexCount),
            GL_UNSIGNED_INT, nullptr);
    }
}