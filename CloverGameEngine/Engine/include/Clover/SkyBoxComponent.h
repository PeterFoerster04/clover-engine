#pragma once
#include "EngineResourceLibrary.h"
#include "glad.h"
#include "stb_image.h"
#include "TransformComponent.h"

class BaseShader;

class SkyBoxComponent :public TransformComponent
{

	using Super = TransformComponent;

    GLuint textureID;
    unsigned int skyboxVAO, skyboxVBO;

    std::shared_ptr<BaseShader> skyBoxShader;
    std::vector<std::string> SkyBoxImageFaces;
public:

	SkyBoxComponent()
	{
        SkyBoxImageFaces = EngineResourceLibrary::DefaultSkyboxImages;

        glGenVertexArrays(1, &skyboxVAO);
        glGenBuffers(1, &skyboxVBO);
        glBindVertexArray(skyboxVAO);
        glBindBuffer(GL_ARRAY_BUFFER, skyboxVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(SkyboxVertices), &SkyboxVertices, GL_STATIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

        glGenTextures(1, &textureID);
        glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);

        int width, height, nrChannels;
        for (GLuint i = 0; i < SkyBoxImageFaces.size(); i++) {
            stbi_set_flip_vertically_on_load(false);
            unsigned char* data = stbi_load(SkyBoxImageFaces[i].c_str(), &width, &height, &nrChannels, 4);
           
        	FlipImageHorizontally(data, width, height, nrChannels); 
            
            if (data) {
                glTexImage2D(
                    GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
                    0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data
                );
                stbi_image_free(data);
            }
            else {
                ENGINE_LOG(std::string("Cubemap texture failed to load at path: " + SkyBoxImageFaces[i]), LogCategory::GameComponent, LogType::Error);
                stbi_image_free(data);
            }
        }
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
	}

    void FlipImageHorizontally(unsigned char* data, int width, int height, int channels)
    {
        for (int y = 0; y < height; ++y)
        {
            for (int x = 0; x < width / 2; ++x)
            {
                for (int c = 0; c < channels; ++c)
                {
                    std::swap(
                        data[(y * width + x) * channels + c],
                        data[(y * width + (width - 1 - x)) * channels + c]
                    );
                }
            }
        }
    }
    std::string GetClassName() const override { return "SkyBoxComponent"; }

    void SetSkyBoxImage(const std::vector<std::string>& skyBoxImageFaces)
	{
		
	}
	int Init() override;
	void Start() override;
	void Tick(float DeltaTime) override;
	int DeInit() override;

	void Render(const glm::mat4& view, const glm::mat4& projection);


    //default box for sky
    float SkyboxVertices[108] = {
        // Triangle 1
         1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        // Triangle 2
        -1.0f,  1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,

        // Triangle 3
        -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
        // Triangle 4
        -1.0f, -1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f, -1.0f,

        // Triangle 5
         1.0f,  1.0f, -1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f, -1.0f,  1.0f,
    	// Triangle 6
    	 1.0f, -1.0f,  1.0f,
    	 1.0f, -1.0f, -1.0f,
    	 1.0f,  1.0f, -1.0f,

    	// Triangle 7
         1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,
        // Triangle 8
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,

        // Triangle 9
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        // Triangle 10
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,

        // Triangle 11
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,
        // Triangle 12
        -1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f
    };

};

