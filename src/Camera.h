#ifndef CAMERA_H
#define CAMERA_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <GLFW/glfw3.h>

// Modos de cámara disponibles (tecla C para alternar)
enum CameraMode {
    CAMERA_ORBITAL = 0, // Cámara orbital alrededor de un punto objetivo
    CAMERA_FREE    = 1, // Cámara libre tipo FPS (WASD + ratón)
    CAMERA_BOAT    = 2  // Cámara subjetiva montada en el puente del barco
};

class Camera {
public:
    Camera();

    // Cambia al siguiente modo de cámara (sincronizando posición al entrar en Libre)
    void cycleMode(const glm::mat4& boatMatrix);
    CameraMode getMode() const { return mode; }
    const char* getModeName() const;

    // Restablece la cámara al modo Orbital inicial
    void reset();

    // Actualización por frame (para movimiento fluido WASD en modo libre)
    void update(GLFWwindow* window, float deltaTime);

    // Callbacks de ratón
    void onMouseMove(GLFWwindow* window, double xpos, double ypos, int width, int height);
    void onMouseButton(int button, int action, double xpos, double ypos);
    void onScroll(double yoffset);

    // Obtención de matrices y vectores para renderizado
    glm::mat4 getViewMatrix(const glm::mat4& boatMatrix) const;
    glm::vec3 getEye(const glm::mat4& boatMatrix) const;
    float getFovy() const { return fovy; }

private:
    CameraMode mode;

    // Parámetros comunes
    float fovy;

    // Parámetros modo Orbital
    float orbitAlphaX;
    float orbitAlphaY;
    float orbitDistance;
    glm::vec3 orbitTarget;

    // Parámetros modo Libre (FPS)
    glm::vec3 freePos;
    float freeYaw;
    float freePitch;

    // Control de arrastre de ratón
    bool dragging;
    double lastX;
    double lastY;
};

#endif /* CAMERA_H */
