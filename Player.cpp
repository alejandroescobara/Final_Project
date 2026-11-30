#include "Player.h"

#include <utility>

#include "PhysicsMotor.h"

Player::Player(QVector2D initialPos, int maxHealth, float baseMoveSpeed, float weight,
               std::unique_ptr<PhysicsMotor> physicsMotor,
               const Roll& rollConfig, const Parry& parryConfig)
      : Character(initialPos, maxHealth, baseMoveSpeed, weight, std::move(physicsMotor), Faction::Player),
        gameAudio(std::make_unique<GameAudio>()),
        roll(rollConfig),
        parry(parryConfig) {}

Player::~Player() = default;

void Player::startBackgroundMusic() {
  if (gameAudio) gameAudio->playBackgroundMusic();
}

void Player::stopBackgroundMusic() {
  if (gameAudio) gameAudio->stopBackgroundMusic();
}

void Player::update(float dt, const std::vector<Character*>& worldCharacters) {
  if (!isActive || dt <= 0.0f) return;

  roll.update(*this, dt);
  parry.update(dt);
  Character::update(dt, worldCharacters);
}

bool Player::attack(QVector2D direction, const std::vector<Character*>& targets) {
  const bool attackStarted = Character::attack(direction, targets);
  if (attackStarted && gameAudio) {
    gameAudio->playAttack();
  }
  return attackStarted;
}

bool Player::takeDamage(int amount, Character* attacker, bool parryable) {
  if (!isActive || amount <= 0) return false;

  if (parryable && parry.tryDeflect(*this, attacker)) {
    onSuccessfulParry();
    return false;
  }

  const bool damaged = Character::takeDamage(amount, attacker, parryable);
  if (damaged && gameAudio) {
    gameAudio->playDamage();
  }
  return damaged;
}

bool Player::canAct() const {
  return !roll.isActive() && !parry.isBusy() && Character::canAct();
}

bool Player::executeParry() {
  if (!isActive || !canAct()) return false;

  if (parry.execute()) {
    moveVelocity = QVector2D(0.0f, 0.0f);
    return true;
  }

  return false;
}

bool Player::executeRoll(QVector2D dir) {
  if (!isActive || !canAct()) {
    return false;
  }

  if (dir.isNull()) {
    dir = getFacingVector();
  }

  if (physics) {
    dir = physics->filterDirection(dir);
  }

  if (roll.execute(*this, dir)) {
    if (!dir.isNull()) {
      updateFacingDirection(dir);
    }
    return true;
  }
  return false;
}

void Player::addItemToInventory(std::unique_ptr<Item> item) {
  if (!item) return;

  for (const auto& ownedItem : inventory) {
    if (ownedItem->getType() == item->getType() && ownedItem->isStackable()) {
      ownedItem->increaseLevel();
      return;
    }
  }

  inventory.push_back(std::move(item));
}

int Player::getInventoryItemLevel(ItemType type) const {
  for (const auto& item : inventory) {
    if (item->getType() == type) return item->getLevel();
  }
  return 0;
}
