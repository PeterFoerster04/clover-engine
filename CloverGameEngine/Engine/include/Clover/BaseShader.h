#pragma once

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>

#include "glad.h"
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "AssetLibrary.h"
#include "AssetManager.h"
#include "BaseResource.h"
#include "EngineMacros.h"

class BaseShader :public BaseResource
{
public:

   

    unsigned int ID;

    std::string NameOfShader;

    //shader constructor takes frag and vertex path as parameter, geometry path optional
    BaseShader(const char* vertexPath, const char* fragmentPath, const char* geometryPath = nullptr, bool isEngineAsset = false) :BaseResource(isEngineAsset)
    {
        std::string vertexCode, fragmentCode, geometryCode;
        std::ifstream vShaderFile, fShaderFile, gShaderFile;
        vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
        fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
        gShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);

        try
        {
            vShaderFile.open(vertexPath);
            fShaderFile.open(fragmentPath);
            std::stringstream vShaderStream, fShaderStream;
            vShaderStream << vShaderFile.rdbuf();
            fShaderStream << fShaderFile.rdbuf();
            vShaderFile.close();
            fShaderFile.close();
            vertexCode = vShaderStream.str();
            fragmentCode = fShaderStream.str();

            if (geometryPath)
            {
                gShaderFile.open(geometryPath);
                std::stringstream gShaderStream;
                gShaderStream << gShaderFile.rdbuf();
                gShaderFile.close();
                geometryCode = gShaderStream.str();
            }
        }
        catch (std::ifstream::failure& e)
        {
            std::string error = "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: ";
            error += e.what();
            ENGINE_LOG(error, LogCategory::Shader, LogType::Error);
        }

        const char* vShaderCode = vertexCode.c_str();
        const char* fShaderCode = fragmentCode.c_str();

        unsigned int vertex, fragment, geometry;
        vertex = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertex, 1, &vShaderCode, NULL);
        glCompileShader(vertex);
        checkCompileErrors(vertex, "VERTEX");

        fragment = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragment, 1, &fShaderCode, NULL);
        glCompileShader(fragment);
        checkCompileErrors(fragment, "FRAGMENT");

        if (geometryPath)
        {
            const char* gShaderCode = geometryCode.c_str();
            geometry = glCreateShader(GL_GEOMETRY_SHADER);
            glShaderSource(geometry, 1, &gShaderCode, NULL);
            glCompileShader(geometry);
            checkCompileErrors(geometry, "GEOMETRY");
        }

        ID = glCreateProgram();
        glAttachShader(ID, vertex);
        glAttachShader(ID, fragment);
        if (geometryPath)
            glAttachShader(ID, geometry);
        glLinkProgram(ID);
        checkCompileErrors(ID, "PROGRAM");

        glDeleteShader(vertex);
        glDeleteShader(fragment);
        if (geometryPath)
            glDeleteShader(geometry);



       // AssetManager::RegisterNewAsset(CreateVirtualShaderPaths(vertexPath, fragmentPath, geometryPath), AssetType::Shader, GetThis<BaseShader>(),isEngineAsset);


    }
    //differentiating the shaders to be an engine asset or project asset
    std::vector <std::string> CreateVirtualShaderPaths(const char* vertexPath, const char* fragmentPath, const char* geometryPath = nullptr)
    {
        std::vector<std::string> paths;

        std::string virtualVertexPath;
        std::string virtualFragPath;
        std::string virtualGeomPath;


        if(IsEngineAsset)
        {
            virtualVertexPath = std::string(EnginePathPrefix + vertexPath);
            virtualFragPath   = std::string(EnginePathPrefix + fragmentPath);
            virtualGeomPath   = std::string(EnginePathPrefix + geometryPath);

        }
        else
        {
            virtualVertexPath = std::string(ProjectPathPrefix + vertexPath);
            virtualFragPath = std::string(ProjectPathPrefix + fragmentPath);
            virtualGeomPath = std::string(ProjectPathPrefix + geometryPath);
        }

        paths.push_back(virtualVertexPath);
        paths.push_back(virtualFragPath);
        paths.push_back(virtualGeomPath);
        return paths;

    }

    
    //shader activation
    void use()
    {
        
        if (ID == 0) {
            std::cout << "Invalid shader program!\n";
            return;
        }

        // Validate before using
        //std::cout << "Validating shader program before use...\n";
       // ValidateShaderProgram(ID, NameOfShader);

        // Check current OpenGL state
        GLint currentProgram;
        glGetIntegerv(GL_CURRENT_PROGRAM, &currentProgram);
        //std::cout << "Current program before use: " << currentProgram << "\n";
       // std::cout << "Attempting to use program: " << ID << "\n";

        // Clear any existing errors
        while (glGetError() != GL_NO_ERROR) {
            // Clear error queue
        }

        //use the program
        glUseProgram(ID);

        GLenum error = glGetError();
        if (error != GL_NO_ERROR) {
            std::cout << "Error using shader program " << ID << ": " << error << "\n";

            std::string e = "Error using shader program ";
            e += std::to_string(ID);
            e += std::to_string(error);
            ENGINE_LOG(e, LogCategory::Shader, LogType::Error);

            //error context
            switch (error) {
            case GL_INVALID_VALUE:
                ENGINE_LOG("  GL_INVALID_VALUE: program is not a value generated by OpenGL", LogCategory::Shader, LogType::Error);
                break;
            case GL_INVALID_OPERATION:
                ENGINE_LOG("  GL_INVALID_OPERATION: program is not a program object, or program could not be made part of current state", LogCategory::Shader, LogType::Error);
                break;
            default:
                ENGINE_LOG("   Unknown error code", LogCategory::Shader, LogType::Error);
                break;
            }

            // get more info about the program
            if (glIsProgram(ID)) {
                ENGINE_LOG("   Program ID is valid according to glIsProgram", LogCategory::Shader, LogType::Success);
            }
            else {
                ENGINE_LOG("  Program ID is NOT valid according to glIsProgram", LogCategory::Shader, LogType::Success);
            }

            return;
        }
        else {
            //std::cout << "Shader program " << ID << " used successfully\n";
        }

        // verify if its actually current
        glGetIntegerv(GL_CURRENT_PROGRAM, &currentProgram);
        if (currentProgram == ID) {
            //std::cout << "Program is now current: " << currentProgram << "\n";
        }
        else {
           
            std::string e = "ERROR: Program is not current! Expected: ";
            e += std::to_string(ID);
            e += ", Got: ";
            e += std::to_string(currentProgram);
            ENGINE_LOG(e, LogCategory::Shader, LogType::Error);
        }
    }
    // utility uniform functions

    void setBool(const std::string& name, bool value) const
    {
        glUniform1i(glGetUniformLocation(ID, name.c_str()), (int)value);
    }

    void setInt(const std::string& name, int value) const
    {
        glUniform1i(glGetUniformLocation(ID, name.c_str()), value);
    }
   
    void setFloat(const std::string& name, float value) const
    {
        glUniform1f(glGetUniformLocation(ID, name.c_str()), value);
    }
    void setVec2(const std::string& name, const glm::vec2& value) const
    {
        glUniform2fv(glGetUniformLocation(ID, name.c_str()), 1, &value[0]);
    }
    void setVec2(const std::string& name, float x, float y) const
    {
        glUniform2f(glGetUniformLocation(ID, name.c_str()), x, y);
    }

    void setVec3(const std::string& name, const glm::vec3& value) const
    {
        glUniform3fv(glGetUniformLocation(ID, name.c_str()), 1, &value[0]);
    }
    void setVec3(const std::string& name, float x, float y, float z) const
    {
        glUniform3f(glGetUniformLocation(ID, name.c_str()), x, y, z);
    }

    void setVec4(const std::string& name, const glm::vec4& value) const
    {
        glUniform4fv(glGetUniformLocation(ID, name.c_str()), 1, &value[0]);
    }
    void setVec4(const std::string& name, float x, float y, float z, float w) const
    {
        glUniform4f(glGetUniformLocation(ID, name.c_str()), x, y, z, w);
    }

    void setMat2(const std::string& name, const glm::mat2& mat) const
    {
        glUniformMatrix2fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE, &mat[0][0]);
    }

    void setMat3(const std::string& name, const glm::mat3& mat) const
    {
        glUniformMatrix3fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE, &mat[0][0]);
    }

    void setMat4(const std::string& name, const glm::mat4& mat) const
    {
        glUniformMatrix4fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE, &mat[0][0]);
    }

    void setMat4Array(const std::string& name, const std::vector<glm::mat4>& matrices) const
	{

        GLint location = glGetUniformLocation(ID, name.c_str());
        if (location == -1) {
           
            ENGINE_LOG(std::string("Uniform '" + name + "' not found!"),LogCategory::Shader,LogType::Error);
            return;
        }

        glUniformMatrix4fv(location, static_cast<GLsizei>(matrices.size()), GL_FALSE, glm::value_ptr(matrices[0]));
    }

    void setIntArray(const std::string& name, const std::vector<int>& values) const
    {
        GLint location = glGetUniformLocation(ID, name.c_str());
        if (location == -1) {
            ENGINE_LOG(std::string("Uniform '" + name + "' not found!"), LogCategory::Shader, LogType::Error);
            return;
        }
        glUniform1iv(location, static_cast<GLsizei>(values.size()), values.data());
    }

private:
    // utility function for checking shader compilation and linking errors.

    void checkCompileErrors(unsigned int shader, std::string type)
    {
        int success;
        char infoLog[1024];
        if (type != "PROGRAM")
        {
            glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
            if (!success)
            {
                glGetShaderInfoLog(shader, 1024, NULL, infoLog);
                ENGINE_LOG(std::string("ERROR::SHADER_COMPILATION_ERROR of type: " + type + "\n" + infoLog + "\n -- --------------------------------------------------- -- "),LogCategory::Shader,LogType::Error);
                
            }
        }
        else
        {
            glGetProgramiv(shader, GL_LINK_STATUS, &success);
            if (!success)
            {
                glGetProgramInfoLog(shader, 1024, NULL, infoLog);
                ENGINE_LOG(std::string("ERROR::PROGRAM_LINKING_ERROR of type: " + type + "\n" + infoLog + "\n -- --------------------------------------------------- -- "), LogCategory::Shader, LogType::Error);
               
            }
        }
    }
    void ValidateShaderProgram(GLuint programID, const std::string& shaderName) {
        if (programID == 0) {
           
            ENGINE_LOG(std::string("[" + shaderName + "] Invalid program ID (0)"), LogCategory::Shader, LogType::Error);
            return;
        }

        // check program
        if (!glIsProgram(programID)) {
            std::cout << "[" << shaderName << "] ID " << programID << " is not a valid program object\n";
            ENGINE_LOG(std::string("[" + shaderName + "] ID " + std::to_string(programID) + " is not a valid program object"), LogCategory::Shader, LogType::Error);
            return;
        }

        // link status
        GLint isLinked;
        glGetProgramiv(programID, GL_LINK_STATUS, &isLinked);
        if(isLinked)
        {
            ENGINE_LOG(std::string("[" + shaderName + "] Link status: SUCCESS"),LogCategory::Shader,LogType::Success);
        }
        else
        {
            ENGINE_LOG(std::string("[" + shaderName + "] Link status: FAILED"), LogCategory::Shader, LogType::Error);
            // get link error log
            GLint logLength;
            glGetProgramiv(programID, GL_INFO_LOG_LENGTH, &logLength);
            if (logLength > 0) {
                std::vector<GLchar> log(logLength);
                glGetProgramInfoLog(programID, logLength, nullptr, log.data());

                ENGINE_LOG(std::string("[" + shaderName + "] Link error log:\n" + log.data()), LogCategory::Shader, LogType::Error);
            }
            return;
        }


        //validation status
        glValidateProgram(programID);
        GLint isValid;
        glGetProgramiv(programID, GL_VALIDATE_STATUS, &isValid);
       


        if(isValid)
        {
            ENGINE_LOG(std::string("[" + shaderName + "] Validation status: VALID"),LogCategory::Shader,LogType::Success);
        }
        else
        {
            ENGINE_LOG(std::string("[" + shaderName + "] Validation status: INVALID"), LogCategory::Shader, LogType::Error);
            // validation log
            GLint logLength;
            glGetProgramiv(programID, GL_INFO_LOG_LENGTH, &logLength);
            if (logLength > 0) {
                std::vector<GLchar> log(logLength);
                glGetProgramInfoLog(programID, logLength, nullptr, log.data());

                ENGINE_LOG(std::string("[" + shaderName + "] Validation error log:\n" + log.data()), LogCategory::Shader, LogType::Error);
            }
        }

        // check attached shaders
        GLint numShaders;
        glGetProgramiv(programID, GL_ATTACHED_SHADERS, &numShaders);
        ENGINE_LOG(std::string("[" + shaderName + "] Number of attached shaders: " + std::to_string(numShaders)), LogCategory::Shader, LogType::Log);

        if (numShaders > 0) {
            std::vector<GLuint> shaders(numShaders);
            glGetAttachedShaders(programID, numShaders, nullptr, shaders.data());

            for (int i = 0; i < numShaders; ++i) {
                GLint shaderType;
                glGetShaderiv(shaders[i], GL_SHADER_TYPE, &shaderType);

                std::string typeStr;
                switch (shaderType) {
                case GL_VERTEX_SHADER: typeStr = "VERTEX"; break;
                case GL_FRAGMENT_SHADER: typeStr = "FRAGMENT"; break;
                case GL_GEOMETRY_SHADER: typeStr = "GEOMETRY"; break;
                default: typeStr = "UNKNOWN"; break;
                }

                GLint compileStatus;
                glGetShaderiv(shaders[i], GL_COMPILE_STATUS, &compileStatus);
         

                if(compileStatus)
                {
                    ENGINE_LOG(std::string("  Shader " + std::to_string(i) + ": " + typeStr + " (compiled: YES"),LogCategory::Shader,LogType::Success);
                }
                else{
                    ENGINE_LOG(std::string("  Shader " + std::to_string(i) + ": " + typeStr + " (compiled: NO"), LogCategory::Shader, LogType::Error);
                    GLint logLength;
                    glGetShaderiv(shaders[i], GL_INFO_LOG_LENGTH, &logLength);
                    if (logLength > 0) {
                        std::vector<GLchar> log(logLength);
                        glGetShaderInfoLog(shaders[i], logLength, nullptr, log.data());
                        std::cout << "    Compilation error: " << log.data() << "\n";
                        ENGINE_LOG(std::string("    Compilation error: ") + log.data(), LogCategory::Shader, LogType::Error);
                        
                    }
                }
            }
        }

        // check some important uniforms existance 
       //std::vector<std::string> expectedUniforms = {
       //    "shadowMatrices[0]", "lightPos", "farPlane", "model"
       //};
       //
       //for (const auto& uniformName : expectedUniforms) {
       //    GLint location = glGetUniformLocation(programID, uniformName.c_str());
       //    std::cout << "[" << shaderName << "] Uniform '" << uniformName << "' location: " << location << "\n";
       //}


        ENGINE_LOG(std::string("[" + shaderName + "] === End Validation ==="),LogCategory::Shader,LogType::Success);
    }
};

