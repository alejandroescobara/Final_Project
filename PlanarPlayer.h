#pragma once

#include <QVector2D>
#include <vector>

#include "Player.h"

class PlanarPlayer final : public Player {
  private:
    int level = 1;
    int xp = 0;
    int xpToNextLevel;

    float normalMoveSpeed;
    float attackSlowTimer = 0.0f;
    float healthRegenRate = 0.0f;
    float regenAccumulator = 0.0f;

    void levelUp();
    void grantRosaryOnLevelUp();
    void syncMoveSpeed();
    void updateHealthRegeneration(float dt);

  protected:
    void onSuccessfulParry() override;

  public:
    explicit PlanarPlayer(QVector2D initialPosition);

    void update(float dt, const std::vector<Character*>& worldCharacters = {}) override;
    bool executeRoll(QVector2D dir) override;

    bool addXp(int amount);
    void startAttackSlow();

    int getLevel() const { return level; }
    int getXp() const { return xp; }
    int getXpToNextLevel() const { return xpToNextLevel; }
    int getRosaryLevel() const;
    float getHealthRegenRate() const { return healthRegenRate; }

    bool isAttacking() const { return attackSlowTimer > 0.0f; }
    float getAttackSlowRemaining() const { return attackSlowTimer; }
};
