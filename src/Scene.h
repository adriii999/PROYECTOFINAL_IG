#ifndef SCENE_H
#define SCENE_H

#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Model.h"
#include "Shaders.h"
#include <GLFW/glfw3.h>

// Elemento semitransparente pendiente de ordenar por profundidad (algoritmo del pintor)
struct TransparentDrawItem {
    Model* model;
    Material material;
    glm::mat4 modelMatrix;
    float distanceToEye;
};

class Scene {
public:
    Scene();

    void init();
    void update(GLFWwindow* window, float deltaTime);
    void render(Shaders& shaders, const glm::mat4& P, const glm::mat4& V, const glm::vec3& eye);

    // Acciones discretas por teclado
    void toggleWireframe();
    void togglePause();
    void toggleBoatAutopilot();
    void toggleMoonLight()       { moonOn       = !moonOn; }
    void togglePierLamp()        { pierLampOn   = !pierLampOn; }
    void toggleLighthouseLight() { lighthouseOn = !lighthouseOn; }
    void toggleBoatLight()       { boatLightOn  = !boatLightOn; }

    // Matriz actual del barco (para cámara subjetiva y foco de proa)
    glm::mat4 getBoatMatrix() const;

    // Estado legible para consola / título
    bool isPaused() const { return paused; }
    bool isBoatAutopilot() const { return boatAutopilot; }

private:
    // Modelos primitivos compartidos
    Model cube;
    Model cylinder;
    Model cone;
    Model plane;
    Model sphere;
    Model torus;

    // Modelos externos (.obj)
    Model crateModel;
    Model seagullModel;

    // Luces
    Light lightG;
    Light lightD[1];
    Light lightP[2]; // [0] Farola del muelle (movible), [1] Bombilla del faro
    Light lightF[3]; // [0],[1] Focos rotatorios del faro, [2] Foco de proa del barco

    // Estados de luces e interacción
    bool wireframe;
    bool paused;
    bool boatAutopilot;
    bool moonOn;
    bool pierLampOn;
    bool lighthouseOn;
    bool boatLightOn;

    // Parámetros de animación automática
    float elapsedTime;
    float lighthouseAngle;
    float radarAngle;
    float propellerAngle;

    // Parámetros articulados de la grúa (control manual)
    float craneYaw;
    float craneBoomPitch;
    float craneHookDrop;

    // Parámetros del barco (automático o manual)
    float boatOrbitAngle;
    glm::vec3 boatPos;
    float boatHeading;

    // Posición de la farola del muelle (luz posicional movible)
    glm::vec3 pierLampPos;

    // Cola de transparentes por frame
    std::vector<TransparentDrawItem> transparentQueue;

    // Métodos auxiliares de renderizado
    void setupLights(Shaders& shaders, const glm::mat4& P, const glm::mat4& V);
    void drawOpaque(Shaders& shaders, Model& model, const Material& mat,
                    const glm::mat4& P, const glm::mat4& V, const glm::mat4& M);
    void queueTransparent(Model& model, const Material& mat,
                          const glm::mat4& M, const glm::vec3& eye);
    void renderTransparentQueue(Shaders& shaders, const glm::mat4& P, const glm::mat4& V);

    // Sub-escenas jerárquicas
    void drawIslandAndPier(Shaders& shaders, const glm::mat4& P, const glm::mat4& V);
    void drawLighthouse(Shaders& shaders, const glm::mat4& P, const glm::mat4& V, const glm::vec3& eye);
    void drawCrane(Shaders& shaders, const glm::mat4& P, const glm::mat4& V);
    void drawBoat(Shaders& shaders, const glm::mat4& P, const glm::mat4& V, const glm::vec3& eye);
};

#endif /* SCENE_H */
