#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;

class $modify(NavePrecisaLayer, GJBaseGameLayer) {
    struct Fields {
        bool forzado = false;
        bool estadoOriginal = false;
    };

    void update(float dt) {
        // Comprobar si alguno de los jugadores está usando la nave.
        bool enNave =
            (m_player1 && m_player1->m_isShip) ||
            (m_gameState.m_isDualMode &&
             m_player2 && m_player2->m_isShip);

        // Activar Click Between Steps al entrar en nave.
        if (enNave && !m_fields->forzado) {
            m_fields->estadoOriginal = m_clickBetweenSteps;

            if (!m_clickBetweenSteps) {
                m_clickBetweenSteps = true;
                m_fields->forzado = true;
            }
        }

        // Restaurar el estado original al salir de nave.
        else if (!enNave && m_fields->forzado) {
            m_clickBetweenSteps = m_fields->estadoOriginal;
            m_fields->forzado = false;
        }

        GJBaseGameLayer::update(dt);
    }
};
