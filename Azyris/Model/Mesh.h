#pragma once

#include <glm/glm.hpp>
#include <vector>
#include <string>
#include <graphics/Shader.h>
#include <Utils/Shapes.h>
#include <MeshHelper.h>

namespace Az
{
    /////////////////////
    // make a format name like type + _ + ID + _ + connector or
    // btn_1_d1
    // btn_1_dr
    /////////////////////

    class Mesh
    {
    public:
        Mesh(std::vector<Vertex> v, std::vector<unsigned int> i, std::vector<sTexture> t, bool transparent, const glm::vec4 &diffuse, bool hasDiffuse);

        // Getters
        glm::vec3 GetLocalAABBMin() const;
        glm::vec3 GetLocalAABBMax() const;
        glm::vec3 GetLocalHalfExtents() const;
        OBB GetOBB_Mat4(glm::mat4 *overrideModel = nullptr) const;
        glm::vec3 GetCenter(glm::mat4 *overrideTransform = nullptr) const;

        inline glm::vec3 GetLocalCenter() const { return m_LocalCenter; }
        inline glm::vec3 GetPivot() const { return m_Pivot; }
        inline glm::vec3 GetPivotFromBlender() const { return glm::vec3(m_Pivot.x, m_Pivot.z, m_Pivot.y); }

        inline const std::vector<Vertex> &GetVertices() const { return m_Vertices; }
        inline const std::vector<unsigned int> &GetIndices() const { return m_Indices; }
        inline const std::vector<sTexture> &GetTextures() const { return m_Textures; }

        inline const glm::mat4 &GetLocalMatrix() const { return m_LocalMatrix; }
        inline const std::string &GetNodeName() const { return m_NodeName; }
        inline const glm::vec4 &GetDiffuseColor() const { return m_DiffuseColor; }
        inline const bool HasTrasnparency() const { return m_HasTransparency; }
        inline const bool HasDiffuseColor() const { return m_HasDiffuseColor; }

        // Setters
        inline void SetPivot(const glm::vec3 &pv) { m_Pivot = pv; }
        inline void SetDiffuseColor(const glm::vec4 &color) { m_DiffuseColor = color; }
        inline void SetDiffuseColor(float r, float g, float b, float a = 1.0f) { m_DiffuseColor = glm::vec4(r, g, b, a); }
        inline void SetLocalMatrix(const glm::mat4 &newLocalMatrix) { m_LocalMatrix = newLocalMatrix; }
        inline void SetNodeName(const std::string &name) { m_NodeName = name; }
        inline void SetHasTransparency(bool val) { m_HasTransparency = val; }

        void Draw(Shader &shader, const glm::mat4 &overrideModel = glm::mat4(1.0f)) const;

    private:
        void m_Setup();

    private:
        glm::vec3 m_Center{0.0f};
        glm::vec3 m_LocalCenter{0.0f};
        // WORLD SPACE PIVOT
        glm::vec3 m_Pivot{0.0f};

        std::vector<Vertex> m_Vertices;
        std::vector<unsigned int> m_Indices;
        std::vector<sTexture> m_Textures;

        glm::mat4 m_LocalMatrix = glm::mat4{1.0f};
        std::string m_NodeName;

        glm::vec4 m_DiffuseColor{1.0f};
        bool m_HasTransparency = false;
        bool m_HasDiffuseColor = false;

        unsigned int m_VAO = 0;
        unsigned int m_VBO = 0;
        unsigned int m_EBO = 0;
    };
}
