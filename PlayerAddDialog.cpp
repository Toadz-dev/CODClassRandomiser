#include "PlayerAddDialog.h"
#include "MainMenu.h"
#include <qmessagebox.h>


PlayerAddDialog::PlayerAddDialog(QWidget *parent)
	: QDialog(parent)
{
	ui.setupUi(this);
	for(int i=0;i<=55;i++)
		ui.comboBox_PlayerLevel->addItem(QString::fromStdString(std::to_string(i)));
	connect(ui.pushButton_AddPlayerDialogDone, SIGNAL(clicked()), this, SLOT(DialogDoneClicked()));
	InfoSubmitted = 0;


}

PlayerAddDialog::~PlayerAddDialog()
{
	if (!InfoSubmitted)
		emit ForceClosed();
}

void PlayerAddDialog::DialogDoneClicked()
{
	QString Name = ui.lineEdit_PlayerName->text();
	int Level = ui.comboBox_PlayerLevel->currentText().toInt();
	if ( Name != "" && Level != 0)
	{
		//close window,emit add widget,emit name and level
		emit SendLevel(Level);
		emit SendName(Name);
		this->close();
		InfoSubmitted = 1;
		//debug
	}
	else
	{
		QMessageBox::warning(this, "", "Please fill in the player name and level!");
	}
}