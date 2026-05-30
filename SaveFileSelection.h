#pragma once

#include <QDialog>
#include "ui_SaveFileSelection.h"
#include "MainMenu.h"
#include <filesystem>
#include <string>
namespace fs = std::filesystem;

class SaveFileSelection : public QDialog
{
	Q_OBJECT

public:
	SaveFileSelection(QWidget *parent = nullptr);
	~SaveFileSelection();
	void SetFileName(QString);
signals:
	void ChosenSaveSlot(fs::path);

private:
	Ui::SaveFileSelectionClass ui;
	QString FileName;
	std::vector <fs::path> SavePathList;
private slots:
	void ClickedSave1();
	void ClickedSave2();
	void ClickedSave3();
};

