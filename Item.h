#pragma once

#include <QString>

enum class ItemType {
  Rosary
};

class Item {
  private:
    QString name;
    QString description;

  public:
    Item(QString name, QString description = "");
    virtual ~Item() = default;

    virtual ItemType getType() const = 0;
    virtual bool isStackable() const { return false; }
    virtual int getLevel() const { return 1; }
    virtual void increaseLevel() {}

    const QString& getName() const { return name; }
    const QString& getDescription() const { return description; }
};

class Rosary final : public Item {
  private:
    int level = 1;

  public:
    Rosary();

    ItemType getType() const override { return ItemType::Rosary; }
    bool isStackable() const override { return true; }
    int getLevel() const override { return level; }
    void increaseLevel() override { ++level; }
};
