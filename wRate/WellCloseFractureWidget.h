#pragma once

#include <QWidget>
#include <Q3DScatter>
#include <QChart>
#include <QLineSeries>

#include "ui_WellCloseFractureWidget.h"
#include "WellCloseFracture.h"

class WellCloseFractureWidget : public QWidget
{
	Q_OBJECT

public:
	WellCloseFractureWidget(QWidget *parent = nullptr);
	~WellCloseFractureWidget();

private slots:
	void CalculateFieldPressure();
	void changeTheme(int theme);
	void changeDotStyle(int style);
	void CopyToClipboard();

private:
	Ui::WellCloseFractureWidget ui;
	Q3DScatter* m_scatterGraph = nullptr;
	WellCloseFracture* model;

	QChart* m_chart = nullptr;
	QLineSeries* m_series = nullptr;
};

