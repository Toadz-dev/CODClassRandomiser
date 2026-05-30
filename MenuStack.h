#pragma once

#include <QWidget>
#include "ui_MenuStack.h"

class MenuStack : public QWidget
{
	Q_OBJECT

public:
	MenuStack(QWidget *parent = nullptr);
	~MenuStack();

private:
	Ui::MenuStackClass ui;
};

