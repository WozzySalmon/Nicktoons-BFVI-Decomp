#ifndef GAME_AENTITYFRAMEWORK_H
#define GAME_AENTITYFRAMEWORK_H

// Makes and deletes the systems that a level needs (OpenToshi's class of this
// name, which makes the same ones in the same order). Code in
// game/AEntityFramework.cpp.
class AEntityFramework {
public:
    static void Startup();
    static void Shutdown();
    static void PreTick();
};

#endif
