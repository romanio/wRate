#include "WellSquareCloseFractureWidget.h"
#include <QAbstractTableModel>
#include <QStandardItemModel>
#include <QClipboard>
#include <QShortcut>

WellSquareCloseFractureWidget::WellSquareCloseFractureWidget(QWidget *parent)
	: QWidget(parent)
{
	ui.setupUi(this);

    QShortcut* shortcut_copy = new QShortcut(QKeySequence::Copy, ui.tableView);
    connect(shortcut_copy, &QShortcut::activated, this, &WellSquareCloseFractureWidget::CopyToClipboard);

    model = new WellSquareCloseFracture();

    QStandardItemModel* tableModel = new QStandardItemModel(model->tDA.size(), model->xexf.size() + 1);

    tableModel->setHeaderData(0, Qt::Horizontal, "tDA | xexf");

    model->CalculateGringarten();

    for (int iw = 0; iw < model->tDA.size(); ++iw)
    {
        QStandardItem* item = new QStandardItem(QString::number(model->tDA[iw], 'E', 2));
        item->setTextAlignment(Qt::AlignCenter);
        tableModel->setItem(iw, 0, item);
    }


    for (int it = 0; it < model->xexf.size(); ++it)
    {
        tableModel->setHeaderData(it + 1, Qt::Horizontal, QString::number(model->xexf[it]));

        for (int iw = 0; iw < model->tDA.size(); ++iw)
        {
            QStandardItem* item = new QStandardItem(QString::number(model->well_data[model->tDA.size() * it + iw], 'f', 4));
            item->setTextAlignment(Qt::AlignCenter);
            tableModel->setItem(iw, (it + 1), item);
        }
    }

    ui.tableView->setModel(tableModel);
}

void WellSquareCloseFractureWidget::CopyToClipboard()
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

WellSquareCloseFractureWidget::~WellSquareCloseFractureWidget()
{}

