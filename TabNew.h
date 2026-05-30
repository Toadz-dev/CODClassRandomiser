#pragma once

#include <QWidget>
#include "ui_TabNew.h"
#include "PlayerListWidget.h"
#include <QFile>
#include <filesystem>
#include <map>
#include <vector>
#include<random>
namespace fs = std::filesystem;


class TabNew : public QWidget
{
	Q_OBJECT

public:
	TabNew(QWidget *parent = nullptr);
	~TabNew();
	void LinkPlayerPtr(PlayerListWidget*);
	void SetLevel(int);
	void SetPrimary(QString);
	void SetStreaks(QString, QString, QString);
	void Randomise();
	int GetKillGoalTotal();
signals:
	int SendLevelUp(int);
private:
	PlayerListWidget* LinkedPlayer;
	Ui::TabNewClass ui;
	void ParseCODDataFile(fs::path);
	std::map < QString, QString > GunTypeMap;
	QStringList StreakList;
	int KillGoalTotal{1};
private slots:
	void LevelUpClicked();
};

