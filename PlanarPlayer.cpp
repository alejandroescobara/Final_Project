#include "PlanarPlayer.h"

#include <algorithm>
#include <memory>

#include <QRandomGenerator>

#include "ArcAttack.h"
#include "GameplayConfig.h"
#include "Item.h"
#include "PlanarPhysicsMotor.h"

PlanarPlayer::PlanarPlayer(QVector2D initialPosition)
    : Player(initialPosition,
             GameplayConfig::planarPlayer.baseHp,
             GameplayConfig::planarPlayer.baseSpeed,
             GameplayConfig::planarPlayer.weight,
             std::make_unique<PlanarPhysicsMotor>(GameplayConfig::movementFriction),
             Roll(GameplayConfig::playerRollDistance / GameplayConfig::playerRollDuration,
                  GameplayConfig::playerRollDuration,
                  GameplayConfig::playerRollCooldown),
             Parry(GameplayConfig::playerParryWindow,
                   GameplayConfig::parryRecovery,
                   GameplayConfig::parryCooldown,
                   GameplayConfig::parryStunDuration)),
      xpToNextLevel(GameplayConfig::planarBaseXpToLevel),
      normalMoveSpeed(GameplayConfig::planarPlayer.baseSpeed) {
  const auto& stats = GameplayConfig::planarPlayer;

  setPrimaryAttack(std::make_unique<ArcAttack>(
      stats.baseDamage,
      GameplayConfig::playerMeleeCooldown,
      stats.attackRange,
      GameplayConfig::planarPlayerAttackAngle,
      GameplayConfig::meleeKnockback));
}

void PlanarPlayer::onSuccessfulParry() {
  GameAudio::playSharedParrySuccess();
}

void PlanarPlayer::update(float dt, const std::vector<Character*>& worldCharacters) {
  if (attackSlowTimer > 0.0f && dt > 0.0f) {
    attackSlowTimer = std::max(0.0f, attackSlowTimer - dt);
    if (attackSlowTimer == 0.0f) {
      syncMoveSpeed();
    }
  }

  Player::update(dt, worldCharacters);
  if (getIsActive() && dt > 0.0f) updateHealthRegeneration(dt);
}

bool PlanarPlayer::executeRoll(QVector2D dir) {
  if (Player::executeRoll(dir)) {
    if (attackSlowTimer > 0.0f) {
      attackSlowTimer = 0.0f;
      syncMoveSpeed();
    }
    return true;
  }
  return false;
}

void PlanarPlayer::startAttackSlow() {
  attackSlowTimer = GameplayConfig::planarPlayerAttackSlowDuration;
  syncMoveSpeed();
  moveVelocity *= GameplayConfig::planarPlayerAttackSlowFactor;
}

bool PlanarPlayer::addXp(int amount) {
  if (!getIsActive() || amount <= 0) {
    return false;
  }

  xp += amount;
  bool leveledUp = false;

  while (xp >= xpToNextLevel) {
    xp -= xpToNextLevel;
    levelUp();
    grantRosaryOnLevelUp();
    leveledUp = true;
  }

  return leveledUp;
}

void PlanarPlayer::levelUp() {
  const auto& stats = GameplayConfig::planarPlayer;
  ++level;
  xpToNextLevel += GameplayConfig::planarXpPerLevel;

  setMaxHp(getMaxHp() + stats.hpPerLevel);
  heal(stats.hpPerLevel);

  if (normalMoveSpeed < stats.maxSpeed) {
    normalMoveSpeed = std::min(normalMoveSpeed + stats.speedPerLevel, stats.maxSpeed);
    syncMoveSpeed();
  }

  if (primaryAttack) {
    primaryAttack->setDamage(primaryAttack->getDamage() + stats.damagePerLevel);
  }
}

void PlanarPlayer::syncMoveSpeed() {
  const float factor = (attackSlowTimer > 0.0f)
                           ? GameplayConfig::planarPlayerAttackSlowFactor
                           : 1.0f;
  setBaseMoveSpeed(normalMoveSpeed * factor);
}

void PlanarPlayer::grantRosaryOnLevelUp() {
  if (QRandomGenerator::global()->bounded(100) >=
      static_cast<quint32>(GameplayConfig::level1RosaryDropChancePercent)) {
    return;
  }

  addItemToInventory(std::make_unique<Rosary>());
  healthRegenRate += GameplayConfig::level1RosaryRegenPerSecond;
}

int PlanarPlayer::getRosaryLevel() const {
  return getInventoryItemLevel(ItemType::Rosary);
}

void PlanarPlayer::updateHealthRegeneration(float dt) {
  if (healthRegenRate <= 0.0f || getHp() >= getMaxHp()) return;

  regenAccumulator += healthRegenRate * dt;
  if (regenAccumulator >= 1.0f) {
    const int healAmount = static_cast<int>(regenAccumulator);
    regenAccumulator -= static_cast<float>(healAmount);
    heal(healAmount);
  }
}
