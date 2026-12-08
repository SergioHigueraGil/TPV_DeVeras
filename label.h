#pragma once
#include "gameObject.h"
#include "rectangle.h"
#include "texture.h"

class Label : public GameObject {
private:
    Rectangle posAndDim;
    Texture* texture;

protected:
    // Getters protegidos para que Button acceda al área y textura sin hacerlos públicos
    const Rectangle& getRect() const { return posAndDim; }
    Texture* getTexture() const { return texture; }

public:
    Label(const Rectangle& rect, Texture* tex, GameState* state);
    virtual ~Label() = default;

    void render() const override;
    bool update(float dt) override;
};
