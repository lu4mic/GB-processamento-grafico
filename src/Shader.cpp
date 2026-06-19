#include "Shader.hpp"

#include "GLApi.hpp"

#include <fstream>
#include <glm/gtc/type_ptr.hpp>
#include <sstream>
#include <vector>

/** Le um arquivo de texto inteiro; usado para carregar os shaders do disco. */
static bool readTextFile(const std::string& path, std::string& out)
{
    std::ifstream file(path);
    if (!file) {
        return false;
    }
    std::ostringstream ss;
    ss << file.rdbuf();
    out = ss.str();
    return true;
}

/** Compila um shader individual e devolve o log de erro se a GPU rejeitar o codigo. */
static unsigned int compileShader(unsigned int type, const std::string& source, std::string& error)
{
    unsigned int shader = glapi.CreateShader(type);
    const char* src = source.c_str();
    glapi.ShaderSource(shader, 1, &src, nullptr);
    glapi.CompileShader(shader);

    int ok = 0;
    glapi.GetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        int len = 0;
        glapi.GetShaderiv(shader, GL_INFO_LOG_LENGTH, &len);
        std::vector<char> log(static_cast<size_t>(len) + 1);
        glapi.GetShaderInfoLog(shader, len, nullptr, log.data());
        error = log.data();
        glapi.DeleteShader(shader);
        return 0;
    }
    return shader;
}

/** Libera o programa de shader criado no OpenGL. */
Shader::~Shader()
{
    if (program_ != 0) {
        glapi.DeleteProgram(program_);
    }
}

/** Carrega vertex/fragment shader, compila os dois e linka em um unico programa. */
bool Shader::loadFromFiles(const std::string& vertexPath, const std::string& fragmentPath, std::string& error)
{
    std::string vertexSrc;
    std::string fragmentSrc;
    if (!readTextFile(vertexPath, vertexSrc)) {
        error = "Nao foi possivel ler o vertex shader: " + vertexPath;
        return false;
    }
    if (!readTextFile(fragmentPath, fragmentSrc)) {
        error = "Nao foi possivel ler o fragment shader: " + fragmentPath;
        return false;
    }

    unsigned int vertex = compileShader(GL_VERTEX_SHADER, vertexSrc, error);
    if (vertex == 0) {
        return false;
    }
    unsigned int fragment = compileShader(GL_FRAGMENT_SHADER, fragmentSrc, error);
    if (fragment == 0) {
        glapi.DeleteShader(vertex);
        return false;
    }

    program_ = glapi.CreateProgram();
    glapi.AttachShader(program_, vertex);
    glapi.AttachShader(program_, fragment);
    glapi.LinkProgram(program_);

    glapi.DeleteShader(vertex);
    glapi.DeleteShader(fragment);

    int ok = 0;
    glapi.GetProgramiv(program_, GL_LINK_STATUS, &ok);
    if (!ok) {
        int len = 0;
        glapi.GetProgramiv(program_, GL_INFO_LOG_LENGTH, &len);
        std::vector<char> log(static_cast<size_t>(len) + 1);
        glapi.GetProgramInfoLog(program_, len, nullptr, log.data());
        error = log.data();
        return false;
    }
    return true;
}

/** Ativa este shader antes de enviar uniforms e desenhar quads. */
void Shader::use() const
{
    glapi.UseProgram(program_);
}

/** Envia a matriz ortografica que converte pixels para coordenadas da tela OpenGL. */
void Shader::setMat4(const char* name, const glm::mat4& value) const
{
    int location = glapi.GetUniformLocation(program_, name);
    glapi.UniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));
}

/** Envia inteiros simples, como o indice da textura usada pelo sampler. */
void Shader::setInt(const char* name, int value) const
{
    int location = glapi.GetUniformLocation(program_, name);
    glapi.Uniform1i(location, value);
}

/** Localiza atributos do shader para conectar vertices com posicao e UV. */
int Shader::attrib(const char* name) const
{
    return glapi.GetAttribLocation(program_, name);
}
