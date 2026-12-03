#include "../include/Ball.hpp"

#include <algorithm>
#include <cmath>

namespace ServerGame {

    Ball::Ball()
        : pos_{GameConst::ballStartX, GameConst::ballStartY}, radius_{GameConst::ballRadius},
          velo_{GameConst::ballStartVx, GameConst::ballStartVy} {}

    void Ball::update(float dt) {
        if (!std::isfinite(dt) || dt <= 0.f) {
            return;
        }

        velo_.x *= std::pow(GameConst::ballFrictionPerSec, dt);
        velo_.y += GameConst::ballGravity * dt;
        pos_ += velo_ * dt;

        // 벽: 공 중심에서 반지름만큼 나간 곳이 경기장 경계에 닿으면 튕김
        if (pos_.x - radius_ <= GameConst::fieldLeft) {
            velo_.x = -velo_.x;
            pos_.x = GameConst::fieldLeft + radius_;
        }
        else if (pos_.x + radius_ >= GameConst::fieldRight) {
            velo_.x = -velo_.x;
            pos_.x = GameConst::fieldRight - radius_;
        }

        if (pos_.y - radius_ <= GameConst::ballCeilingY) {
            velo_.y = -velo_.y;
            pos_.y = GameConst::ballCeilingResetY + radius_;
        }
        else if (pos_.y + radius_ >= GameConst::ballGroundY) {
            velo_.y = -velo_.y * GameConst::ballGroundRestitution;
            pos_.y = GameConst::ballGroundY - radius_;
        }
    }

    void Ball::kickleft() {
        velo_.x -= GameConst::ballKickVx;
        velo_.y += GameConst::ballKickVy;
    }

    void Ball::kickright() {
        velo_.x += GameConst::ballKickVx;
        velo_.y += GameConst::ballKickVy;
    }

    void Ball::reset() {
        pos_ = Vec2(GameConst::ballStartX, GameConst::ballStartY);
        velo_ = Vec2(GameConst::ballStartVx, GameConst::ballStartVy);
    }

    void Ball::onCollision(const AABB& box, float minPushSpeed, float topSlideSpeed) {
        const float restitution = GameConst::ballBoxRestitution;

        auto normal = pos_ - box.closestPoint(pos_);
        float dist = normal.length();

        if (dist > 0.f) {
            // 사각형끼리 겹쳐도 실제 공의 원은 꼭짓점에 닿지 않을 수 있다.
            if (dist >= radius_) {
                return;
            }
            normal = normal / dist;
            pos_ += normal * (radius_ - dist);
        }
        else {
            // 공 중심이 상자 안에 있으면 가장 가까운 면으로 밀어낸다.
            float toLeft = pos_.x - box.left();
            float toRight = box.right() - pos_.x;
            float toTop = pos_.y - box.top();
            float toBottom = box.bottom() - pos_.y;
            float nearest = std::min({toLeft, toRight, toTop, toBottom});

            if (nearest == toTop) {
                normal = Vec2(0.f, -1.f);
                pos_.y = box.top() - radius_;
            }
            else if (nearest == toLeft) {
                normal = Vec2(-1.f, 0.f);
                pos_.x = box.left() - radius_;
            }
            else if (nearest == toRight) {
                normal = Vec2(1.f, 0.f);
                pos_.x = box.right() + radius_;
            }
            else {
                normal = Vec2(0.f, 1.f);
                pos_.y = box.bottom() + radius_;
            }
        }

        float vn = velo_.x * normal.x + velo_.y * normal.y;
        if (vn < 0.f) {
            velo_ -= normal * (vn * (1.f + restitution));
            vn = -vn * restitution;
        }
        if (vn < minPushSpeed) {
            velo_ += normal * (minPushSpeed - vn);
        }

        // 윗면에 얹혀 옆으로 거의 움직이지 않으면 경기장 안쪽으로 굴려 떨어뜨림
        if (topSlideSpeed > 0.f && normal.y < -0.5f && std::abs(velo_.x) < topSlideSpeed) {
            const float fieldCenter = (GameConst::fieldLeft + GameConst::fieldRight) / 2.f;
            velo_.x = box.center.x < fieldCenter ? topSlideSpeed : -topSlideSpeed;
        }

        // 밀려난 위치가 벽, 천장, 바닥 밖이면 안으로 (속도는 다음 update에서 튕김)
        pos_.x = std::clamp(pos_.x, GameConst::fieldLeft + radius_, GameConst::fieldRight - radius_);
        pos_.y = std::clamp(pos_.y, GameConst::ballCeilingY + radius_, GameConst::ballGroundY - radius_);
    }

    Protocol::S2C_Ball Ball::getState() const {
        auto packet = Protocol::S2C_Ball{};
        packet.x = pos_.x;
        packet.y = pos_.y;
        packet.vx = velo_.x;
        packet.vy = velo_.y;
        return packet;
    }

}
