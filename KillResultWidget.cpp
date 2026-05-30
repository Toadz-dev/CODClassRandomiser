#include "KillResultWidget.h"
#include <QIntValidator>


KillResultWidget::KillResultWidget(QWidget *parent)
	: QWidget(parent)
{
	ui.setupUi(this);
	QValidator* Validator = new QIntValidator(0, 999, this);	
	ui.lineEdit_EnteredKills->setValidator(Validator);
}

KillResultWidget::~KillResultWidget()
{}

void KillResultWidget::SetName(QString Name)
{
	ui.label_PlayerName->setText(Name);
}

int KillResultWidget::GetKills()
{
	return ui.lineEdit_EnteredKills->text().toInt();
}

