#include "MainMenu.h"
#include <map>
#include <QMessagebox>
#include "TabNew.h"
#include "PlayerAddDialog.h"
#include <format>

MainMenu::MainMenu(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
    connect(ui.pushButton_MainMenu_Exit, SIGNAL(clicked()), this, SLOT(Exit()));
    connect(ui.pushButton_MainMenu_New, SIGNAL(clicked()), this, SLOT(NewGame()));
    connect(ui.pushButton_MainMenu_Load, SIGNAL(clicked()), this, SLOT(LoadSave()));
    QObject::connect(ui.pushButton_Settings_Back, &QPushButton::clicked, this, [this] {SetPage(0); });
    connect(ui.pushButton_Settings_Randomise, SIGNAL(clicked()), this, SLOT(SetUpClasses()));
    connect(ui.pushButton_Randomiser_AddKills, SIGNAL(clicked()), this, SLOT(AddKills()));
    connect(ui.pushButton_Randomiser_MainMenu, SIGNAL(clicked()), this, SLOT(ToMainMenu()));
    connect(ui.pushButton_Randomiser_NextClass, SIGNAL(clicked()), this, SLOT(SetUpClasses()));
    connect(ui.pushButton_Settings_AddPlayer, SIGNAL(clicked()), this, SLOT(AddPlayerListWidget()));
}

MainMenu::~MainMenu()
{}

void MainMenu::GetIsLoading(PlayerListWidget *Widget)
{
    Widget->SetIsLoading(IsLoading);
}

void MainMenu::SelectedSave(fs::path FilePath)
{
    SaveSelected = FilePath;
    SetPage(1);
}

void MainMenu::SetSaveSlot(fs::path FilePath)
{
    SaveSelected = FilePath;
    for (auto Pointer : PlayerListWidgetPtrs)
    {
        Pointer->RemoveThis(Pointer->GetPlayerNumber());
    }
    
    //open file and parse current info
    QFile ActiveSave(SaveSelected);
    if (!ActiveSave.open(QFile::ReadOnly | QFile::Text))
        QMessageBox::warning(this, "Error loading save", "File not found or unable to be opened.");
    QTextStream in(&ActiveSave);
    QString FileText = in.readAll();
    QStringList FileLines = FileText.split("\n");

    //load in game speed
    int GameSpeed = FileLines[0].split("=")[1].toInt();
    switch (GameSpeed)
    {
    case 0:
        ui.radioButton_Slow->setChecked(true);
        break;
    case 1:
        ui.radioButton_Med->setChecked(true);
        break;
    case 2:
        ui.radioButton_Fast->setChecked(true);  
        break;
    }
    
    //load list of players
    for (int i{3}; i < FileLines.length(); i++)
    {
        QString Name = FileLines[i].split("=")[0];
        int Level = FileLines[i].split("=")[1].toInt();
        AddPlayerListWidget(Name,Level);
    }
    //set page after loading info
    SetPage(1);
}

void MainMenu::SetUpClasses()
{
    //clear last running kill tracker
    KillCount = 0;
    KillGoal = 0;

    if (ui.radioButton_Slow->isChecked())
    {
        GameSpeed = 0;
        KillModifier = 3.5;
    }
    else if (ui.radioButton_Med->isChecked())
    {
        GameSpeed = 1;
        KillModifier = 2.5;
    }
    else if (ui.radioButton_Fast->isChecked())
    {
        GameSpeed = 2;
        KillModifier = 1.5;
    }

    if (GameSpeed != -1 && PlayerListWidgetPtrs.length() > 0)
    {
        SetPage(2);
        KillCount = 0;
        ui.progressBar_KillProgression->setValue(KillCount);
        ui.tabWidget->clear();
        for (auto Widget : KillWidgetPtrs)
            Widget->close();
        KillWidgetPtrs.clear();
        for (auto PlayerPtr : PlayerListWidgetPtrs)
        {
            TabNew* NewTabptr = new TabNew(this);
            ui.tabWidget->addTab(NewTabptr, PlayerPtr->GetPlayerName());
            NewTabptr->setAttribute(Qt::WA_DeleteOnClose, true);
            NewTabptr->LinkPlayerPtr(PlayerPtr);
            NewTabptr->SetLevel(PlayerPtr->GetPlayerLevel());
            NewTabptr->Randomise();
            KillGoal += NewTabptr->GetKillGoalTotal()*KillModifier;
            

            KillResultWidget* NewResultWidget = new KillResultWidget(this);
            ui.verticalLayout_ResultsBoxes->addWidget(NewResultWidget);
            NewResultWidget->setAttribute(Qt::WA_DeleteOnClose, true);
            NewResultWidget->SetName(PlayerPtr->GetPlayerName());
            KillWidgetPtrs.append(NewResultWidget);

            //connect(NewTabptr, SIGNAL(), this, SLOT());

        }
        QString KillTrackerText = "You need to reach " + QString::fromStdString(std::to_string(KillGoal)) +" Kills. So far you have gotten "+ QString::fromStdString(std::to_string(KillCount));
        ui.label_Randomiser_KillTracker->setText(KillTrackerText);
    }
    else
        QMessageBox::warning(this, "Missing Selections", "Please make sure you have at least one player and have selected a game speed.");
}

void MainMenu::SetPage(int PageNum)
{
    ui.stackedWidget->setCurrentIndex(PageNum);
}

void MainMenu::SaveGame()
{
    //set up saving to .txt --- take current save already selected and write to file 
    QFile SaveFile(SaveSelected);
    if (!SaveFile.open(QFile::WriteOnly | QFile::Text))
        QMessageBox::warning(this, "Save File", "File unable to open!");
    QTextStream Out(&SaveFile);

    //create text string to flush to file
    QString TextStream;
    TextStream += "GameSpeed = " + QString::fromStdString(std::to_string(GameSpeed))+"\n";
    TextStream += "Restriction_Example1 = false\n";
    TextStream += "Players:";
    for (auto PlayerPtr : PlayerListWidgetPtrs)
    {
        TextStream += "\n" + PlayerPtr->GetPlayerName() + " = " + QString::fromStdString(std::to_string(PlayerPtr->GetPlayerLevel()));
    }

    Out << TextStream;
    SaveFile.flush();
    SaveFile.close();
}

void MainMenu::AddPlayerListWidget(QString LoadedName, int LoadedLevel)
{
    PlayerListWidget *NewPlayer = new PlayerListWidget(this);
    ui.verticalLayout_PlayerList->addWidget(NewPlayer);
    NewPlayer->setAttribute(Qt::WA_DeleteOnClose, true);
    NewPlayer->SetPlayerNumber(PlayerListWidgetPtrs.length());
    connect(NewPlayer, SIGNAL(RemoveThis(int)), this, SLOT(RemovePlayerWidget(int)));
    connect(NewPlayer, SIGNAL(GetIsLoading()), this, SLOT(GetIsLoading(NewPlayer)));
    PlayerListWidgetPtrs.append(NewPlayer);

    if (LoadedName!="")
        NewPlayer->SetPlayerName(LoadedName);
    if (LoadedLevel != 0)
        NewPlayer->SetPlayerLevel(LoadedLevel);
    else
        NewPlayer->OpenNewPlayerDialog();
}

void MainMenu::RemovePlayerWidget(int PlayerNumber)
{
    PlayerListWidgetPtrs[PlayerNumber]->close();
    for (int i = PlayerNumber + 1;i< PlayerListWidgetPtrs.length(); i++)
    {
        PlayerListWidgetPtrs[i]->PlayerNumber--;
    }
    PlayerListWidgetPtrs.remove(PlayerNumber);
}

void MainMenu::LoadSave()
{
    //dialog for which file to load, if 123 error for empty files
    SaveFileSelection* SaveSelectionWindow = new SaveFileSelection;
    SaveSelectionWindow->setModal(true);
    SaveSelectionWindow->show();
    SaveSelectionWindow->setAttribute(Qt::WA_DeleteOnClose, true);
    
    connect(SaveSelectionWindow, SIGNAL(ChosenSaveSlot(fs::path)), this, SLOT(SetSaveSlot(fs::path)));
    

}

void MainMenu::NewGame()
{
    //clear previous players
    for (auto Pointer : PlayerListWidgetPtrs)
    {
        Pointer->RemoveThis(Pointer->GetPlayerNumber());
    }
    
    IsSaveSelected = 0;
    GameSpeed = -1;
    
    SaveFileSelection* SaveSelectionWindow = new SaveFileSelection;
    SaveSelectionWindow->setModal(true);
    SaveSelectionWindow->show();
    SaveSelectionWindow->setAttribute(Qt::WA_DeleteOnClose, true);
    QMessageBox::information(this, "Overwrite Save", "Please choose a slot to save this game into.\nNote this will overwrite any previous data on this file.");
    connect(SaveSelectionWindow, SIGNAL(ChosenSaveSlot(fs::path)), this, SLOT(SelectedSave(fs::path))); //fix to send to selected save file path.
}

void MainMenu::AddKills()
{
    for (auto KillWidget : KillWidgetPtrs)
        KillCount += KillWidget->GetKills();
    if (KillCount < KillGoal)
        ui.progressBar_KillProgression->setValue((KillCount * 100 / KillGoal));
    else
        ui.progressBar_KillProgression->setValue(100);
    QString KillTrackerText = "You need to reach " + QString::fromStdString(std::to_string(KillGoal)) + " Kills. So far you have gotten " + QString::fromStdString(std::to_string(KillCount));
    ui.label_Randomiser_KillTracker->setText(KillTrackerText);
}

void MainMenu::ToMainMenu()
{
    SaveGame();
    SetPage(0);
}

void  MainMenu::Exit()
{
    SaveGame();
    QApplication::quit();
}