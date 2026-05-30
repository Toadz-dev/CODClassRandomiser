#pragma once

#include <QDialog>
#include "ui_PlayerAddDialog.h"

class PlayerAddDialog : public QDialog
{
	Q_OBJECT

public:
	PlayerAddDialog(QWidget *parent = nullptr);
	~PlayerAddDialog();
	QString PlayerName;
	int PlayerLevel;
signals:
	void SendName(QString);
	void SendLevel(int);
	void ForceClosed();

private:
	Ui::PlayerAddDialogClass ui;
	bool InfoSubmitted;
private slots:
	void DialogDoneClicked();

};

