#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/CCParticleSystemQuad.hpp>
#include <Geode/modify/CCParticleBatchNode.hpp>
#include <Geode/modify/CCCircleWave.hpp>

using namespace geode::prelude;

static bool enabled(char const* key) {
    return Mod::get()->getSettingValue<bool>(key);
}

// Pads: amarillo, gravedad, rosa, rojo y spider
static bool isPad(int id) {
    return id == 35 || id == 67 || id == 140 || id == 1332 || id == 3005;
}

class $modify(PlayLayer) {
    void addObject(GameObject* object) {
        if (object) {
            if (enabled("no-glow")) object->m_hasNoGlow = true;
            if (enabled("no-pulse") && (typeinfo_cast<RingObject*>(object) || isPad(object->m_objectID))) {
                object->m_hasNoAudioScale = true;
                object->m_usesAudioScale = false;
            }
        }
        PlayLayer::addObject(object);
    }
};

class $modify(CCParticleSystemQuad) {
    void draw() {
        if (!enabled("no-particles")) CCParticleSystemQuad::draw();
    }
};

class $modify(CCParticleBatchNode) {
    void draw() {
        if (!enabled("no-particles")) CCParticleBatchNode::draw();
    }
};

class $modify(CCCircleWave) {
    void draw() {
        if (!enabled("no-circles")) CCCircleWave::draw();
    }
};
