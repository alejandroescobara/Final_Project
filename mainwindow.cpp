#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "Level1GameWidget.h"
#include "Level2GameWidget.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle(QStringLiteral("El Camino del Errante"));
    resize(1280, 720);

    connect(ui->levelOneButton, &QPushButton::clicked,
            this, &MainWindow::launchLevelOne);
    connect(ui->levelTwoButton, &QPushButton::clicked,
            this, &MainWindow::launchLevelTwo);
    connect(ui->levelOnePage, &Level1GameWidget::returnToMenu,
            this, &MainWindow::showMenu);
    connect(ui->levelOnePage, &Level1GameWidget::enterBossFight,
            this, &MainWindow::launchLevelTwo);
    connect(ui->levelTwoPage, &Level2GameWidget::returnToMenu,
            this, &MainWindow::showMenu);

    showMenu();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::launchLevelOne()
{
    ui->levelTwoPage->setPaused(true);
    ui->levelOnePage->setPaused(false);
    ui->pages->setCurrentWidget(ui->levelOnePage);
    ui->levelOnePage->setFocus();
}

void MainWindow::launchLevelTwo()
{
    ui->levelOnePage->setPaused(true);
    ui->levelTwoPage->setDifficulty(
        ui->difficultySelector->currentIndex() == 1
            ? Level2Difficulty::Hard
            : Level2Difficulty::Easy);
    ui->levelTwoPage->setPaused(false);
    ui->pages->setCurrentWidget(ui->levelTwoPage);
    ui->levelTwoPage->setFocus();
}

void MainWindow::showMenu()
{
    ui->levelOnePage->setPaused(true);
    ui->levelTwoPage->setPaused(true);
    ui->pages->setCurrentWidget(ui->menuPage);
}
