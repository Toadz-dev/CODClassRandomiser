#pragma once

#include <QtWidgets/QMainWindow>
#include <QString>
#include "ui_MainMenu.h"
#include "PlayerListWidget.h"
#include "KillResultWidget.h"
#include <QVector>
#include "SaveFileSelection.h"
#include "FileNameDialog.h"
#include <QFile>
#include <filesystem>
namespace fs = std::filesystem;

class MainMenu : public QMainWindow
{
    Q_OBJECT

public:
    MainMenu(QWidget *parent = nullptr);
    ~MainMenu();
    
    QVector <PlayerListWidget*> PlayerListWidgetPtrs;
    QVector <KillResultWidget*> KillWidgetPtrs;
    

private:
    Ui::MainMenuClass ui;
    
    bool IsLoading{ 0 };
    int GameSpeed;
    int KillGoal;
    int KillCount;
    std::string SaveFileName;
    bool IsSaveSelected{ 0 };
    fs::path SaveSelected;
    float KillModifier;

    void SaveGame();
   
    private slots:
    void RemovePlayerWidget(int);
    void Exit();
    void LoadSave();
    void NewGame();
    void AddKills();
    void ToMainMenu();
    void AddPlayerListWidget(QString ="",int=0);
    void SetUpClasses();
    void SetPage(int);
    void SetSaveSlot(fs::path);
    void GetIsLoading(PlayerListWidget*);
    void SelectedSave(fs::path);
};

