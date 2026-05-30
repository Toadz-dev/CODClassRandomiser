#pragma once

#include <QWidget>
#include "ui_PlayerClassWidget.h"

class PlayerClassWidget : public QWidget
{
	Q_OBJECT

public:
	PlayerClassWidget(QWidget *parent = nullptr);
	~PlayerClassWidget();

private:
	Ui::PlayerClassWidgetClass ui;
};

