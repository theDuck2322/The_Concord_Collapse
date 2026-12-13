#include "Model.h"
#include <glm/gtc/type_ptr.hpp>
#include <stb_image.h>
#include <iostream>
#include <Helpers.h>
#include <assimp/postprocess.h>

static bool EndsWith(const std::string &value, const std::string &ending)
{
    if (ending.size() > value.size())
        return false;
    return std::equal(ending.rbegin(), ending.rend(), value.rbegin());
}

namespace Az
{

    unsigned int TextureFromFile(const char *path, bool &usesTransparency)
    {
        usesTransparency = false;

        int width, height, channels;
        stbi_set_flip_vertically_on_load(true);
        unsigned char *data = stbi_load(path, &width, &height, &channels, 0);

        if (!data)
        {
#ifdef AZ_DEBUG
            std::cout << "Failed to load texture: " << path << std::endl;

#endif
            return 0;
        }

        GLenum format = GL_RGB;
        if (channels == 4)
        {
            format = GL_RGBA;
            for (int i = 0; i < width * height; ++i)
            {
                if (data[i * 4 + 3] < 255)
                {
                    usesTransparency = true;
                    break;
                }
            }
        }

        unsigned int id;
        glGenTextures(1, &id);
        glBindTexture(GL_TEXTURE_2D, id);

        glTexImage2D(GL_TEXTURE_2D, 0, format,
                     width, height, 0,
                     format, GL_UNSIGNED_BYTE, data);

        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
        return id;
    }

    unsigned int TextureFromEmbedded(const aiTexture *tex, bool &usesTransparency)
    {
        usesTransparency = false;
        stbi_set_flip_vertically_on_load(true); // Flip image vertically if needed

        int width, height, channels;
        unsigned char *data = stbi_load_from_memory(
            reinterpret_cast<const unsigned char *>(tex->pcData),
            tex->mWidth,
            &width, &height, &channels, 0);

        if (!data)
        {
#ifdef AZ_DEBUG
            std::cout << "Failed to load embedded texture" << std::endl;
#endif
            return 0;
        }

        GLenum format = GL_RGB;
        if (channels == 4)
        {
            format = GL_RGBA;
            for (int i = 0; i < width * height; ++i)
            {
                if (data[i * 4 + 3] < 255)
                {
                    usesTransparency = true;
                    break;
                }
            }
        }

        unsigned int id;
        glGenTextures(1, &id);
        glBindTexture(GL_TEXTURE_2D, id);

        glTexImage2D(GL_TEXTURE_2D, 0, format,
                     width, height, 0,
                     format, GL_UNSIGNED_BYTE, data);

        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
        return id;
    }

    Model::Model(const std::string &path)
    {
        Load(path);
    }

    void Model::Draw(Shader &shader, const glm::mat4 &overrideModel) const
    {
        for (const auto &mesh : m_Meshes)
            mesh.Draw(shader, overrideModel);
    }

    std::vector<Mesh> &Model::GetMeshes()
    {
        return m_Meshes;
    }
    const std::vector<Mesh> &Model::GetMeshes() const
    {
        return m_Meshes;
    }

    void Model::Load(const std::string &path)
    {
        if (!EndsWith(path, ".gltf") && !EndsWith(path, ".glb"))
        {
#ifdef AZ_DEBUG
            std::cout << "Check for extension name" << std::endl;
#endif
            throw std::runtime_error("Only glTF / GLB models supported");
        }

        m_Scene = m_Importer.ReadFile(
            path,
            aiProcess_Triangulate |
                aiProcess_CalcTangentSpace |
                aiProcess_JoinIdenticalVertices |
                aiProcess_ValidateDataStructure);

        if (!m_Scene || !m_Scene->mRootNode)
        {
#ifdef AZ_DEBUG
            std::cout << "Path may be incorrect" << std::endl;
#endif
            throw std::runtime_error(m_Importer.GetErrorString());
        }
        m_Meshes.clear();
        m_ProcessNode(m_Scene->mRootNode, glm::mat4(1.0f));
    }

    void Model::LoadFromMemory(const std::vector<char> &data)
    {
        m_Scene = m_Importer.ReadFileFromMemory(
            data.data(), data.size(),
            aiProcess_Triangulate |
                aiProcess_CalcTangentSpace |
                aiProcess_JoinIdenticalVertices |
                aiProcess_ValidateDataStructure,
            "glb");

        if (!m_Scene || !m_Scene->mRootNode)
        {
#ifdef AZ_DEBUG
            std::cout << "Failed to load model from memory" << std::endl;
#endif
            throw std::runtime_error(m_Importer.GetErrorString());
        }

        m_Meshes.clear();
        m_ProcessNode(m_Scene->mRootNode, glm::mat4(1.0f));
    }

    void Model::m_ProcessNode(aiNode *node, const glm::mat4 &parent)
    {
        glm::mat4 local = Convert_aiMat4(node->mTransformation);
        glm::mat4 global = parent * local;

        for (unsigned int i = 0; i < node->mNumMeshes; i++)
        {
            aiMesh *mesh = m_Scene->mMeshes[node->mMeshes[i]];
            m_Meshes.push_back(m_ProcessMesh(mesh, node, global));
        }

        for (unsigned int i = 0; i < node->mNumChildren; i++)
            m_ProcessNode(node->mChildren[i], global);
    }

    Mesh Model::m_ProcessMesh(aiMesh *mesh, aiNode *node, const glm::mat4 &transform)
    {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
        std::vector<sTexture> textures;

        // --- vertices ---
        for (unsigned int i = 0; i < mesh->mNumVertices; i++)
        {
            Vertex v{};
            v.Position = {mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z};

            if (mesh->HasNormals())
                v.Normal = {mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z};

            if (mesh->mTextureCoords[0])
                v.TexCoords = {mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y};

            vertices.push_back(v);
        }

        // --- indices ---
        for (unsigned int i = 0; i < mesh->mNumFaces; i++)
            for (unsigned int j = 0; j < mesh->mFaces[i].mNumIndices; j++)
                indices.push_back(mesh->mFaces[i].mIndices[j]);

        // --- material / textures ---

        bool hasTransparency = false;
        glm::vec4 diffuseColor(1.0f, 1.0f, 1.0f, 1.0f); // Default to white with full alpha
        bool hasDiffuseColor = false;
        bool hasTexture = false;

        if (mesh->mMaterialIndex >= 0)
        {
            aiMaterial *mat = m_Scene->mMaterials[mesh->mMaterialIndex];

            // Try loading diffuse textures
            auto diffuseTex = m_LoadTextures(mat, aiTextureType_DIFFUSE, "texture_diffuse");
            if (!diffuseTex.empty())
            {
                textures.insert(textures.end(), diffuseTex.begin(), diffuseTex.end());
                hasTexture = true;

                // Check for transparency
                for (auto &t : diffuseTex)
                    if (t.hasAlpha)
                        hasTransparency = true;
            }

            aiColor4D color4(1.0f, 1.0f, 1.0f, 1.0f);
            if (mat->Get(AI_MATKEY_COLOR_DIFFUSE, color4) == AI_SUCCESS)
            {
                diffuseColor = glm::vec4(color4.r, color4.g, color4.b, color4.a);
                hasDiffuseColor = true;

                // Check if color has transparency
                if (color4.a < 1.0f)
                {
                    hasTransparency = true;
                }
            }
            // Fallback to aiColor3D for compatibility
            else
            {
                aiColor3D color3(1.0f, 1.0f, 1.0f);
                if (mat->Get(AI_MATKEY_COLOR_DIFFUSE, color3) == AI_SUCCESS)
                {
                    diffuseColor = glm::vec4(color3.r, color3.g, color3.b, 1.0f);
                    hasDiffuseColor = true;
                }
            }

            // Check for base color factor in glTF (PBR materials)
            // glTF uses _BaseColorFactor which is stored in AI_MATKEY_BASE_COLOR
            aiColor4D baseColor(1.0f, 1.0f, 1.0f, 1.0f);
            if (mat->Get(AI_MATKEY_BASE_COLOR, baseColor) == AI_SUCCESS)
            {
                diffuseColor = glm::vec4(baseColor.r, baseColor.g, baseColor.b, baseColor.a);
                hasDiffuseColor = true;

                if (baseColor.a < 1.0f)
                {
                    hasTransparency = true;
                }
            }
        }

        // --- create mesh ---
        Mesh result(vertices, indices, textures, hasTransparency, diffuseColor, hasDiffuseColor);
        result.SetLocalMatrix(transform);
        result.SetPivot(glm::vec3(transform[3])); // translation column
        result.SetNodeName(node->mName.C_Str());

        glm::vec3 meshPos = glm::vec3(transform[3]);
        std::cout << result.GetNodeName() + " " << meshPos.x << " " << meshPos.y << " " << meshPos.z << std::endl;

        // --- read metadata from node if present ---

        if (result.GetNodeName().compare(0, 6, "transp") == 0)
        {
            result.SetHasTransparency(true);
        }

#ifdef AZ_DEBUG
        std::cout << result.GetNodeName() << std::endl;
#endif
        if (node->mMetaData)
        {
            std::cout << node->mMetaData->mNumProperties << std::endl;
            for (unsigned int i = 0; i < node->mMetaData->mNumProperties; ++i)
            {
                const aiString &key = node->mMetaData->mKeys[i];
                const aiMetadataEntry &entry = node->mMetaData->mValues[i];

                if (entry.mType == AI_AISTRING)
                {
                    const aiString &value = *static_cast<aiString *>(entry.mData);

                    std::cout << "META [" << key.C_Str()
                              << "] = " << value.C_Str() << std::endl;
#

                    // Example usage
                    // if (std::string(key.C_Str()) == "game.transparent" && std::string(value.C_Str()) == "true")
                    // {
                    //      result.SetHasTransparency(true);
                    // }
                }
                else if (entry.mType == AI_INT32)
                {
                    int v = *static_cast<int *>(entry.mData);
                    // handle ints if needed
                }
                else if (entry.mType == AI_FLOAT)
                {
                    float v = *static_cast<float *>(entry.mData);
                }
            }
        }

        return result;
    }

    std::vector<sTexture> Model::m_LoadTextures(
        aiMaterial *mat,
        aiTextureType type,
        const std::string &name)
    {
        std::vector<sTexture> textures;

        for (unsigned int i = 0; i < mat->GetTextureCount(type); ++i)
        {
            aiString str;
            mat->GetTexture(type, i, &str);
            std::string path = str.C_Str();

            // 1. Check cache
            bool found = false;
            for (const auto &loaded : m_LoadedTextures)
            {
                if (loaded.path == path)
                {
                    textures.push_back(loaded);
                    found = true;
                    break;
                }
            }

            if (found)
                continue;

            // 2. Load new texture
            sTexture tex{};
            bool alpha = false;

            if (!path.empty() && path[0] == '*')
            {
                const aiTexture *embedded = m_Scene->GetEmbeddedTexture(path.c_str());
                if (!embedded)
                    continue;

                tex.id = TextureFromEmbedded(embedded, alpha);
            }
            else
            {
                tex.id = TextureFromFile(path.c_str(), alpha);
            }

            tex.type = name;
            tex.path = path;
            tex.hasAlpha = alpha;

            textures.push_back(tex);
            m_LoadedTextures.push_back(tex);
        }

        return textures;
    }
}
