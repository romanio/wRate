#pragma once

#include <QWidget>
#include "ui_WellSquareCloseFractureWidget.h"
#include "WellSquareCloseFracture.h"

class WellSquareCloseFractureWidget : public QWidget
{
	Q_OBJECT

public:
	WellSquareCloseFractureWidget(QWidget *parent = nullptr);
	~WellSquareCloseFractureWidget();

public slots:
	void CopyToClipboard();


private:
	Ui::WellSquareCloseFractureWidget ui;
	WellSquareCloseFracture* model = nullptr;
};

