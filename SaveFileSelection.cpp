#include "SaveFileSelection.h"
#include <QMessagebox>

std::vector <fs::path> SavePathList;
SaveFileSelection::SaveFileSelection(QWidget *parent)
	: QDialog(parent)
{
	ui.setupUi(this);
	
	std::vector <QString> SaveNameList;
	std::string Path = "./Save Data/";
		for ( auto& SavePath : fs::directory_iterator(Path))
		{
			/*QMessageBox::information(this, "", QString::fromStdString(SavePath.path().string()));*/
			SavePathList.push_back(SavePath.path());
			QString Name = QString::fromStdString(SavePath.path().string().substr(12,SavePath.path().string().length()-16));
			SaveNameList.push_back(Name);
		}
	ui.pushButton_Save1->setText(SaveNameList[0]);
	ui.pushButton_Save2->setText(SaveNameList[1]);
	ui.pushButton_Save3->setText(SaveNameList[2]);
	connect(ui.pushButton_Save1, SIGNAL(clicked()), this, SLOT(ClickedSave1()));
	connect(ui.pushButton_Save2, SIGNAL(clicked()), this, SLOT(ClickedSave2()));
	connect(ui.pushButton_Save3, SIGNAL(clicked()), this, SLOT(ClickedSave3()));
}

SaveFileSelection::~SaveFileSelection()
{}

void SaveFileSelection::SetFileName(QString InputText)
{
	FileName = InputText;
}

void SaveFileSelection::ClickedSave1()
{
	emit ChosenSaveSlot(SavePathList[0]);
	this->close();
}

void SaveFileSelection::ClickedSave2()
{
	emit ChosenSaveSlot(SavePathList[1]);
	this->close();
}

void SaveFileSelection::ClickedSave3()
{
	emit ChosenSaveSlot(SavePathList[2]);
	this->close();
}