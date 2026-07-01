#include "WellFractureWidget.h"
#include <QAbstractTableModel>
#include <QStandardItemModel>
#include <QClipboard>
#include <QShortcut>

WellFractureWidget::WellFractureWidget(QWidget *parent)
	: QWidget(parent)
{
	ui.setupUi(this);

	QShortcut* shortcut_copy = new QShortcut(QKeySequence::Copy, ui.tableView);
	connect(shortcut_copy, &QShortcut::activated, this, &WellFractureWidget::CopyToClipboard);

	model = new WellFracture();
	model->CalculateWellPressure();

    QStandardItemModel* tableModel = new QStandardItemModel(model->tD.size(), 2);

    tableModel->setHeaderData(0, Qt::Horizontal, "tD");
    tableModel->setHeaderData(1, Qt::Horizontal, "pD");

    for (int iw = 0; iw < model->tD.size(); ++iw)
    {
        QStandardItem* item1 = new QStandardItem(QString::number(model->tD[iw], 'E', 2));
        item1->setTextAlignment(Qt::AlignCenter);
        tableModel->setItem(iw, 0, item1);

        QStandardItem* item2 = new QStandardItem(QString::number(model->pD[iw], 'f', 4));
        item2->setTextAlignment(Qt::AlignCenter);
        tableModel->setItem(iw, 1, item2);

    }
    ui.tableView->setModel(tableModel);
}

void WellFractureWidget::CopyToClipboard()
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


WellFractureWidget::~WellFractureWidget()
{}

