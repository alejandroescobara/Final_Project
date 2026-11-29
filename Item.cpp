#include "Item.h"

#include <utility>

Item::Item(QString name, QString description)
    : name(std::move(name)),
      description(std::move(description)) {}

Rosary::Rosary()
    : Item("Rosario", "Aumenta la regeneración pasiva de vida") {}
