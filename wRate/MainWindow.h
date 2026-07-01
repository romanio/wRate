#pragma once

#include <QMainWindow>
#include "ui_MainWindow.h"

class MainWindow : public QMainWindow
{
	Q_OBJECT

public:
	MainWindow(QWidget* parent = nullptr);
	~MainWindow();

public slots:
	void OnActionVerticalFractureCloseReservoir();
	void OnActionVerticalFractureSquareCloseReservoir();
	void OnActionVerticalFractureInfinityReservoir();
	void OnActionHFUnformFluxInfinityReservoir();

private:
	Ui::MainWindow* ui;
	QWidget* activeWidget = nullptr;

protected:
	bool eventFilter(QObject* object, QEvent* event) override;

};