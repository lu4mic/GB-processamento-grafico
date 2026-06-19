#pragma once

#include <glm/mat4x4.hpp>
#include <string>

class Shader {
public:
    Shader() = default;
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    /** Le, compila e linka um vertex shader e um fragment shader. */
    bool loadFromFiles(const std::string& vertexPath, const std::string& fragmentPath, std::string& error);
    /** Ativa este programa de shader para os proximos desenhos. */
    void use() const;
    /** Envia uma matriz 4x4 para um uniform do shader. */
    void setMat4(const char* name, const glm::mat4& value) const;
    /** Envia um inteiro para um uniform do shader. */
    void setInt(const char* name, int value) const;
    /** Retorna a posicao de um atributo, como aPos ou aUV. */
    int attrib(const char* name) const;

private:
    unsigned int program_ = 0;
};
