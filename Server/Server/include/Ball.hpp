#ifndef HEADSOCCER_SERVER_BALL_HPP
#define HEADSOCCER_SERVER_BALL_HPP

#include "../../../Common/Protocol.hpp"
#include "../../../Common/GameConstants.hpp"
#include "AABB.hpp"

namespace ServerGame {

    class Ball {
    public:
        Ball();

        void update(float dt);
        void kickleft();
        void kickright();
        // 시작 위치, 시작 속도로 되돌림 (경기 시작, 킥오프)
        void reset();
        // 상자(플레이어 몸, 크로스바)에 닿았으면 밀어내고 튕긴다. 닿지 않았으면 아무것도 바꾸지 않는다.
        // topSlideSpeed가 0보다 크면 윗면에 얹혀 느려진 공을 경기장 안쪽으로 굴린다 (크로스바용).
        void onCollision(const AABB& box, float minPushSpeed, float topSlideSpeed = 0.f);

        Protocol::S2C_Ball getState() const;

    private:
        Vec2 pos_;
        float radius_;
        Vec2 velo_;
    };

}

#endif
