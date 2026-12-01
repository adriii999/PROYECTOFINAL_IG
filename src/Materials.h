#ifndef MATERIALS_H
#define MATERIALS_H

#include "Shaders.h"

// Colección de materiales Phong predefinidos para los distintos elementos de la escena
namespace Materials {

    inline Material makeMaterial(glm::vec3 amb, glm::vec3 diff, glm::vec3 spec,
                                 glm::vec3 emis, float shininess, float alpha = 1.0f) {
        Material m;
        m.ambient   = glm::vec4(amb, alpha);
        m.diffuse   = glm::vec4(diff, alpha);
        m.specular  = glm::vec4(spec, alpha);
        m.emissive  = glm::vec4(emis, 1.0f);
        m.shininess = shininess;
        return m;
    }

    inline Material rock() {
        return makeMaterial({0.18f, 0.17f, 0.16f}, {0.42f, 0.39f, 0.35f}, {0.08f, 0.08f, 0.08f}, {0.0f, 0.0f, 0.0f}, 8.0f);
    }

    inline Material wood() {
        return makeMaterial({0.20f, 0.12f, 0.06f}, {0.55f, 0.34f, 0.17f}, {0.15f, 0.10f, 0.06f}, {0.0f, 0.0f, 0.0f}, 16.0f);
    }

    inline Material redPaint() {
        return makeMaterial({0.25f, 0.03f, 0.03f}, {0.75f, 0.12f, 0.10f}, {0.35f, 0.25f, 0.25f}, {0.0f, 0.0f, 0.0f}, 32.0f);
    }

    inline Material whitePaint() {
        return makeMaterial({0.28f, 0.28f, 0.28f}, {0.85f, 0.85f, 0.82f}, {0.30f, 0.30f, 0.30f}, {0.0f, 0.0f, 0.0f}, 32.0f);
    }

    inline Material darkMetal() {
        return makeMaterial({0.08f, 0.09f, 0.10f}, {0.22f, 0.24f, 0.27f}, {0.65f, 0.65f, 0.70f}, {0.0f, 0.0f, 0.0f}, 64.0f);
    }

    inline Material yellowMetal() {
        return makeMaterial({0.25f, 0.18f, 0.03f}, {0.82f, 0.60f, 0.10f}, {0.60f, 0.55f, 0.35f}, {0.0f, 0.0f, 0.0f}, 48.0f);
    }

    inline Material boatHull() {
        return makeMaterial({0.06f, 0.10f, 0.18f}, {0.15f, 0.28f, 0.48f}, {0.40f, 0.40f, 0.45f}, {0.0f, 0.0f, 0.0f}, 36.0f);
    }

    inline Material emissiveWarm() {
        return makeMaterial({0.0f, 0.0f, 0.0f}, {0.1f, 0.1f, 0.1f}, {0.0f, 0.0f, 0.0f}, {1.0f, 0.90f, 0.55f}, 1.0f);
    }

    // Materiales semitransparentes (alpha < 1.0)
    inline Material water() {
        return makeMaterial({0.03f, 0.10f, 0.22f}, {0.07f, 0.24f, 0.48f}, {0.75f, 0.85f, 0.95f}, {0.0f, 0.0f, 0.0f}, 96.0f, 0.62f);
    }

    inline Material glass() {
        return makeMaterial({0.10f, 0.18f, 0.22f}, {0.45f, 0.75f, 0.85f}, {0.95f, 0.98f, 1.00f}, {0.05f, 0.08f, 0.10f}, 128.0f, 0.38f);
    }

}

#endif /* MATERIALS_H */
