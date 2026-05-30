#include "PlayerListWidget.h"
#include "PlayerAddDialog.h"
#include <QMessageBox>

PlayerListWidget::PlayerListWidget(QWidget *parent)
	: QWidget(parent)
{
	ui.setupUi(this);
	connect(ui.pushButton_RemovePlayerList, SIGNAL(clicked()), this, SLOT(RemoveButtonClicked()));
	connect(ui.pushButton_LevelUp, SIGNAL(clicked()), this, SLOT(LevelUpButtonClicked()));
}

PlayerListWidget::~PlayerListWidget()
{}


/*
 Getters n Setters for Number(widget),Name and Level.
*/
void PlayerListWidget::SetPlayerNumber(int Number)
{
	PlayerNumber = Number;
}

int PlayerListWidget::GetPlayerNumber()
{
	return PlayerNumber;
}

void PlayerListWidget::SetIsLoading(bool State)
{
	IsLoading = State;
}

void PlayerListWidget::OpenNewPlayerDialog()
{
	PlayerAddDialog* InfoWindow = new PlayerAddDialog;
	InfoWindow->setModal(true);
	InfoWindow->show();
	InfoWindow->setAttribute(Qt::WA_DeleteOnClose, true);

	connect(InfoWindow, SIGNAL(SendName(QString)), this, SLOT(SetPlayerName(QString)));
	connect(InfoWindow, SIGNAL(SendLevel(int)), this, SLOT(SetPlayerLevel(int)));
	connect(InfoWindow, SIGNAL(ForceClosed()), this, SLOT(RemoveMe()));
}

void PlayerListWidget::SetPlayerName(QString Name)
{
	PlayerName = Name;
	ui.label_Name->setText(Name);
}

QString PlayerListWidget::GetPlayerName()
{
	return PlayerName;
}

void PlayerListWidget::SetPlayerLevel(int Level)
{
	PlayerLevel = Level;
	ui.label_Level->setText("Lv. " + QString::fromStdString(std::to_string(Level)));
	
}

void PlayerListWidget::RemoveMe()
{
	emit RemoveThis(PlayerNumber);
	this->close();
}

int PlayerListWidget::GetPlayerLevel()
{
	return PlayerLevel;
}

void PlayerListWidget::AddLevel()
{
	LevelUpButtonClicked();
}

/*
	Slot functions for the two buttons
*/

void PlayerListWidget::LevelUpButtonClicked()
{
	if (PlayerLevel < 55)
		SetPlayerLevel(PlayerLevel + 1);
	else
		QMessageBox::warning(this, "Cannot Level Up", "Maximum level  is 55, you cannot level up this player further!");
}

void PlayerListWidget::RemoveButtonClicked()
{
	QMessageBox::StandardButton Confirm;
	Confirm = QMessageBox::question(this, "Delete Confirmation", "Remove this player?", QMessageBox::Yes | QMessageBox::No);
	if (Confirm == QMessageBox::Yes) {
		RemoveMe();
	}
}
