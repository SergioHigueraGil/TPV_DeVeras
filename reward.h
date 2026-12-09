#pragma once
#include "sceneObject.h"
#include "gameState.h"

class Reward : public SceneObject {
public:
   
    enum Type {
        LEVEL_UP = 0,
        EXTRA_ARROWS = 1,
        SLOW_DOWN = 3
    };

private:

    static constexpr float FALL_SPEED = 100.0f;
    static constexpr float ANIM_FRAME_DELAY = 0.1f; 
    static constexpr int REWARD_FRAME_COUNT = 8;    
    static constexpr int EXTRA_ARROWS_AMOUNT = 3; 
    static constexpr float IMMUNE_DURATION = 0.4f;

    Type type;
    int frame;
    float frameTime;
    float immuneTimer;
    bool alive = true;

public:
    Reward(Rectangle position, Type rewardType, Texture* rewardTexture, GameState* state);
    virtual ~Reward() = default;

    bool update(float delta) override;
    void render() const override;
    bool Hit(const Rectangle& collision) override;

    // Método de guardado del objeto
    void save(std::ostream& out) const override;

    float getX() const;
    float getY() const;

    Type getType() const;
};

