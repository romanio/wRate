#pragma once

#include <QWidget>
#include "ui_WellFractureWidget.h"
#include "WellFracture.h"

class WellFractureWidget : public QWidget
{
	Q_OBJECT

public:
	WellFractureWidget(QWidget *parent = nullptr);
	~WellFractureWidget();

private:
	Ui::WellFractureWidgetClass ui;
	WellFracture* model;

public slots:
	void CopyToClipboard();
};

