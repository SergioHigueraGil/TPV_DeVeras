#pragma once
#include "label.h"
#include "eventHandler.h"
#include <functional>
#include <vector>

class Button : public Label, public EventHandler {
public:
    using Callback = std::function<void()>;

private:
    std::vector<Callback> callbacks;
    bool isHovered;

    // Color de resaltado al situar el ratón encima (tono dorado/amarillo brillante)
    static constexpr SDL_Color HOVER_COLOR = { 255, 220, 100, 255 };

public:
    Button(const Rectangle& rect, Texture* tex, GameState* state);
    virtual ~Button() = default;

    void connect(Callback cb);
    void handleEvent(const SDL_Event& event) override;
    void render() const override;
};
