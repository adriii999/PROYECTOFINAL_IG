#include "Scene.h"
#include "Materials.h"
#include <algorithm>
#include <cmath>

Scene::Scene() {
    wireframe = false;
    paused = false;
    boatAutopilot = true;

    moonOn = true;
    pierLampOn = true;
    lighthouseOn = true;
    boatLightOn = true;

    elapsedTime = 0.0f;
    lighthouseAngle = 0.0f;
    radarAngle = 0.0f;
    propellerAngle = 0.0f;

    craneYaw = -25.0f;
    craneBoomPitch = 35.0f;
    craneHookDrop = 1.1f;

    boatOrbitAngle = 0.3f;
    boatPos = glm::vec3(5.5f, 0.0f, 3.5f);
    boatHeading = 0.0f;

    pierLampPos = glm::vec3(-0.6f, 0.45f, -0.75f);
}

void Scene::init() {
    // Cargamos los modelos primitivos
    cube.initModel("resources/models/cube.obj");
    cylinder.initModel("resources/models/cylinder.obj");
    cone.initModel("resources/models/cone.obj");
    plane.initModel("resources/models/plane.obj");
    sphere.initModel("resources/models/sphere.obj");
    torus.initModel("resources/models/torus.obj");

    // Cargamos los modelos externos (.obj)
    crateModel.initModel("resources/models/crate.obj");
    seagullModel.initModel("resources/models/seagull.obj");

    // Luz ambiental global nocturna
    lightG.ambient = glm::vec3(0.14f, 0.16f, 0.22f);

    // Luz direccional (Luna)
    lightD[0].direction = glm::vec3(-0.6f, -1.0f, -0.4f);
    lightD[0].ambient   = glm::vec3(0.05f, 0.06f, 0.10f);
    lightD[0].diffuse   = glm::vec3(0.28f, 0.34f, 0.48f);
    lightD[0].specular  = glm::vec3(0.30f, 0.35f, 0.48f);

    // Luz posicional 0: Farola del muelle
    lightP[0].ambient  = glm::vec3(0.08f, 0.06f, 0.03f);
    lightP[0].diffuse  = glm::vec3(0.95f, 0.78f, 0.45f);
    lightP[0].specular = glm::vec3(0.85f, 0.75f, 0.50f);
    lightP[0].c0 = 1.0f;
    lightP[0].c1 = 0.14f;
    lightP[0].c2 = 0.07f;

    // Luz posicional 1: Bombilla interior de la linterna del faro
    lightP[1].position = glm::vec3(-4.5f, 5.55f, 0.0f);
    lightP[1].ambient  = glm::vec3(0.08f, 0.07f, 0.04f);
    lightP[1].diffuse  = glm::vec3(1.00f, 0.90f, 0.60f);
    lightP[1].specular = glm::vec3(1.00f, 0.90f, 0.65f);
    lightP[1].c0 = 1.0f;
    lightP[1].c1 = 0.18f;
    lightP[1].c2 = 0.08f;

    // Luces focales 0 y 1: Haces opuestos del faro
    for (int i = 0; i < 2; ++i) {
        lightF[i].position    = glm::vec3(-4.5f, 5.55f, 0.0f);
        lightF[i].ambient     = glm::vec3(0.02f, 0.02f, 0.01f);
        lightF[i].diffuse     = glm::vec3(1.00f, 0.94f, 0.72f);
        lightF[i].specular    = glm::vec3(1.00f, 0.95f, 0.80f);
        lightF[i].innerCutOff = glm::cos(glm::radians(11.0f));
        lightF[i].outerCutOff = glm::cos(glm::radians(20.0f));
        lightF[i].c0 = 1.0f;
        lightF[i].c1 = 0.035f;
        lightF[i].c2 = 0.008f;
    }

    // Luz focal 2: Foco de proa del barco
    lightF[2].ambient     = glm::vec3(0.02f, 0.02f, 0.02f);
    lightF[2].diffuse     = glm::vec3(0.95f, 0.95f, 0.85f);
    lightF[2].specular    = glm::vec3(1.00f, 1.00f, 0.90f);
    lightF[2].innerCutOff = glm::cos(glm::radians(14.0f));
    lightF[2].outerCutOff = glm::cos(glm::radians(24.0f));
    lightF[2].c0 = 1.0f;
    lightF[2].c1 = 0.07f;
    lightF[2].c2 = 0.02f;
}

void Scene::toggleWireframe() { wireframe = !wireframe; }
void Scene::togglePause()     { paused = !paused; }
void Scene::toggleBoatAutopilot() { boatAutopilot = !boatAutopilot; }

void Scene::update(GLFWwindow* window, float deltaTime) {
    // 1. Animaciones automáticas
    if (!paused) {
        elapsedTime     += deltaTime;
        lighthouseAngle += 45.0f * deltaTime;
        radarAngle      += 110.0f * deltaTime;
        propellerAngle  += 540.0f * deltaTime;

        if (lighthouseAngle >= 360.0f) lighthouseAngle -= 360.0f;
        if (radarAngle      >= 360.0f) radarAngle      -= 360.0f;
        if (propellerAngle  >= 360.0f) propellerAngle  -= 360.0f;

        if (boatAutopilot) {
            boatOrbitAngle += 0.38f * deltaTime;
            // Órbita en aguas abiertas a la derecha del muelle (sin tocar faro ni muelle)
            float rx = 2.6f;
            float rz = 5.2f;
            float cx = 6.0f;
            float cz = 0.0f;

            float nextX = cx + rx * std::cos(boatOrbitAngle);
            float nextZ = cz + rz * std::sin(boatOrbitAngle);
            float dx = -rx * std::sin(boatOrbitAngle);
            float dz =  rz * std::cos(boatOrbitAngle);

            boatPos.x = nextX;
            boatPos.z = nextZ;
            boatHeading = glm::degrees(std::atan2(dx, dz));
        }
    }

    // 2. Control manual del barco (Flechas cuando el piloto automático está desactivado)
    if (!boatAutopilot) {
        float turnSpeed = 75.0f * deltaTime;
        float moveSpeed = 3.5f * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_LEFT)  == GLFW_PRESS) boatHeading += turnSpeed;
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) boatHeading -= turnSpeed;

        glm::vec3 forward(std::sin(glm::radians(boatHeading)), 0.0f, std::cos(glm::radians(boatHeading)));
        if (glfwGetKey(window, GLFW_KEY_UP)   == GLFW_PRESS) boatPos += forward * moveSpeed;
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) boatPos -= forward * moveSpeed;

        boatPos.x = std::clamp(boatPos.x, -11.0f, 11.0f);
        boatPos.z = std::clamp(boatPos.z, -11.0f, 11.0f);
    }

    // 3. Control manual de las articulaciones de la grúa (1-6)
    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) craneYaw += 55.0f * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) craneYaw -= 55.0f * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) craneBoomPitch = std::min(68.0f, craneBoomPitch + 35.0f * deltaTime);
    if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS) craneBoomPitch = std::max(12.0f, craneBoomPitch - 35.0f * deltaTime);
    if (glfwGetKey(window, GLFW_KEY_5) == GLFW_PRESS) craneHookDrop  = std::max(0.35f, craneHookDrop - 1.5f * deltaTime);
    if (glfwGetKey(window, GLFW_KEY_6) == GLFW_PRESS) craneHookDrop  = std::min(2.40f, craneHookDrop + 1.5f * deltaTime);

    // 4. Movimiento manual de la farola del muelle / luz posicional (I/K/J/L + U/O altura)
    float lampSpeed = 4.0f * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS) pierLampPos.z -= lampSpeed;
    if (glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS) pierLampPos.z += lampSpeed;
    if (glfwGetKey(window, GLFW_KEY_J) == GLFW_PRESS) pierLampPos.x -= lampSpeed;
    if (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS) pierLampPos.x += lampSpeed;
    if (glfwGetKey(window, GLFW_KEY_U) == GLFW_PRESS) pierLampPos.y += lampSpeed;
    if (glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS) pierLampPos.y -= lampSpeed;
    pierLampPos.x = std::clamp(pierLampPos.x, -8.0f, 8.0f);
    pierLampPos.y = std::clamp(pierLampPos.y, 0.45f, 5.0f);
    pierLampPos.z = std::clamp(pierLampPos.z, -8.0f, 8.0f);
}

glm::mat4 Scene::getBoatMatrix() const {
    float bobY  = 0.05f * std::sin(elapsedTime * 2.2f);
    float rollZ = 2.5f  * std::sin(elapsedTime * 1.7f);
    glm::mat4 M = glm::translate(I, glm::vec3(boatPos.x, bobY, boatPos.z));
    M = glm::rotate(M, glm::radians(boatHeading), glm::vec3(0.0f, 1.0f, 0.0f));
    M = glm::rotate(M, glm::radians(rollZ),       glm::vec3(0.0f, 0.0f, 1.0f));
    return M;
}

void Scene::setupLights(Shaders& shaders, const glm::mat4& P, const glm::mat4& V) {
    shaders.setLight("ulightG", lightG);

    // Direccional (Luna)
    Light d0 = lightD[0];
    if (!moonOn) {
        d0.ambient = d0.diffuse = d0.specular = glm::vec3(0.0f);
    }
    shaders.setLight("ulightD[0]", d0);

    // Posicional 0: Farola del muelle
    lightP[0].position = pierLampPos + glm::vec3(0.0f, 2.15f, 0.0f);
    Light p0 = lightP[0];
    if (!pierLampOn) {
        p0.ambient = p0.diffuse = p0.specular = glm::vec3(0.0f);
    }
    shaders.setLight("ulightP[0]", p0);

    // Posicional 1: Bombilla del faro
    Light p1 = lightP[1];
    if (!lighthouseOn) {
        p1.ambient = p1.diffuse = p1.specular = glm::vec3(0.0f);
    }
    shaders.setLight("ulightP[1]", p1);

    // Focales 0 y 1: Dos haces opuestos del faro
    float rad = glm::radians(lighthouseAngle);
    lightF[0].direction = glm::normalize(glm::vec3( std::cos(rad), -0.18f,  std::sin(rad)));
    lightF[1].direction = glm::normalize(glm::vec3(-std::cos(rad), -0.18f, -std::sin(rad)));
    for (int i = 0; i < 2; ++i) {
        Light f = lightF[i];
        if (!lighthouseOn) {
            f.ambient = f.diffuse = f.specular = glm::vec3(0.0f);
        }
        shaders.setLight("ulightF[" + toString(i) + "]", f);
    }

    // Focal 2: Foco de proa del barco (transformado por M_boat)
    glm::mat4 Mboat = getBoatMatrix();
    lightF[2].position  = glm::vec3(Mboat * glm::vec4(0.0f, 0.58f, 1.38f, 1.0f));
    lightF[2].direction = glm::normalize(glm::vec3(Mboat * glm::vec4(0.0f, -0.18f, 1.0f, 0.0f)));
    Light f2 = lightF[2];
    if (!boatLightOn) {
        f2.ambient = f2.diffuse = f2.specular = glm::vec3(0.0f);
    }
    shaders.setLight("ulightF[2]", f2);

    // Dibujamos la bombilla emisiva de la farola del muelle
    Material lampMat = pierLampOn ? Materials::emissiveWarm() : Materials::darkMetal();
    glm::mat4 Mlamp = glm::translate(I, lightP[0].position) * glm::scale(I, glm::vec3(0.08f));
    drawOpaque(shaders, sphere, lampMat, P, V, Mlamp);
}

void Scene::drawOpaque(Shaders& shaders, Model& model, const Material& mat,
                       const glm::mat4& P, const glm::mat4& V, const glm::mat4& M) {
    shaders.setMat4("uN",   glm::transpose(glm::inverse(M)));
    shaders.setMat4("uM",   M);
    shaders.setMat4("uPVM", P * V * M);
    shaders.setMaterial("umaterial", mat);
    model.renderModel(wireframe ? GL_LINE : GL_FILL);
}

void Scene::queueTransparent(Model& model, const Material& mat,
                             const glm::mat4& M, const glm::vec3& eye) {
    glm::vec3 worldPos = glm::vec3(M[3]);
    float dist = glm::length(eye - worldPos);
    transparentQueue.push_back({&model, mat, M, dist});
}

void Scene::renderTransparentQueue(Shaders& shaders, const glm::mat4& P, const glm::mat4& V) {
    // Ordenamos de mayor a menor distancia a la cámara (algoritmo del pintor)
    std::sort(transparentQueue.begin(), transparentQueue.end(),
              [](const TransparentDrawItem& a, const TransparentDrawItem& b) {
                  return a.distanceToEye > b.distanceToEye;
              });

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    for (const auto& item : transparentQueue) {
        drawOpaque(shaders, *item.model, item.material, P, V, item.modelMatrix);
    }

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void Scene::render(Shaders& shaders, const glm::mat4& P, const glm::mat4& V, const glm::vec3& eye) {
    transparentQueue.clear();

    setupLights(shaders, P, V);

    // 1. Objetos opacos
    drawIslandAndPier(shaders, P, V);
    drawLighthouse(shaders, P, V, eye);
    drawCrane(shaders, P, V);
    drawBoat(shaders, P, V, eye);

    // 2. Plano de agua semitransparente (se encola para el pase ordenado)
    glm::mat4 Mwater = glm::translate(I, glm::vec3(0.0f, 0.0f, 0.0f))
                     * glm::scale(I, glm::vec3(14.0f, 1.0f, 14.0f));
    queueTransparent(plane, Materials::water(), Mwater, eye);

    // 3. Pase de transparencias con solape
    renderTransparentQueue(shaders, P, V);
}

void Scene::drawIslandAndPier(Shaders& shaders, const glm::mat4& P, const glm::mat4& V) {
    Material rock = Materials::rock();
    Material wood = Materials::wood();
    Material metal = Materials::darkMetal();

    // Islote rocoso macizo (esferas achatadas que se extienden bajo el agua)
    glm::mat4 Mrock1 = glm::translate(I, glm::vec3(-4.5f, -0.05f, 0.0f))
                     * glm::scale(I, glm::vec3(1.55f, 0.45f, 1.45f));
    drawOpaque(shaders, sphere, rock, P, V, Mrock1);

    glm::mat4 Mrock2 = glm::translate(I, glm::vec3(-5.8f, -0.25f, 1.3f))
                     * glm::scale(I, glm::vec3(0.85f, 0.35f, 0.80f));
    drawOpaque(shaders, sphere, rock, P, V, Mrock2);

    glm::mat4 Mrock3 = glm::translate(I, glm::vec3(-3.3f, -0.30f, -1.4f))
                     * glm::scale(I, glm::vec3(0.75f, 0.30f, 0.70f));
    drawOpaque(shaders, sphere, rock, P, V, Mrock3);

    // Pasarela inclinada del islote al muelle
    glm::mat4 Mramp = glm::translate(I, glm::vec3(-1.85f, 0.58f, 0.0f))
                    * glm::rotate(I, glm::radians(-14.0f), glm::vec3(0.0f, 0.0f, 1.0f))
                    * glm::scale(I, glm::vec3(0.85f, 0.07f, 0.85f));
    drawOpaque(shaders, cube, wood, P, V, Mramp);

    // Plataforma principal del muelle (x in [-1.1, +2.3], y = 0.45)
    glm::mat4 Mdeck = glm::translate(I, glm::vec3(0.60f, 0.40f, 0.0f))
                    * glm::scale(I, glm::vec3(1.75f, 0.08f, 1.25f));
    drawOpaque(shaders, cube, wood, P, V, Mdeck);

    // Pilotes sumergidos del muelle (visibles bajo el agua semitransparente)
    float pilingX[3] = {-0.9f, 0.6f, 2.1f};
    float pilingZ[2] = {-1.05f, 1.05f};
    for (float px : pilingX) {
        for (float pz : pilingZ) {
            glm::mat4 Mpiling = glm::translate(I, glm::vec3(px, -0.25f, pz))
                              * glm::scale(I, glm::vec3(0.11f, 0.85f, 0.11f));
            drawOpaque(shaders, cylinder, wood, P, V, Mpiling);
        }
    }

    // Poste de la farola (se mueve junto con pierLampPos)
    glm::mat4 Mpost = glm::translate(I, pierLampPos + glm::vec3(0.0f, 1.05f, 0.0f))
                    * glm::scale(I, glm::vec3(0.05f, 1.05f, 0.05f));
    drawOpaque(shaders, cylinder, metal, P, V, Mpost);

    glm::mat4 MpostBase = glm::translate(I, pierLampPos + glm::vec3(0.0f, 0.08f, 0.0f))
                        * glm::scale(I, glm::vec3(0.14f, 0.08f, 0.14f));
    drawOpaque(shaders, cylinder, metal, P, V, MpostBase);

    // Modelos externos: Cajas de carga en el muelle
    glm::mat4 Mcrate1 = glm::translate(I, glm::vec3(-0.25f, 0.71f, 0.75f))
                      * glm::rotate(I, glm::radians(15.0f), glm::vec3(0.0f, 1.0f, 0.0f))
                      * glm::scale(I, glm::vec3(0.46f));
    drawOpaque(shaders, crateModel, wood, P, V, Mcrate1);

    glm::mat4 Mcrate2 = glm::translate(I, glm::vec3(0.28f, 0.68f, 0.80f))
                      * glm::rotate(I, glm::radians(-10.0f), glm::vec3(0.0f, 1.0f, 0.0f))
                      * glm::scale(I, glm::vec3(0.40f));
    drawOpaque(shaders, crateModel, wood, P, V, Mcrate2);

    glm::mat4 Mcrate3 = glm::translate(I, glm::vec3(-0.02f, 1.09f, 0.77f))
                      * glm::rotate(I, glm::radians(32.0f), glm::vec3(0.0f, 1.0f, 0.0f))
                      * glm::scale(I, glm::vec3(0.34f));
    drawOpaque(shaders, crateModel, wood, P, V, Mcrate3);

    // Modelos externos: Gaviotas/palomas (una posada en el muelle y otra volando sobre el faro)
    glm::mat4 MbirdPerched = glm::translate(I, glm::vec3(2.10f, 0.72f, 1.05f))
                           * glm::rotate(I, glm::radians(-135.0f), glm::vec3(0.0f, 1.0f, 0.0f))
                           * glm::scale(I, glm::vec3(0.42f));
    drawOpaque(shaders, seagullModel, Materials::whitePaint(), P, V, MbirdPerched);

    float birdAngle = elapsedTime * 0.55f;
    float birdR = 4.6f;
    float bx = -2.0f + birdR * std::cos(birdAngle);
    float bz =  birdR * std::sin(birdAngle);
    float by =  6.8f + 0.35f * std::sin(elapsedTime * 1.8f);
    float birdYaw = glm::degrees(std::atan2(-std::sin(birdAngle), std::cos(birdAngle)));
    glm::mat4 MbirdFly = glm::translate(I, glm::vec3(bx, by, bz))
                       * glm::rotate(I, glm::radians(birdYaw), glm::vec3(0.0f, 1.0f, 0.0f))
                       * glm::rotate(I, glm::radians(12.0f), glm::vec3(0.0f, 0.0f, 1.0f))
                       * glm::scale(I, glm::vec3(0.55f));
    drawOpaque(shaders, seagullModel, Materials::whitePaint(), P, V, MbirdFly);
}

void Scene::drawLighthouse(Shaders& shaders, const glm::mat4& P, const glm::mat4& V, const glm::vec3& eye) {
    glm::mat4 Mbase = glm::translate(I, glm::vec3(-4.5f, 0.80f, 0.0f));

    // Zócalo macizo del faro (cilindro + tapa sólida para que no se vea hueco)
    glm::mat4 Mplinth = Mbase * glm::translate(I, glm::vec3(0.0f, 0.25f, 0.0f))
                              * glm::scale(I, glm::vec3(1.10f, 0.25f, 1.10f));
    drawOpaque(shaders, cylinder, Materials::darkMetal(), P, V, Mplinth);
    glm::mat4 MplinthCap = Mbase * glm::translate(I, glm::vec3(0.0f, 0.48f, 0.0f))
                                 * glm::scale(I, glm::vec3(0.55f, 0.04f, 0.55f));
    drawOpaque(shaders, sphere, Materials::darkMetal(), P, V, MplinthCap);

    // 4 anillos alternos rojo/blanco
    for (int i = 0; i < 4; ++i) {
        float radius = 0.96f - i * 0.08f;
        float yPos   = 0.90f + i * 0.85f;
        Material stripeMat = (i % 2 == 0) ? Materials::redPaint() : Materials::whitePaint();
        glm::mat4 Mring = Mbase * glm::translate(I, glm::vec3(0.0f, yPos, 0.0f))
                                * glm::scale(I, glm::vec3(radius, 0.43f, radius));
        drawOpaque(shaders, cylinder, stripeMat, P, V, Mring);
    }

    // Balcón macizo y barandilla superior
    glm::mat4 Mbalcony = Mbase * glm::translate(I, glm::vec3(0.0f, 4.00f, 0.0f))
                               * glm::scale(I, glm::vec3(0.95f, 0.09f, 0.95f));
    drawOpaque(shaders, cylinder, Materials::darkMetal(), P, V, Mbalcony);
    glm::mat4 MbalconyCap = Mbase * glm::translate(I, glm::vec3(0.0f, 4.08f, 0.0f))
                                  * glm::scale(I, glm::vec3(0.47f, 0.02f, 0.47f));
    drawOpaque(shaders, sphere, Materials::darkMetal(), P, V, MbalconyCap);

    glm::mat4 Mrail = Mbase * glm::translate(I, glm::vec3(0.0f, 4.28f, 0.0f))
                            * glm::rotate(I, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f))
                            * glm::scale(I, glm::vec3(0.90f, 0.90f, 0.90f));
    drawOpaque(shaders, torus, Materials::darkMetal(), P, V, Mrail);

    // Óptica giratoria interior (bombilla + 2 lentes opuestas)
    glm::mat4 Moptic = Mbase * glm::translate(I, glm::vec3(0.0f, 4.75f, 0.0f))
                             * glm::rotate(I, glm::radians(lighthouseAngle), glm::vec3(0.0f, 1.0f, 0.0f));

    Material bulbMat = lighthouseOn ? Materials::emissiveWarm() : Materials::darkMetal();
    drawOpaque(shaders, sphere, bulbMat, P, V, Moptic * glm::scale(I, glm::vec3(0.14f)));

    glm::mat4 Mlens1 = Moptic * glm::translate(I, glm::vec3(0.32f, 0.0f, 0.0f))
                              * glm::rotate(I, glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f))
                              * glm::scale(I, glm::vec3(0.16f, 0.14f, 0.16f));
    drawOpaque(shaders, cone, Materials::yellowMetal(), P, V, Mlens1);

    glm::mat4 Mlens2 = Moptic * glm::translate(I, glm::vec3(-0.32f, 0.0f, 0.0f))
                              * glm::rotate(I, glm::radians(-90.0f), glm::vec3(0.0f, 0.0f, 1.0f))
                              * glm::scale(I, glm::vec3(0.16f, 0.14f, 0.16f));
    drawOpaque(shaders, cone, Materials::yellowMetal(), P, V, Mlens2);

    // Tejado cónico del faro
    glm::mat4 Mroof = Mbase * glm::translate(I, glm::vec3(0.0f, 5.55f, 0.0f))
                            * glm::scale(I, glm::vec3(0.82f, 0.42f, 0.82f));
    drawOpaque(shaders, cone, Materials::redPaint(), P, V, Mroof);

    // Cúpula acristalada transparente (encolada para el pase de transparencias)
    glm::mat4 Mglass = Mbase * glm::translate(I, glm::vec3(0.0f, 4.65f, 0.0f))
                             * glm::scale(I, glm::vec3(0.68f, 0.52f, 0.68f));
    queueTransparent(cylinder, Materials::glass(), Mglass, eye);
}

void Scene::drawCrane(Shaders& shaders, const glm::mat4& P, const glm::mat4& V) {
    // Base fija sobre el muelle
    glm::mat4 Mbase = glm::translate(I, glm::vec3(1.25f, 0.48f, 0.0f));
    drawOpaque(shaders, cylinder, Materials::darkMetal(), P, V,
               Mbase * glm::translate(I, glm::vec3(0.0f, 0.12f, 0.0f)) * glm::scale(I, glm::vec3(0.38f, 0.12f, 0.38f)));

    // Articulación 1: Giro horizontal de la torre/cabina (craneYaw)
    glm::mat4 Myaw = Mbase * glm::translate(I, glm::vec3(0.0f, 0.24f, 0.0f))
                           * glm::rotate(I, glm::radians(craneYaw), glm::vec3(0.0f, 1.0f, 0.0f));

    // Cabina y mástil vertical
    drawOpaque(shaders, cube, Materials::yellowMetal(), P, V,
               Myaw * glm::translate(I, glm::vec3(0.0f, 0.28f, -0.08f)) * glm::scale(I, glm::vec3(0.28f, 0.22f, 0.34f)));
    drawOpaque(shaders, cylinder, Materials::yellowMetal(), P, V,
               Myaw * glm::translate(I, glm::vec3(0.0f, 1.15f, 0.0f)) * glm::scale(I, glm::vec3(0.10f, 1.05f, 0.10f)));

    // Articulación 2: Pivote de la pluma en lo alto del mástil (craneBoomPitch)
    glm::mat4 MboomPivot = Myaw * glm::translate(I, glm::vec3(0.0f, 2.05f, 0.0f))
                                * glm::rotate(I, glm::radians(-craneBoomPitch), glm::vec3(1.0f, 0.0f, 0.0f));

    float boomLen = 2.2f;
    glm::mat4 Mboom = MboomPivot * glm::translate(I, glm::vec3(0.0f, 0.0f, boomLen * 0.5f))
                                 * glm::scale(I, glm::vec3(0.08f, 0.08f, boomLen * 0.5f));
    drawOpaque(shaders, cube, Materials::yellowMetal(), P, V, Mboom);

    // Punta de la pluma -> compensamos la rotación para que el cable cuelgue siempre vertical
    glm::mat4 Mtip = MboomPivot * glm::translate(I, glm::vec3(0.0f, 0.0f, boomLen))
                                * glm::rotate(I, glm::radians(craneBoomPitch), glm::vec3(1.0f, 0.0f, 0.0f));

    // Articulación 3: Cable vertical y gancho (craneHookDrop)
    glm::mat4 Mcable = Mtip * glm::translate(I, glm::vec3(0.0f, -craneHookDrop * 0.5f, 0.0f))
                            * glm::scale(I, glm::vec3(0.02f, craneHookDrop * 0.5f, 0.02f));
    drawOpaque(shaders, cylinder, Materials::darkMetal(), P, V, Mcable);

    glm::mat4 Mhook = Mtip * glm::translate(I, glm::vec3(0.0f, -craneHookDrop, 0.0f))
                           * glm::scale(I, glm::vec3(0.11f, 0.11f, 0.11f));
    drawOpaque(shaders, torus, Materials::redPaint(), P, V, Mhook);
}

void Scene::drawBoat(Shaders& shaders, const glm::mat4& P, const glm::mat4& V, const glm::vec3& eye) {
    glm::mat4 Mboat = getBoatMatrix();

    // Casco principal + proa
    drawOpaque(shaders, cube, Materials::boatHull(), P, V,
               Mboat * glm::translate(I, glm::vec3(0.0f, 0.20f, -0.10f)) * glm::scale(I, glm::vec3(0.68f, 0.24f, 1.15f)));
    drawOpaque(shaders, cone, Materials::boatHull(), P, V,
               Mboat * glm::translate(I, glm::vec3(0.0f, 0.22f, 1.35f))
                     * glm::rotate(I, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f))
                     * glm::scale(I, glm::vec3(0.66f, 0.45f, 0.24f)));

    // Cubierta blanca
    drawOpaque(shaders, cube, Materials::whitePaint(), P, V,
               Mboat * glm::translate(I, glm::vec3(0.0f, 0.46f, -0.05f)) * glm::scale(I, glm::vec3(0.62f, 0.04f, 1.05f)));

    // Cabina (estructura inferior + techo + interior cálido emisivo)
    drawOpaque(shaders, cube, Materials::whitePaint(), P, V,
               Mboat * glm::translate(I, glm::vec3(0.0f, 0.68f, -0.15f)) * glm::scale(I, glm::vec3(0.46f, 0.20f, 0.52f)));
    drawOpaque(shaders, cube, Materials::redPaint(), P, V,
               Mboat * glm::translate(I, glm::vec3(0.0f, 1.28f, -0.15f)) * glm::scale(I, glm::vec3(0.48f, 0.05f, 0.54f)));
    drawOpaque(shaders, sphere, Materials::emissiveWarm(), P, V,
               Mboat * glm::translate(I, glm::vec3(0.0f, 1.02f, -0.15f)) * glm::scale(I, glm::vec3(0.09f)));

    // Cristales de la cabina (transparentes -> encolados para solape con el agua)
    glm::mat4 McabinGlass = Mboat * glm::translate(I, glm::vec3(0.0f, 1.05f, -0.15f))
                                  * glm::scale(I, glm::vec3(0.42f, 0.18f, 0.46f));
    queueTransparent(cube, Materials::glass(), McabinGlass, eye);

    // Radar giratorio sobre el techo
    glm::mat4 Mradar = Mboat * glm::translate(I, glm::vec3(0.0f, 1.45f, -0.15f))
                             * glm::rotate(I, glm::radians(radarAngle), glm::vec3(0.0f, 1.0f, 0.0f));
    drawOpaque(shaders, cylinder, Materials::darkMetal(), P, V,
               Mradar * glm::translate(I, glm::vec3(0.0f, -0.06f, 0.0f)) * glm::scale(I, glm::vec3(0.04f, 0.08f, 0.04f)));
    drawOpaque(shaders, cube, Materials::whitePaint(), P, V,
               Mradar * glm::translate(I, glm::vec3(0.0f, 0.05f, 0.0f)) * glm::scale(I, glm::vec3(0.28f, 0.04f, 0.05f)));

    // Hélice giratoria en popa
    glm::mat4 Mprop = Mboat * glm::translate(I, glm::vec3(0.0f, 0.10f, -1.32f))
                            * glm::rotate(I, glm::radians(propellerAngle), glm::vec3(0.0f, 0.0f, 1.0f));
    drawOpaque(shaders, cube, Materials::yellowMetal(), P, V,
               Mprop * glm::scale(I, glm::vec3(0.24f, 0.04f, 0.03f)));
    drawOpaque(shaders, cube, Materials::yellowMetal(), P, V,
               Mprop * glm::scale(I, glm::vec3(0.04f, 0.24f, 0.03f)));

    // Carcasa del foco de proa
    Material bowMat = boatLightOn ? Materials::emissiveWarm() : Materials::darkMetal();
    drawOpaque(shaders, sphere, bowMat, P, V,
               Mboat * glm::translate(I, glm::vec3(0.0f, 0.56f, 1.32f)) * glm::scale(I, glm::vec3(0.055f)));
}
