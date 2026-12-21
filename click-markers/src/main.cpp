#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

// All markers are drawn into one node inside the level, so they scroll with it.
static CCDrawNode* getMarkers(PlayLayer* layer) {
    auto node = static_cast<CCDrawNode*>(
        layer->m_objectLayer->getChildByID("markers"_spr)
    );
    if (!node) {
        node = CCDrawNode::create();
        node->setID("markers"_spr);
        layer->m_objectLayer->addChild(node, 10000);
    }
    return node;
}

static void addMarker(PlayLayer* layer, PlayerObject* player) {
    if (!player) return;
    getMarkers(layer)->drawDot(
        player->getPosition(),
        4.f,                              // size
        ccc4f(1.f, 0.55f, 0.f, 1.f)       // orange
    );
}

class $modify(GJBaseGameLayer) {
    void handleButton(bool down, int button, bool isPlayer1) {
        GJBaseGameLayer::handleButton(down, button, isPlayer1);

        // Only jump presses (button 1), and only while playing a level.
        auto play = PlayLayer::get();
        if (!down || button != 1 || !play || static_cast<GJBaseGameLayer*>(play) != this) return;

        addMarker(play, isPlayer1 ? m_player1 : m_player2);

        // In normal dual mode one input controls both icons.
        if (isPlayer1 && m_gameState.m_isDualMode && !m_levelSettings->m_twoPlayerMode) {
            addMarker(play, m_player2);
        }
    }
};

class $modify(PlayLayer) {
    void resetLevel() {
        PlayLayer::resetLevel();

        // Start each attempt with a clean level.
        if (m_objectLayer) {
            if (auto node = m_objectLayer->getChildByID("markers"_spr)) {
                static_cast<CCDrawNode*>(node)->clear();
            }
        }
    }
};
