#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_SecondStructuresProjectMoisesCalderon.h"
#include <QList>
#include <QPair>


class QGraphicsScene;
class MapView;
class GraphModel;
class MapGraphics;
class QPointF;

class SecondStructuresProjectMoisesCalderon : public QMainWindow {
	Q_OBJECT

public:
	explicit SecondStructuresProjectMoisesCalderon(QWidget* parent = NULL);
	~SecondStructuresProjectMoisesCalderon();

private:
	Ui::SecondStructuresProjectMoisesCalderonClass ui;
	QGraphicsScene* scene_;
	MapView* mapView_;
	GraphModel* model_;
	MapGraphics* gfx_;
	bool placingStation_;
	QString pendingId_;
	QString pendingName_;
	void setupMap();
	void setupTables();
	void refreshStationsTable();
	void refreshConnectionsTable();
	void addStationArmedClick(const QPointF& p);
	void onAddStationClicked();
	void onAddConnectionClicked();
	void clearHighlights();
	void onSearchStationClicked();
	void onDeleteStationClicked();
	void onSearchConnectionClicked();
	void onDeleteConnectionClicked();
	void onStationsRowClicked(int row);
	void onConnectionsRowClicked(int row);
	void onRunAlgorithmClicked();
	void syncAlgorithmCombos();
	void loadFromFiles();
	void saveToFiles();
	void redrawAllFromModel();
	void closeEvent(QCloseEvent* event) override;
	void populateCIConnectionsTable();
	QList<QPair<QString, QString>> selectedEdgesFromCITable() const;
	void setupClosuresIncidentsTab();
	void on_btnCloseSelected_clicked();
	void on_btnOpenSelected_clicked();
	void on_btnApplyIncident_clicked();
	void on_btnClearIncident_clicked();
	void onCleanClicked();

};
