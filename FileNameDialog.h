#pragma once

#include <QDialog>
#include "ui_FileNameDialog.h"
#include "SaveFileSelection.h"

class FileNameDialog : public QDialog
{
	Q_OBJECT

public:
	FileNameDialog(QWidget *parent = nullptr);
	~FileNameDialog();
signals:
	void ForceClosed();
	void SendName(QString);

private:
	Ui::FileNameDialogClass ui;
	bool InfoSubmitted;
private slots:
	void ConfirmClicked();
};

