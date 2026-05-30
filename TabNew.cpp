#include "TabNew.h"
#include<QMessagebox>
TabNew::TabNew(QWidget *parent)
	: QWidget(parent)
{
	ui.setupUi(this);
	connect(ui.pushButtonLevelUp, SIGNAL(clicked()), this, SLOT(LevelUpClicked()));
}

TabNew::~TabNew()
{}

void TabNew::LinkPlayerPtr(PlayerListWidget* Player)
{
	LinkedPlayer = Player;
}

void TabNew::SetLevel(int Level)
{
	ui.label_PlayerLevel->setText(QString::fromStdString(std::to_string(Level)));
}

void TabNew::SetPrimary(QString Gun)
{
	ui.label_RandomPrimary->setText(Gun);
}

void TabNew::SetStreaks(QString S1, QString S2, QString S3)
{
	ui.label_Streak1->setText(S1);
	ui.label_Streak2->setText(S2);
	ui.label_Streak3->setText(S3);
}

void TabNew::Randomise()
{
	//reset unique gun and streak list
	ParseCODDataFile("./GunStreakData/BO7CSV.txt");

	//init str for RandGun name and RandStreak name
	QString RandomisedGun{};
	QStringList RandomStreaks{};

	//init and fill type list, init gun list
	QStringList GunTypeList{};
	QStringList GunList{};

	for (auto GunType : GunTypeMap)
	{
		if (!GunTypeList.contains(GunType.second))
			GunTypeList.append(GunType.second);
	}


	//init rng for type rando
	std::random_device RNG;

	std::uniform_int_distribution<int> distGunType(1, GunTypeList.size());

	//rando gun type from List
	QString GunType = GunTypeList[distGunType(RNG) - 1];

	//rando kills based on gun type
	int MinKills{ 0 };
	int MaxKills{ 0 };

	//set up min and max for each gun type
	if (GunType == "Assault Rifle")
	{
		MinKills = 40;
		MaxKills = 60;
	}
	else if (GunType == "Submachine Gun")
	{
		MinKills = 40;
		MaxKills = 60;
	}
	else if (GunType == "Light Machine Gun")
	{
		MinKills = 30;
		MaxKills = 60;
	}
	else if (GunType == "Pistol")
	{
		MinKills = 25;
		MaxKills = 45;
	}
	else if (GunType == "Marksman Rifle")
	{
		MinKills = 25;
		MaxKills = 55;
	}
	else if (GunType == "Shotgun")
	{
		MinKills = 25;
		MaxKills = 45;
	}
	else if (GunType == "Launcher")
	{
		MinKills = 20;
		MaxKills = 40;
	}
	else if (GunType == "Melee")
	{
		MinKills = 20;
		MaxKills = 40;
	}
	else if (GunType == "Sniper Rifle")
	{
		MinKills = 20;
		MaxKills = 40;
	}
	else if (GunType == "Special")
	{
		MinKills = 30;
		MaxKills = 45;
	}

	//init rng, pick amount and set
	std::uniform_int_distribution<int> distKillAmount(MinKills, MaxKills);
	KillGoalTotal = distKillAmount(RNG);
		

	//find all guns from map of that type into list
	for (auto MapPair : GunTypeMap)
	{
		if (MapPair.second == GunType)
			GunList.append(MapPair.first);
	}

	//rando gun from list
	std::uniform_int_distribution<int> distGun(1, GunList.size());
	RandomisedGun = GunList[distGun(RNG) - 1];
	SetPrimary(RandomisedGun);

	//init rng for streaks, pick 3
	
	for (int i{ 0 }; i < 3; i++)
	{
		std::uniform_int_distribution<int> distStreak(1, StreakList.size() - i);
		int StreakPosition = distStreak(RNG) - 1;
		RandomStreaks.append(StreakList[StreakPosition]);
		StreakList.remove(StreakPosition);
	}
	SetStreaks(RandomStreaks[0], RandomStreaks[1], RandomStreaks[2]);
}

int TabNew::GetKillGoalTotal()
{
	return KillGoalTotal;
}

void TabNew::ParseCODDataFile(fs::path FilePath)
{
	//clear any changes caused by the rando
	GunTypeMap.clear();
	StreakList.clear();

	//open data file and read all into in
	QFile DataCSVFile(FilePath);
	if (!DataCSVFile.open(QFile::ReadOnly | QFile::Text))
		QMessageBox::warning(this, "Error loading save", "File not found or unable to be opened.");
	QTextStream in(&DataCSVFile);
	QString FileText = in.readAll();

	//split into CSV lines ready for mapping
	QStringList GunList = FileText.split("\nStreaks")[0].split("Guns\n")[1].split("\n");      
	QStringList StreakLevelList = FileText.split("Streaks\n")[1].split("\n");

	//for loop to map guns to types and make streak list, excluding high level ones
	for (auto Line : GunList)
	{
		if (Line.split(",")[2].toInt() < LinkedPlayer->GetPlayerLevel())
		{
			GunTypeMap.insert({ Line.split(",")[0],Line.split(",")[1] });
		}
	}
	for (auto Line : StreakLevelList)
	{
		if (Line.split(",")[1].toInt() < LinkedPlayer->GetPlayerLevel())
		{
			StreakList.push_back(Line.split(",")[0]);
		}
	}
}

void TabNew::LevelUpClicked()
{
	LinkedPlayer->AddLevel();
	SetLevel(LinkedPlayer->GetPlayerLevel());
}
