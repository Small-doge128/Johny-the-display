#pragma once

class Game{
public: 
    virtual ~Game() {}
    virtual void begin() = 0;
    virtual void update() = 0;
    virtual bool needsRedraw() = 0;
    virtual void draw() = 0;
};