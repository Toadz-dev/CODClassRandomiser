#pragma once

#include <QWidget>
#include "ui_PlayerListWidget.h"


class PlayerListWidget : public QWidget
{
	Q_OBJECT

public:
	PlayerListWidget(QWidget *parent = nullptr);
	~PlayerListWidget();

	int PlayerNumber;
	void SetPlayerNumber(int);
	int GetPlayerNumber();
	void SetIsLoading(bool);
	void OpenNewPlayerDialog();


	QString PlayerName;
	QString GetPlayerName();

	int PlayerLevel;
	int GetPlayerLevel();
	void AddLevel();

signals:
	void RemoveThis(int);

public slots:
	void SetPlayerName(QString);
	void SetPlayerLevel(int);
	
	
private:
	Ui::PlayerListWidgetClass ui;
	bool IsLoading{0};
	private slots:
	void RemoveButtonClicked();
	void LevelUpButtonClicked();
	void RemoveMe();
};

