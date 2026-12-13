#pragma once

#include <glm/glm.hpp>

#define MAX_BONE_INFLUENCE 4

namespace Az
{
    struct Vertex
    {
        glm::vec3 Position{};
        glm::vec3 Normal{};
        glm::vec2 TexCoords{};
        glm::vec3 Tangent{};
        glm::vec3 Bitangent{};

        int BoneIDs[MAX_BONE_INFLUENCE]{};
        float Weights[MAX_BONE_INFLUENCE]{};
    };

    struct sTexture
    {
        unsigned int id;  // OpenGL texture ID
        std::string type; // "texture_diffuse", "texture_normal", etc.
        std::string path; // for deduplication
        bool hasAlpha;
    };
}