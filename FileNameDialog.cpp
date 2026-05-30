#include "FileNameDialog.h"
#include <qmessagebox.h>

FileNameDialog::FileNameDialog(QWidget *parent)
	: QDialog(parent)
{
	ui.setupUi(this);
	connect(ui.pushButton_ConfirmName, SIGNAL(clicked()), this, SLOT(ConfirmClicked()));
	InfoSubmitted = 0;
}

FileNameDialog::~FileNameDialog()
{
	if (!InfoSubmitted)
		emit ForceClosed();
}

void FileNameDialog::ConfirmClicked()
{
	QString Name = ui.lineEdit_InputtedName->text();
	if (Name != "")
	{
		InfoSubmitted = 1;
		emit SendName(Name);
		this->close();
	}
	else
		QMessageBox::warning(this, "", "Please fill in the new save name!");
}