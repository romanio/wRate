#include "WellMultiFractureWidget.h"

WellMultiFractureWidget::WellMultiFractureWidget(QWidget* parent)
    : QWidget(parent)
{
    ui.setupUi(this);

    model = new WellMultiFracture();
    /*
    // 1. Создаем модель и заполняем заголовки
    QStandardItemModel* model = new QStandardItemModel(0, 4, this);
    model->setHorizontalHeaderLabels({ "X1", "Y1", "X2", "Y2" });

    // Добавим тестовую линию (из точки 10,10 в точку 200,150)
    model->appendRow({ new QStandardItem("10"), new QStandardItem("10"),
                       new QStandardItem("200"), new QStandardItem("150") });

    // 2. Создаем таблицу для отображения и редактирования данных
    QTableView* tableView = new QTableView(this);
    tableView->setModel(model);
    ui.horizontalLayout->addWidget(tableView);

    if (dataModel) {
        connect(dataModel, &QStandardItemModel::dataChanged, this, QOverload<>::of(&QWidget::update));
    }

    // 3. Создаем наш виджет для отрисовки линий
    LineDrawingWidget* drawingWidget = new LineDrawingWidget(model, this);
    drawingWidget->setMinimumHeight(300); // Задаем размер области рисования
    ui.horizontalLayout->addWidget(drawingWidget);
    */
}

   
 WellMultiFractureWidget::~WellMultiFractureWidget()
 { }

