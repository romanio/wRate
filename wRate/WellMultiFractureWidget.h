#pragma once

#include <QWidget>
#include <QStandardItemModel>
#include <QPainter>

#include "ui_WellMultiFractureWidget.h"
#include "WellMultiFracture.h"

class WellMultiFractureWidget : public QWidget
{
	Q_OBJECT

public:
	WellMultiFractureWidget(QWidget *parent = nullptr);
	~WellMultiFractureWidget();
private:
	Ui::WellMultiFractureWidgetClass ui;
	QStandardItemModel* dataModel = nullptr;
	WellMultiFracture* model = nullptr;
};

