#pragma once

#include <memory>
#include <vector>
#include <QVector2D>

#include "Character.h"
#include "GameAudio.h"
#include "Item.h"
#include "Parry.h"
#include "Roll.h"

class PhysicsMotor;

class Player : public Character {
  private:
    std::vector<std::unique_ptr<Item>> inventory;
    std::unique_ptr<GameAudio> gameAudio;

  protected:
    virtual void onSuccessfulParry() {}

    Roll roll;
    Parry parry;

    Player(QVector2D initialPos,
           int maxHealth,
           float baseMoveSpeed,
           float weight,
           std::unique_ptr<PhysicsMotor> physicsMotor,
           const Roll& rollConfig,
           const Parry& parryConfig);

  public:
    ~Player() override;

    void update(float dt, const std::vector<Character*>& worldCharacters = {}) override;
    bool attack(QVector2D direction, const std::vector<Character*>& targets);
    void startBackgroundMusic();
    void stopBackgroundMusic();
    bool takeDamage(int amount,
                    Character* attacker = nullptr,
                    bool parryable = true) override;
    bool canAct() const override;

    virtual bool executeParry();
    virtual bool executeRoll(QVector2D dir);

    void addItemToInventory(std::unique_ptr<Item> item);
    int getInventoryItemLevel(ItemType type) const;
    const std::vector<std::unique_ptr<Item>>& getInventory() const { return inventory; }

    bool isRolling() const { return roll.isActive(); }
    virtual bool isBlocking() const { return false; }
    float getRollElapsedTime() const { return roll.getElapsedTime(); }
    bool isParrying() const { return parry.isActive(); }
    bool isParryRecovering() const { return parry.isRecovering(); }
    bool isParryBusy() const { return parry.isBusy(); }
};
