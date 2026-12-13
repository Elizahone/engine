#pragma once

#include "../core/core.hpp"
#include <glm/glm.hpp>
#include <glm/ext.hpp>

namespace hazel {

    class HZ_API OrthographicCamera {
    public:

        OrthographicCamera() {}
        OrthographicCamera(float left, float right, float bottom, float top)
            : m_projection(glm::ortho(left, right, bottom, top)),
              m_position({ 0, 0, 0 }), m_rotation(0)
        {
            recalculateView();
        }

        void setPosition(const glm::vec3& position) { m_position = position; recalculateView(); }
        glm::vec3 getPosition() const { return m_position; }


        void setRotation(float rotation) { m_rotation = rotation; recalculateView(); }
        float getRotation() const { return m_rotation; }

        void setProjection(float left, float right, float bottom, float top) {
            m_projection = glm::ortho(left, right, bottom, top);
            m_view_projection = m_projection * m_view;
        }

        const glm::mat4& getProjection() const { return m_projection; }
        const glm::mat4& getView() const { return m_view; }
        const glm::mat4& getViewProjection() const { return m_view_projection; }
    private:
        void recalculateView() {
            glm::mat4 transform = glm::mat4(1.0);
            transform = glm::rotate(transform, glm::radians(m_rotation), glm::vec3(0, 0, 1.0));
            transform = glm::translate(transform, m_position);
            m_view = glm::inverse(transform);
            m_view_projection = m_projection * m_view;
        }
    private:
        glm::mat4 m_projection;
        glm::mat4 m_view;
        glm::mat4 m_view_projection;
        glm::vec3 m_position;
        float m_rotation;
    };


}
