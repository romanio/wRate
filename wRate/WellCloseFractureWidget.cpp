#include "WellCloseFractureWidget.h"
#include "WellCloseFracture.h"
#include <QLineSeries>
#include <QLogValueAxis>
#include <QStandardItemModel>
#include <QClipboard>
#include <QShortcut>

constexpr double PI = 3.14159265358979323846;

WellCloseFractureWidget::WellCloseFractureWidget(QWidget* parent)
	: QWidget(parent)
{
	ui.setupUi(this);

	QShortcut* shortcut_copy = new QShortcut(QKeySequence::Copy, ui.tableView);
	connect(shortcut_copy, &QShortcut::activated, this, &WellCloseFractureWidget::CopyToClipboard);

	model = new WellCloseFracture();

	ui.boxStyleList->addItem("Qt");
	ui.boxStyleList->addItem("Primary Colors");
	ui.boxStyleList->addItem("Digia");
	ui.boxStyleList->addItem("Stone Moss");
	ui.boxStyleList->addItem("Army Blue");
	ui.boxStyleList->addItem("Retro");
	ui.boxStyleList->addItem("Ebony");
	ui.boxStyleList->addItem("Isabelle");
	ui.boxStyleList->setCurrentIndex(3);

	ui.boxDotStyle->addItem("Sphere");
	ui.boxDotStyle->addItem("Cube");
	ui.boxDotStyle->addItem("Point");
	ui.boxDotStyle->setCurrentIndex(0);

	m_scatterGraph = new Q3DScatter();

	QScatter3DSeries* series = new QScatter3DSeries;
	QScatterDataArray data;
	data << QVector3D(0.5f, 0.5f, 0.5f) << QVector3D(-0.3f, -0.5f, -0.4f) << QVector3D(0.0f, -0.3f, 0.2f);
	series->setMesh(QAbstract3DSeries::MeshPoint);

	series->dataProxy()->addItems(data);

	m_scatterGraph->activeTheme()->setType(Q3DTheme::ThemeStoneMoss);
	m_scatterGraph->setShadowQuality(QAbstract3DGraph::ShadowQualityNone);
	m_scatterGraph->activeTheme()->setBackgroundEnabled(false);
	m_scatterGraph->scene()->activeCamera()->setCameraPreset(Q3DCamera::CameraPresetFront);
	m_scatterGraph->addSeries(series);

	QWidget* m_container = QWidget::createWindowContainer(m_scatterGraph, ui.widget);
	m_container->setFocusPolicy(Qt::StrongFocus);
	QVBoxLayout* layout = new QVBoxLayout(this);
	layout->addWidget(m_container);
	ui.widget->setLayout(layout);

	m_chart = new QChart();
	//m_chart->setTitle("Unform flux to Fracture in Closed Reservoir");
	m_chart->legend()->hide();
	
	m_series = new QLineSeries();

	QList<QPointF> data_series;

	for (int iw = 0; iw < 360; iw++) {
		qreal x = 1 * 20 + iw;
		data_series.append(QPointF(iw, 10 + 1000 * qSin(qDegreesToRadians(x))));
	}

	m_series->append(data_series);
	m_chart->addSeries(m_series);

	m_chart->setTheme(QChart::ChartThemeBrownSand);
	m_chart->createDefaultAxes();
	
	m_chart->axes(Qt::Horizontal).at(0)->setTitleText("t, s");
	m_chart->axes(Qt::Vertical).at(0)->setTitleText("bottom hole pressure, bar");

	ui.graphicsView->setRenderHint(QPainter::Antialiasing);
	ui.graphicsView->setChart(m_chart);

	ui.graphicsView->setRubberBand(QChartView::RectangleRubberBand);

	connect(ui.pushButton, &QPushButton::clicked, this, &WellCloseFractureWidget::CalculateFieldPressure);
	connect(ui.boxDotStyle, &QComboBox::currentIndexChanged, this, &WellCloseFractureWidget::changeDotStyle);
	connect(ui.boxStyleList, &QComboBox::currentIndexChanged, this, &WellCloseFractureWidget::changeTheme);
}

void WellCloseFractureWidget::CalculateFieldPressure()
{
	qDebug() << "CalculateFieldPressure";

	model->xe = ui.boxXe->value();
	model->ye = ui.boxYe->value();
	model->xw = ui.boxXw->value();
	model->yw = ui.boxYw->value();
	model->xf = ui.boxXf->value();

	model->k = ui.boxK->value();
	model->h = ui.boxH->value();
	model->q = ui.boxQ->value();
	model->m = ui.boxM->value();
	model->ct = ui.boxCt->value();
	model->mu = ui.boxMu->value();
	model->B = ui.boxB->value();
	model->T = ui.boxT->value();

	model->CalculateFieldPressure();

	auto* dataArray = new QScatterDataArray;
	dataArray->reserve(model->NX * model->NY);

	for (int ix = 0; ix < model->NX; ++ix)
	{
		for (int iy = 0; iy < model->NY; ++iy)
		{
			const float x = ix * model->dx;
			const float y = iy * model->dy;
			const float z = model->field_data[iy * model->NX + ix];
			dataArray->append(QScatterDataItem({ x, z, y }));
		}
	}
	m_scatterGraph->seriesList().at(0)->dataProxy()->resetArray(dataArray);

	// Calc

	model->CalculateWellPressure();

	QStandardItemModel* tableModel = new QStandardItemModel(model->well_t.size(), 4);

	tableModel->setHeaderData(0, Qt::Horizontal, "t, s");
	tableModel->setHeaderData(1, Qt::Horizontal, "tDA");
	tableModel->setHeaderData(2, Qt::Horizontal, "pw, bar");
	tableModel->setHeaderData(3, Qt::Horizontal, "pwD");

	for (int iw = 0; iw < model->well_t.size(); ++iw)
	{
		QStandardItem* item1 = new QStandardItem(QString::number(model->well_t[iw], 'E', 2));
		item1->setTextAlignment(Qt::AlignCenter);
		tableModel->setItem(iw, 0, item1);

		QStandardItem* item2 = new QStandardItem(QString::number(
			model->well_t[iw] * model->eta / (model->xe * model->ye), 'E', 2));
		item2->setTextAlignment(Qt::AlignCenter);
		tableModel->setItem(iw, 1, item2);

		QStandardItem* item3 = new QStandardItem(QString::number(model->well_pw[iw], 'f', 4));
		item3->setTextAlignment(Qt::AlignCenter);
		tableModel->setItem(iw, 2, item3);

		QStandardItem* item4 = new QStandardItem(QString::number(
			2 * PI * 0.986923e-15 * model->k * model->h * 1e5 * model->well_pw[iw] / (model->mu * 1e-3 * model->q / 86400),
			'E', 2));
		item4->setTextAlignment(Qt::AlignCenter);
		tableModel->setItem(iw, 3, item4);

	}

	ui.tableView->setModel(tableModel);

	//

	QList<QPointF> data;

	for (int iw = 0; iw < model->well_t.size(); ++iw)
	{
		data.append(QPointF(model->well_t[iw], model->well_pw[iw]));
	}

	m_series->clear();
	*m_series << data;
	
	//m_chart->createDefaultAxes();

	m_chart->axes(Qt::Vertical).first()->setRange(0, model->well_pw[model->well_pw.size() - 1] * 1.05);
	m_chart->axes(Qt::Horizontal).first()->setRange(0, model->well_t[model->well_t.size() - 1] * 1.05);

}

void WellCloseFractureWidget::changeTheme(int theme)
{
	Q3DTheme* currentTheme = m_scatterGraph->activeTheme();
	currentTheme->setType(Q3DTheme::Theme(theme));
}

void WellCloseFractureWidget::changeDotStyle(int style)
{
	if (style == 0)
	{
		m_scatterGraph->seriesList().at(0)->setMesh(QAbstract3DSeries::MeshSphere);
	}
	if (style == 1)
	{
		m_scatterGraph->seriesList().at(0)->setMesh(QAbstract3DSeries::MeshCube);
	}
	if (style == 2)
	{
		m_scatterGraph->seriesList().at(0)->setMesh(QAbstract3DSeries::MeshPoint);
	}
}

void WellCloseFractureWidget::CopyToClipboard()
{
	auto selection = ui.tableView->selectionModel();

	if (!selection || !selection->hasSelection()) return;

	// Get sorted list of selected indexes

	QModelIndexList indexes = selection->selectedIndexes();
	std::sort(indexes.begin(), indexes.end(), [](const QModelIndex& a, const QModelIndex& b) {
		if (a.row() != b.row()) return a.row() < b.row();
		return a.column() < b.column();
		});

	QString copiedText;
	for (int i = 0; i < indexes.size(); ++i) {
		QModelIndex current = indexes.at(i);
		copiedText += current.data(Qt::DisplayRole).toString();

		if (i + 1 < indexes.size()) {
			QModelIndex next = indexes.at(i + 1);
			if (next.row() != current.row()) {
				copiedText += "\n"; // New row
			}
			else {
				copiedText += "\t"; // Next column in same row
			}
		}
	}

	QApplication::clipboard()->setText(copiedText);
}


WellCloseFractureWidget::~WellCloseFractureWidget()
{}

