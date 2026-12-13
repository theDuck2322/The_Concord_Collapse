#pragma once

#include <string>
#include <vector>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <Model/Mesh.h>

namespace Az
{
    unsigned int TextureFromFile(const char *path, bool &usesTransparency);
    unsigned int TextureFromEmbedded(const aiTexture *tex, bool &usesTransparency);

    class Model
    {
    public:
        Model() = default;
        Model(const std::string &path);
        void Load(const std::string &path);
        // only glb files are allowed
        void LoadFromMemory(const std::vector<char> &data);

        // because of how gltf has a model matrix for each mesh (local position or stuff like that)
        // static objects needs to have use their own model matrix (already loaded) and
        // dynamic models like players, objects etc, needs to override their model
        // thats because in the Mesh::Draw(Shader &shader, const glm::mat4 *overrideModel = nullptr)
        // the model matrix is already overwritten via: "use your own or the override model?"
        // SO do not try to use Shader::setuniform(model) because its useles if u plan to use this
        // Draw function :))
        // UPDATE HERE AFTER I UNDERSTOOD SOMETHING
        // technically u need an ovveride matrix if u plan to use it to manipulate a specific node
        // thus moving a mesh from the whole model separately
        // i dont like this but i like it more than using unity to make my game
        void Draw(Shader &shader, const glm::mat4 &overrideModel = glm::mat4(1.0f)) const;

        std::vector<Mesh> &GetMeshes();
        const std::vector<Mesh> &GetMeshes() const;

    private:
        void m_ProcessNode(aiNode *node, const glm::mat4 &parent);
        Mesh m_ProcessMesh(aiMesh *mesh, aiNode *node, const glm::mat4 &transform);
        std::vector<sTexture> m_LoadTextures(aiMaterial *mat, aiTextureType type, const std::string &name);

    private:
        Assimp::Importer m_Importer;
        const aiScene *m_Scene = nullptr;

        std::vector<sTexture> m_LoadedTextures;
        std::vector<Mesh> m_Meshes;
    };
}
