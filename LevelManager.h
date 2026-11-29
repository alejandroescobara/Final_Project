#pragma once

#include <QWidget>

namespace Ui {
class LevelManager;
}

enum class GameLevel { LevelOne, LevelTwo };

class LevelManager final : public QWidget {
  Q_OBJECT

  private:
    Ui::LevelManager* ui;

    void launchLevel(GameLevel level);
    void showMenu();

  public:
    explicit LevelManager(QWidget* parent = nullptr);
    ~LevelManager() override;
};
