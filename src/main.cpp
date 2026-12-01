#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "Shaders.h"
#include "Camera.h"
#include "Scene.h"

// Estado global de la aplicación
Shaders shaders;
Camera  camera;
Scene   scene;

int winWidth  = 1024;
int winHeight = 768;

// Callbacks de GLFW
void funFramebufferSize(GLFWwindow* window, int width, int height);
void funKey            (GLFWwindow* window, int key, int scancode, int action, int mods);
void funScroll         (GLFWwindow* window, double xoffset, double yoffset);
void funCursorPos      (GLFWwindow* window, double xpos, double ypos);
void funMouseButton    (GLFWwindow* window, int button, int action, int mods);

void printControls() {
    std::cout << "=== PROYECTO FINAL IG: FARO, MUELLE Y BARCO ===\n"
              << "  C         : Cambiar modo de camara (Orbital / Libre / Barco)\n"
              << "  R         : Reiniciar camara\n"
              << "  Raton+Arr : Rotar camara (Orbital / Libre)\n"
              << "  Rueda     : Zoom\n"
              << "  W/A/S/D   : Mover camara libre (+ E/Q subir/bajar, Shift rapido)\n"
              << "  1 / 2     : Girar grua\n"
              << "  3 / 4     : Subir / bajar pluma de la grua\n"
              << "  5 / 6     : Subir / bajar gancho de la grua\n"
              << "  B         : Piloto automatico / manual del barco\n"
              << "  Flechas   : Conducir barco (en modo manual)\n"
              << "  I/K/J/L   : Mover farola en XZ (+ U/O subir/bajar)\n"
              << "  7 / 8     : Encender/apagar Luna / Farola\n"
              << "  9 / 0     : Encender/apagar Faro / Foco barco\n"
              << "  P         : Pausar / reanudar animaciones\n"
              << "  M         : Modo alambre / solido\n"
              << "  ESC       : Salir\n"
              << "===============================================\n";
}

int main() {
    if (!glfwInit()) return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    GLFWwindow* window = glfwCreateWindow(winWidth, winHeight, "Proyecto Final IG - Puerto Nocturno", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    glewExperimental = GL_TRUE;
    GLenum err = glewInit();
    if (GLEW_OK != err) {
        std::cerr << "Error GLEW: " << glewGetErrorString(err) << std::endl;
        return -1;
    }
    std::cout << "OpenGL: " << glGetString(GL_VERSION) << std::endl;

    glfwSetFramebufferSizeCallback(window, funFramebufferSize);
    glfwSetKeyCallback            (window, funKey);
    glfwSetScrollCallback         (window, funScroll);
    glfwSetCursorPosCallback      (window, funCursorPos);
    glfwSetMouseButtonCallback    (window, funMouseButton);

    glEnable(GL_DEPTH_TEST);
    shaders.initShaders("resources/shaders/vshader.glsl", "resources/shaders/fshader.glsl");
    scene.init();

    printControls();

    double lastTime = glfwGetTime();
    while (!glfwWindowShouldClose(window)) {
        double now = glfwGetTime();
        float deltaTime = static_cast<float>(now - lastTime);
        lastTime = now;
        if (deltaTime > 0.1f) deltaTime = 0.1f;

        camera.update(window, deltaTime);
        scene.update(window, deltaTime);

        glClearColor(0.02f, 0.03f, 0.07f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shaders.useShaders();

        float aspect = (winHeight > 0) ? static_cast<float>(winWidth) / static_cast<float>(winHeight) : 1.0f;
        glm::mat4 P = glm::perspective(glm::radians(camera.getFovy()), aspect, 0.1f, 80.0f);

        glm::mat4 Mboat = scene.getBoatMatrix();
        glm::mat4 V     = camera.getViewMatrix(Mboat);
        glm::vec3 eye   = camera.getEye(Mboat);
        shaders.setVec3("ueye", eye);

        scene.render(shaders, P, V, eye);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}

void funFramebufferSize(GLFWwindow* /*window*/, int width, int height) {
    glViewport(0, 0, width, height);
    winWidth  = width;
    winHeight = height;
}

void funKey(GLFWwindow* window, int key, int /*scancode*/, int action, int /*mods*/) {
    if (action != GLFW_PRESS) return;

    switch (key) {
        case GLFW_KEY_ESCAPE: glfwSetWindowShouldClose(window, GLFW_TRUE); break;
        case GLFW_KEY_C:
            camera.cycleMode(scene.getBoatMatrix());
            std::cout << "Camara: " << camera.getModeName() << std::endl;
            break;
        case GLFW_KEY_R:
            camera.reset();
            std::cout << "Camara reiniciada (Orbital)" << std::endl;
            break;
        case GLFW_KEY_M:  scene.toggleWireframe(); break;
        case GLFW_KEY_P:  scene.togglePause(); break;
        case GLFW_KEY_B:
            scene.toggleBoatAutopilot();
            std::cout << "Barco: " << (scene.isBoatAutopilot() ? "Piloto automatico" : "Manual (Flechas)") << std::endl;
            break;
        case GLFW_KEY_7: scene.toggleMoonLight(); break;
        case GLFW_KEY_8: scene.togglePierLamp(); break;
        case GLFW_KEY_9: scene.toggleLighthouseLight(); break;
        case GLFW_KEY_0: scene.toggleBoatLight(); break;
        default: break;
    }
}

void funScroll(GLFWwindow* /*window*/, double /*xoffset*/, double yoffset) {
    camera.onScroll(yoffset);
}

void funCursorPos(GLFWwindow* window, double xpos, double ypos) {
    camera.onMouseMove(window, xpos, ypos, winWidth, winHeight);
}

void funMouseButton(GLFWwindow* window, int button, int action, int /*mods*/) {
    double xpos = 0.0, ypos = 0.0;
    glfwGetCursorPos(window, &xpos, &ypos);
    camera.onMouseButton(button, action, xpos, ypos);
}
