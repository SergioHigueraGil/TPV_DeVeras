#pragma once
class GameState;

class GameObject {
protected:
	GameState* estado;
public:
	virtual void render() const = 0;
	virtual bool update(float dt) = 0;
	virtual ~GameObject() = default;
};
