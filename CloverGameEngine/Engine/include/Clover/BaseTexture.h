#pragma once
#include "glad.h"
#include "stb_image.h"
#include <iostream>

#include "AssetLibrary.h"
#include "AssetManager.h"
#include "BaseResource.h"
#include "EngineMacros.h"


class BaseTexture : public BaseResource
{

	unsigned int TextureID = 0;
	int Width = 0, Height = 0, NrChannels = 0;
public:

	

	BaseTexture(std::string TexPath,bool isEngineAsset = false) :BaseResource(isEngineAsset)
	{
		//glipping before loading
		stbi_set_flip_vertically_on_load(true);
		glGenTextures(1, &TextureID);
		glBindTexture(GL_TEXTURE_2D, TextureID);
		// set the texture wrapping/filtering options (on the currently bound texture object)
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		// load and generate the texture

		unsigned char* data = stbi_load(TexPath.c_str(), &Width, &Height, &NrChannels,  STBI_rgb_alpha);
		if (data) {
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, Width, Height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
			glGenerateMipmap(GL_TEXTURE_2D);
		}
		else {
			
			ENGINE_LOG("Failed to load texture", LogCategory::Texture, LogType::Error);
		}

		stbi_image_free(data);
		CreateVirtualPath(TexPath);
		std::vector<std::string> paths;
		paths.push_back(VirtualPath);
		//AssetManager::RegisterNewAsset(paths, AssetType::Texture, GetThis<BaseTexture>(),isEngineAsset);
	}

	unsigned int GetTextureID() const{ return TextureID; }


	void Bind() const
	{
		glBindTexture(GL_TEXTURE_2D, TextureID);
	
	}
	void SetActiveTexture() const
	{
		glActiveTexture(GL_TEXTURE0);
	}
};

