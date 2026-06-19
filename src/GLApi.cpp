#include "GLApi.hpp"

GLApi glapi;

/** Carrega uma funcao OpenGL pelo nome e guarda o ponteiro no campo correto. */
template <typename T>
static bool loadProc(T& target, const char* name)
{
    target = reinterpret_cast<T>(glfwGetProcAddress(name));
    return target != nullptr;
}

/** Carrega todas as funcoes OpenGL modernas usadas pelo projeto. */
bool GLApi::load()
{
    bool ok = true;
    ok = loadProc(ActiveTexture, "glActiveTexture") && ok;
    ok = loadProc(AttachShader, "glAttachShader") && ok;
    ok = loadProc(BindBuffer, "glBindBuffer") && ok;
    ok = loadProc(BufferData, "glBufferData") && ok;
    ok = loadProc(CompileShader, "glCompileShader") && ok;
    ok = loadProc(CreateProgram, "glCreateProgram") && ok;
    ok = loadProc(CreateShader, "glCreateShader") && ok;
    ok = loadProc(DeleteBuffers, "glDeleteBuffers") && ok;
    ok = loadProc(DeleteProgram, "glDeleteProgram") && ok;
    ok = loadProc(DeleteShader, "glDeleteShader") && ok;
    ok = loadProc(EnableVertexAttribArray, "glEnableVertexAttribArray") && ok;
    ok = loadProc(GenBuffers, "glGenBuffers") && ok;
    ok = loadProc(GetAttribLocation, "glGetAttribLocation") && ok;
    ok = loadProc(GetProgramInfoLog, "glGetProgramInfoLog") && ok;
    ok = loadProc(GetProgramiv, "glGetProgramiv") && ok;
    ok = loadProc(GetShaderInfoLog, "glGetShaderInfoLog") && ok;
    ok = loadProc(GetShaderiv, "glGetShaderiv") && ok;
    ok = loadProc(GetUniformLocation, "glGetUniformLocation") && ok;
    ok = loadProc(LinkProgram, "glLinkProgram") && ok;
    ok = loadProc(ShaderSource, "glShaderSource") && ok;
    ok = loadProc(Uniform1i, "glUniform1i") && ok;
    ok = loadProc(UniformMatrix4fv, "glUniformMatrix4fv") && ok;
    ok = loadProc(UseProgram, "glUseProgram") && ok;
    ok = loadProc(VertexAttribPointer, "glVertexAttribPointer") && ok;
    return ok;
}
