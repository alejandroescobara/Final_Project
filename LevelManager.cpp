#include "LevelManager.h"

#include "ui_levelmanager.h"

LevelManager::LevelManager(QWidget* parent)
    : QWidget(parent),
      ui(new Ui::LevelManager) {
  ui->setupUi(this);

  connect(ui->levelOneButton, &QPushButton::clicked, this,
          [this] { launchLevel(GameLevel::LevelOne); });
  connect(ui->levelTwoButton, &QPushButton::clicked, this,
          [this] { launchLevel(GameLevel::LevelTwo); });
  connect(ui->levelOnePage, &Level1GameWidget::returnToMenu,
          this, &LevelManager::showMenu);
  connect(ui->levelOnePage, &Level1GameWidget::enterBossFight, this,
          [this] { launchLevel(GameLevel::LevelTwo); });
  connect(ui->levelTwoPage, &Level2GameWidget::returnToMenu,
          this, &LevelManager::showMenu);

  showMenu();
}

LevelManager::~LevelManager() {
  delete ui;
}

void LevelManager::launchLevel(GameLevel level) {
  if (level == GameLevel::LevelOne) {
    ui->levelTwoPage->setPaused(true);
    ui->levelOnePage->setPaused(false);
    ui->pages->setCurrentWidget(ui->levelOnePage);
    ui->levelOnePage->setFocus();
  } else {
    ui->levelOnePage->setPaused(true);
    ui->levelTwoPage->setDifficulty(
        ui->difficultySelector->currentIndex() == 1
            ? Level2Difficulty::Hard
            : Level2Difficulty::Easy);
    ui->levelTwoPage->setPaused(false);
    ui->pages->setCurrentWidget(ui->levelTwoPage);
    ui->levelTwoPage->setFocus();
  }
}

void LevelManager::showMenu() {
  ui->levelOnePage->setPaused(true);
  ui->levelTwoPage->setPaused(true);
  ui->pages->setCurrentWidget(ui->menuPage);
}
