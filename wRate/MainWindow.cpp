#include "MainWindow.h"
#include "WellSquareCloseFractureWidget.h"
#include "WellCloseFractureWidget.h"
#include "WellFractureWidget.h"
#include "WellMultiFractureWidget.h"
#include <QDebug>
#include <QMainWindow>
#include <QClipboard>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent)
{
	ui = new Ui::MainWindow();

	ui->setupUi(this);
	ui->widget->installEventFilter(this);

	connect(ui->actionVerticalFractureSquareCloseReservoir, &QAction::triggered, this, &MainWindow::OnActionVerticalFractureSquareCloseReservoir);
	connect(ui->actionVerticalFractureCloseReservoir, &QAction::triggered, this, &MainWindow::OnActionVerticalFractureCloseReservoir);
	connect(ui->actionVerticalFractreInfinityReservoir, &QAction::triggered, this, &MainWindow::OnActionVerticalFractureInfinityReservoir);
	connect(ui->actionMFInfinityReservoirUnformFlux, &QAction::triggered, this, &MainWindow::OnActionHFUnformFluxInfinityReservoir);
}
		
void MainWindow::OnActionHFUnformFluxInfinityReservoir()
{
	qDebug() << "Here";
	if (activeWidget)
	{
		activeWidget->setVisible(false);
		activeWidget->deleteLater();
	}

	activeWidget = new WellMultiFractureWidget(ui->widget);
	activeWidget->setVisible(true);
	activeWidget->resize(ui->widget->size());
}

void MainWindow::OnActionVerticalFractureCloseReservoir()
{
	if (activeWidget)
	{
		activeWidget->setVisible(false);
		activeWidget->deleteLater();
	}

	activeWidget = new WellCloseFractureWidget(ui->widget);
	activeWidget->setVisible(true);
	activeWidget->resize(ui->widget->size());
}

void MainWindow::OnActionVerticalFractureSquareCloseReservoir()
{
	if (activeWidget)
	{
		activeWidget->setVisible(false);
		activeWidget->deleteLater();
	}

	activeWidget = new WellSquareCloseFractureWidget(ui->widget);
	activeWidget->setVisible(true);
	activeWidget->resize(ui->widget->size());
}

void MainWindow::OnActionVerticalFractureInfinityReservoir()
{
	if (activeWidget)
	{
		activeWidget->setVisible(false);
		activeWidget->deleteLater();
	}

	activeWidget = new WellFractureWidget(ui->widget);
	activeWidget->setVisible(true);
	activeWidget->resize(ui->widget->size());
}


bool MainWindow::eventFilter(QObject* object, QEvent* event)
{
	if (event->type() == QEvent::Resize && activeWidget && ui->widget)
	{
		activeWidget->resize(ui->widget->size());
	}
	return QObject::eventFilter(object, event);
}


MainWindow::~MainWindow()
{
	delete ui;
}
