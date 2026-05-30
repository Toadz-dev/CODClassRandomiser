#pragma once

#include <QWidget>
#include "ui_KillResultWidget.h"

class KillResultWidget : public QWidget
{
	Q_OBJECT

public:
	KillResultWidget(QWidget *parent = nullptr);
	~KillResultWidget();
	void SetName(QString);
	int GetKills();

private:
	Ui::KillResultWidgetClass ui;


};

