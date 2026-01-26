#include "Shader.h"

#define compile_shader(shader_id, shader_type, shader_code) do {\
	shader_id = glCreateShader(shader_type);\
	glShaderSource(shader_id, 1, &shader_code, NULL);\
	glCompileShader(shader_id);\
	glGetShaderiv(shader_id, GL_COMPILE_STATUS, &success);\
} while (0)

#define check_error(object, error_type) do {\
	if (!success) {\
		glGetShaderInfoLog(object, 512, NULL, infoLog);\
		std::cout << "ERROR::SHADER::" << name << "::"<< error_type <<"\n" << infoLog << std::endl;\
	}\
} while (0)

Shader::Shader(const char* name, const char* vertexPath, const char* fragmentPath): name(name) {
	std::ifstream vShaderFile, fShaderFile;
	std::string vertexCode, fragmentCode;
	const char *vShaderCode, *fShaderCode;
	unsigned int vertex, fragment;
	int success;
	char infoLog[512];

	vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	try {
		vShaderFile.open(vertexPath);
		fShaderFile.open(fragmentPath);
		std::stringstream vShaderStream, fShaderStream;
		vShaderStream << vShaderFile.rdbuf();
		fShaderStream << fShaderFile.rdbuf();
		vShaderFile.close();
		fShaderFile.close();
		vertexCode = vShaderStream.str();
		fragmentCode = fShaderStream.str();
	} catch (std::ifstream::failure& e) {
		std::cout << "ERROR::SHADER::" << name << "::FILE_NOT_SUCCESFULLY_READ" << std::endl;
	}
	vShaderCode = vertexCode.c_str();
	fShaderCode = fragmentCode.c_str();

	compile_shader(vertex, GL_VERTEX_SHADER, vShaderCode);
	check_error(vertex, "VERTEX::COMPILATION_FAILED");

	compile_shader(fragment, GL_FRAGMENT_SHADER, fShaderCode);
	check_error(fragment, "FRAGMENT::COMPILATION_FAILED");

	ID = glCreateProgram();
	glAttachShader(ID, vertex);
	glAttachShader(ID, fragment);
	glLinkProgram(ID);
	glGetProgramiv(ID, GL_LINK_STATUS, &success);
	check_error(ID, "PROGRAM::LINKING_FAILED");

	glDeleteShader(vertex);
	glDeleteShader(fragment);
}

void Shader::use() {
	glUseProgram(ID);
}

void Shader::setBool(const std::string& name, bool value) const {
	glUniform1i(glGetUniformLocation(ID, name.c_str()), (int)value);
}

void Shader::setInt(const std::string& name, int value) const {
	glUniform1i(glGetUniformLocation(ID, name.c_str()), value);
}

void Shader::setFloat(const std::string& name, float value) const {
	glUniform1f(glGetUniformLocation(ID, name.c_str()), value);
}

void Shader::setMat4(const std::string& name, const glm::mat4& mat) const {
	glUniformMatrix4fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE, &mat[0][0]);
}

void Shader::setVec3(const std::string& name, const glm::vec3& value) const
{
	glUniform3fv(glGetUniformLocation(ID, name.c_str()), 1, &value[0]);
}
