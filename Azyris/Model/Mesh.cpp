#include "Mesh.h"
#include <glad/glad.h>
#include <Utils/Helpers.h>
#include <Utils/DrawCallCounter.h>
namespace Az
{
    Mesh::Mesh(std::vector<Vertex> v,
               std::vector<unsigned int> i,
               std::vector<sTexture> t,
               bool transparent,
               const glm::vec4 &diffuse,
               bool hasDiffuse)
        : m_Vertices(std::move(v)),
          m_Indices(std::move(i)),
          m_Textures(std::move(t)),
          m_HasTransparency(transparent),
          m_DiffuseColor(diffuse),
          m_HasDiffuseColor(hasDiffuse)
    {
        m_Setup();
    }

    glm::vec3 Mesh::GetLocalAABBMin() const
    {
        if (m_Vertices.empty())
            return glm::vec3(0.0f);

        glm::vec3 min = m_Vertices[0].Position;
        for (const auto &v : m_Vertices)
            min = glm::min(min, v.Position);

        return min;
    }

    glm::vec3 Mesh::GetLocalAABBMax() const
    {
        if (m_Vertices.empty())
            return glm::vec3(0.0f);

        glm::vec3 max = m_Vertices[0].Position;
        for (const auto &v : m_Vertices)
            max = glm::max(max, v.Position);

        return max;
    }

    glm::vec3 Mesh::GetLocalHalfExtents() const
    {
        glm::vec3 min = GetLocalAABBMin();
        glm::vec3 max = GetLocalAABBMax();
        return (max - min) * 0.5f;
    }

    OBB Mesh::GetOBB_Mat4(glm::mat4 *overrideModel) const
    {
        glm::vec3 localMin = GetLocalAABBMin();
        glm::vec3 localMax = GetLocalAABBMax();

        glm::vec3 localCenter = (localMin + localMax) * 0.5f;
        glm::vec3 halfExtents = (localMax - localMin) * 0.5f;

        glm::mat4 translation = glm::translate(glm::mat4(1.0f), localCenter);

        glm::mat4 obbTransform = glm::mat4(1.0f);
        if (overrideModel)
        {
            obbTransform = *overrideModel * translation;
        }
        else
        {
            obbTransform = m_LocalMatrix * translation;
        }

        return {obbTransform, halfExtents};
    }

    void Mesh::Draw(Shader &shader, const glm::mat4 &overrideModel) const
    {
        shader.use();

        unsigned int unit = 0;
        for (const auto &tex : m_Textures)
        {
            glActiveTexture(GL_TEXTURE0 + unit);
            glBindTexture(GL_TEXTURE_2D, tex.id);
            shader.setUniform(tex.type, static_cast<int>(unit));
            ++unit;
        }

        shader.setUniform("useDiffuseTexture", !m_Textures.empty());
        shader.setUniform("hasDiffuseColor", m_HasDiffuseColor);
        shader.setUniform("materialDiffuseColor", m_DiffuseColor);

        shader.setUniform("model", overrideModel * m_LocalMatrix);

        glBindVertexArray(m_VAO);

        Az::DrawElements(GL_TRIANGLES,
                         static_cast<GLsizei>(m_Indices.size()),
                         GL_UNSIGNED_INT,
                         nullptr);

        glBindVertexArray(0);

        glActiveTexture(GL_TEXTURE0);
    }

    glm::vec3 Mesh::GetCenter(glm::mat4 *overrideTransform) const
    {
        if (overrideTransform)
        {
            return glm::vec3(*overrideTransform * glm::vec4(m_LocalCenter, 1.0f));
        }
        else
        {
            return glm::vec3(m_LocalMatrix * glm::vec4(m_LocalCenter, 1.0f));
        }
    }

    void Mesh::m_Setup()
    {
        glGenVertexArrays(1, &m_VAO);
        glGenBuffers(1, &m_VBO);
        glGenBuffers(1, &m_EBO);

        glBindVertexArray(m_VAO);

        glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
        glBufferData(GL_ARRAY_BUFFER,
                     m_Vertices.size() * sizeof(Vertex),
                     m_Vertices.data(),
                     GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                     m_Indices.size() * sizeof(unsigned int),
                     m_Indices.data(),
                     GL_STATIC_DRAW);

        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
                              sizeof(Vertex), (void *)0);

        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE,
                              sizeof(Vertex), (void *)offsetof(Vertex, Normal));

        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE,
                              sizeof(Vertex), (void *)offsetof(Vertex, TexCoords));

        for (const auto &v : m_Vertices)
            m_LocalCenter += v.Position;

        if (!m_Vertices.empty())
            m_LocalCenter /= static_cast<float>(m_Vertices.size());

        m_Center = glm::vec3(m_LocalMatrix * glm::vec4(m_LocalCenter, 1.0f));

        glBindVertexArray(0);
    }
}
