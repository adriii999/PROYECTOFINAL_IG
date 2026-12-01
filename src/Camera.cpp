#include "Camera.h"
#include <algorithm>

Camera::Camera() {
    mode = CAMERA_ORBITAL;
    reset();
}

void Camera::reset() {
    mode = CAMERA_ORBITAL;
    fovy = 40.0f;

    orbitAlphaX = 35.0f;
    orbitAlphaY = 22.0f;
    orbitDistance = 17.0f;
    orbitTarget = glm::vec3(0.0f, 1.2f, 0.0f);

    freePos = glm::vec3(0.0f, 4.5f, 14.0f);
    freeYaw = -90.0f;
    freePitch = -12.0f;

    dragging = false;
    lastX = 0.0;
    lastY = 0.0;
}

void Camera::cycleMode(const glm::mat4& boatMatrix) {
    glm::vec3 prevEye = getEye(boatMatrix);
    glm::vec3 prevTarget(0.0f, 1.2f, 0.0f);
    if (mode == CAMERA_ORBITAL) {
        prevTarget = orbitTarget;
    } else if (mode == CAMERA_BOAT) {
        prevTarget = glm::vec3(boatMatrix * glm::vec4(0.0f, 0.95f, 5.0f, 1.0f));
    }

    mode = static_cast<CameraMode>((static_cast<int>(mode) + 1) % 3);
    dragging = false;

    if (mode == CAMERA_FREE) {
        // Sincronizamos la cámara libre con la vista actual para no dar saltos
        freePos = prevEye;
        glm::vec3 dir = glm::normalize(prevTarget - prevEye);
        freePitch = std::clamp(glm::degrees(std::asin(dir.y)), -85.0f, 85.0f);
        freeYaw   = glm::degrees(std::atan2(dir.z, dir.x));
    }
}

const char* Camera::getModeName() const {
    switch (mode) {
        case CAMERA_ORBITAL: return "Orbital";
        case CAMERA_FREE:    return "Libre (WASD + Raton)";
        case CAMERA_BOAT:    return "Subjetiva (Barco)";
        default:             return "Desconocido";
    }
}

void Camera::update(GLFWwindow* window, float deltaTime) {
    if (mode != CAMERA_FREE) return;

    float speed = 6.0f * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
        speed *= 2.0f;
    }

    glm::vec3 front;
    front.x = cos(glm::radians(freeYaw)) * cos(glm::radians(freePitch));
    front.y = sin(glm::radians(freePitch));
    front.z = sin(glm::radians(freeYaw)) * cos(glm::radians(freePitch));
    front = glm::normalize(front);

    glm::vec3 right = glm::normalize(glm::cross(front, glm::vec3(0.0f, 1.0f, 0.0f)));
    glm::vec3 up(0.0f, 1.0f, 0.0f);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) freePos += front * speed;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) freePos -= front * speed;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) freePos -= right * speed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) freePos += right * speed;
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) freePos += up * speed;
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) freePos -= up * speed;
}

void Camera::onMouseButton(int button, int action, double xpos, double ypos) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        if (action == GLFW_PRESS) {
            dragging = true;
            lastX = xpos;
            lastY = ypos;
        } else if (action == GLFW_RELEASE) {
            dragging = false;
        }
    }
}

void Camera::onMouseMove(GLFWwindow* window, double xpos, double ypos, int /*width*/, int /*height*/) {
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_RELEASE) {
        dragging = false;
        return;
    }
    if (!dragging) {
        dragging = true;
        lastX = xpos;
        lastY = ypos;
        return;
    }

    double dx = xpos - lastX;
    double dy = ypos - lastY;
    lastX = xpos;
    lastY = ypos;

    if (mode == CAMERA_ORBITAL) {
        orbitAlphaX -= static_cast<float>(dx) * 0.35f;
        orbitAlphaY += static_cast<float>(dy) * 0.35f;
        orbitAlphaY = std::clamp(orbitAlphaY, -85.0f, 85.0f);
    } else if (mode == CAMERA_FREE) {
        freeYaw   += static_cast<float>(dx) * 0.25f;
        freePitch -= static_cast<float>(dy) * 0.25f;
        freePitch = std::clamp(freePitch, -85.0f, 85.0f);
    }
}

void Camera::onScroll(double yoffset) {
    if (mode == CAMERA_ORBITAL) {
        orbitDistance -= static_cast<float>(yoffset) * 1.0f;
        orbitDistance = std::clamp(orbitDistance, 4.0f, 35.0f);
    } else {
        if (yoffset > 0) fovy = std::max(15.0f, fovy - 3.0f);
        if (yoffset < 0) fovy = std::min(80.0f, fovy + 3.0f);
    }
}

glm::vec3 Camera::getEye(const glm::mat4& boatMatrix) const {
    if (mode == CAMERA_ORBITAL) {
        float x = orbitDistance * cos(glm::radians(orbitAlphaY)) * sin(glm::radians(orbitAlphaX));
        float y = orbitDistance * sin(glm::radians(orbitAlphaY));
        float z = orbitDistance * cos(glm::radians(orbitAlphaY)) * cos(glm::radians(orbitAlphaX));
        return orbitTarget + glm::vec3(x, y, z);
    }
    if (mode == CAMERA_FREE) {
        return freePos;
    }
    // CAMERA_BOAT: punto de vista en el puente del barco mirando hacia proa (+Z local)
    return glm::vec3(boatMatrix * glm::vec4(0.0f, 1.35f, 0.25f, 1.0f));
}

glm::mat4 Camera::getViewMatrix(const glm::mat4& boatMatrix) const {
    glm::vec3 eye = getEye(boatMatrix);
    glm::vec3 up(0.0f, 1.0f, 0.0f);

    if (mode == CAMERA_ORBITAL) {
        return glm::lookAt(eye, orbitTarget, up);
    }
    if (mode == CAMERA_FREE) {
        glm::vec3 front;
        front.x = cos(glm::radians(freeYaw)) * cos(glm::radians(freePitch));
        front.y = sin(glm::radians(freePitch));
        front.z = sin(glm::radians(freeYaw)) * cos(glm::radians(freePitch));
        return glm::lookAt(eye, eye + glm::normalize(front), up);
    }
    // CAMERA_BOAT
    glm::vec3 target = glm::vec3(boatMatrix * glm::vec4(0.0f, 0.95f, 5.0f, 1.0f));
    return glm::lookAt(eye, target, up);
}
