#include "SecondStructuresProjectMoisesCalderon.h"
#include "ui_SecondStructuresProjectMoisesCalderon.h"

#include <QGraphicsScene>
#include <QScrollArea>
#include <QMessageBox>
#include <QHeaderView>
#include <QTableWidgetItem>
#include <QStringList>
#include <QPointF>
#include <QPixmap>
#include <QColor>
#include <QVariant>
#include <QCoreApplication>
#include <QDir>
#include <QCloseEvent>
#include <QTableWidget>
#include <QTableWidgetSelectionRange>
#include <QComboBox>
#include <QDoubleSpinBox>

#include <QList>
#include <QPair>
#include <QSignalBlocker>


#include "MapView.h"
#include "GraphModel.h"
#include "MapGraphics.h"
#include "Station.h"
#include "Connection.h"

#include "GraphAlgorithms.h"
#include "GraphFileIO.h"

static void highlightPath(MapGraphics* gfx, const QList<QString>& path) {
	if (!gfx) {
		return;
	}
	gfx->clearHighlights();
	for (int i = 0; i < path.size(); i++) {
		const QString id = path[i];
		gfx->highlightStation(id, QColor(255, 215, 0));
	}
	for (int i = 0; i + 1 < path.size(); i++) {
		gfx->highlightConnection(path[i], path[i + 1], QColor(30, 144, 255));
	}
}

SecondStructuresProjectMoisesCalderon::SecondStructuresProjectMoisesCalderon(QWidget* parent)
	: QMainWindow(parent),
	scene_(NULL),
	mapView_(NULL),
	model_(NULL),
	gfx_(NULL),
	placingStation_(false),
	pendingId_(),
	pendingName_()
{
	ui.setupUi(this);
	model_ = new GraphModel();
	setupMap();
	setupTables();
	connect(mapView_, &MapView::mapClicked, this, [this](const QPointF& p) {
		addStationArmedClick(p);
		});
	connect(ui.btnAddStation, &QPushButton::clicked, this, [this]() {
		onAddStationClicked();
		});
	connect(ui.btnAddConnection, &QPushButton::clicked, this, [this]() {
		onAddConnectionClicked();
		});
	connect(ui.btnSearchStation, &QPushButton::clicked, this, [this]() {
		onSearchStationClicked();
		});
	connect(ui.btnDeleteStation, &QPushButton::clicked, this, [this]() {
		onDeleteStationClicked();
		});
	connect(ui.btnSearchConnection, &QPushButton::clicked, this, [this]() {
		onSearchConnectionClicked();
		});
	connect(ui.btnDeleteConnection, &QPushButton::clicked, this, [this]() {
		onDeleteConnectionClicked();
		});
	connect(ui.tblStations, &QTableWidget::cellClicked, this,
		[this](int row, int col) { Q_UNUSED(col); onStationsRowClicked(row); });
	connect(ui.tblConnections, &QTableWidget::cellClicked, this,
		[this](int row, int col) { Q_UNUSED(col); onConnectionsRowClicked(row); });
	connect(ui.btnClean, &QPushButton::clicked, this, &SecondStructuresProjectMoisesCalderon::onCleanClicked);
	ui.btnDeleteStation->setEnabled(true);
	ui.btnSearchStation->setEnabled(true);
	ui.btnDeleteConnection->setEnabled(true);
	ui.btnSearchConnection->setEnabled(true);

	if (ui.btnRunAlgorithm) {
		connect(ui.btnRunAlgorithm, &QPushButton::clicked,
			this, &SecondStructuresProjectMoisesCalderon::onRunAlgorithmClicked);
	}
	loadFromFiles();
	setupClosuresIncidentsTab();
	syncAlgorithmCombos();
}


SecondStructuresProjectMoisesCalderon::~SecondStructuresProjectMoisesCalderon() {
	if (gfx_ != NULL) {
		delete gfx_;
		gfx_ = NULL;
	}
	if (model_ != NULL) {
		delete model_;
		model_ = NULL;
	}
	if (scene_ != NULL) {
		delete scene_;
		scene_ = NULL;
	}
}

void SecondStructuresProjectMoisesCalderon::setupMap() {
	mapView_ = new MapView(ui.verticalView);
	ui.verticalView->setWidget(mapView_);
	ui.verticalView->setWidgetResizable(true);
	scene_ = new QGraphicsScene(this);
	mapView_->setScene(scene_);
	QPixmap pix("Screenshot 2025-10-19 203948.png");
	if (!pix.isNull()) {
		scene_->addPixmap(pix);
		scene_->setSceneRect(pix.rect());
	}
	else {
		QMessageBox::warning(this, "Mapa",
			"No se pudo cargar la imagen del mapa (Screenshot 2025-10-19 203948.png).");
		scene_->setSceneRect(0, 0, 2000, 1400);
	}

	gfx_ = new MapGraphics(scene_);
}

void SecondStructuresProjectMoisesCalderon::setupTables() {
	ui.tblStations->setColumnCount(2);
	QStringList sh;
	sh << "ID" << "Name";
	ui.tblStations->setHorizontalHeaderLabels(sh);
	ui.tblStations->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
	ui.tblStations->verticalHeader()->setVisible(false);
	ui.tblStations->setSelectionBehavior(QAbstractItemView::SelectRows);
	ui.tblStations->setSelectionMode(QAbstractItemView::SingleSelection);
	ui.tblStations->setEditTriggers(QAbstractItemView::NoEditTriggers);
	ui.tblConnections->setColumnCount(3);
	QStringList ch;
	ch << "Origin" << "Destination" << "Time";
	ui.tblConnections->setHorizontalHeaderLabels(ch);
	ui.tblConnections->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
	ui.tblConnections->verticalHeader()->setVisible(false);
	ui.tblConnections->setSelectionBehavior(QAbstractItemView::SelectRows);
	ui.tblConnections->setSelectionMode(QAbstractItemView::SingleSelection);
	ui.tblConnections->setEditTriggers(QAbstractItemView::NoEditTriggers);
	ui.cbTime->clear();
	ui.cbTime->setEditable(false);
	for (int m = 1; m <= 60; m += 1) {
		ui.cbTime->addItem(QString::number(m), QVariant(m));
	}
}

void SecondStructuresProjectMoisesCalderon::refreshStationsTable() {
	ui.tblStations->setRowCount(0);

	QList<QString> keys = model_->stations().keys();
	for (int i = 0; i < keys.size(); i++) {
		const QString& id = keys[i];
		const Station* s = model_->getStation(id);
		if (s == NULL) {
			continue;
		}
		int row = ui.tblStations->rowCount();
		ui.tblStations->insertRow(row);
		ui.tblStations->setItem(row, 0, new QTableWidgetItem(s->id()));
		ui.tblStations->setItem(row, 1, new QTableWidgetItem(s->name()));
	}
}

void SecondStructuresProjectMoisesCalderon::refreshConnectionsTable() {
	ui.tblConnections->setRowCount(0);

	const QList<Connection>& list = model_->connections();
	for (int i = 0; i < list.size(); i++) {
		const Connection& c = list[i];
		int row = ui.tblConnections->rowCount();
		ui.tblConnections->insertRow(row);
		ui.tblConnections->setItem(row, 0, new QTableWidgetItem(c.originId()));
		ui.tblConnections->setItem(row, 1, new QTableWidgetItem(c.destId()));
		ui.tblConnections->setItem(row, 2, new QTableWidgetItem(QString::number(c.minutes())));
	}
}

void SecondStructuresProjectMoisesCalderon::addStationArmedClick(const QPointF& p) {
	if (!placingStation_) {
		return;
	}

	if (pendingId_.isEmpty() || pendingName_.isEmpty()) {
		placingStation_ = false;
		pendingId_.clear();
		pendingName_.clear();
		QMessageBox::warning(this, "Add Station", "Station ID and Name are required.");
		return;
	}

	if (model_->existsStation(pendingId_)) {
		placingStation_ = false;
		pendingId_.clear();
		pendingName_.clear();
		QMessageBox::warning(this, "Add Station", "Station ID already exists.");
		return;
	}

	Station s(pendingId_, pendingName_, p);
	bool okAdd = model_->addStation(s);
	if (!okAdd) {
		placingStation_ = false;
		pendingId_.clear();
		pendingName_.clear();
		QMessageBox::warning(this, "Add Station", "Could not add station (validation failed).");
		return;
	}

	gfx_->drawStation(s);
	ui.cbOrigin->addItem(s.id());
	ui.cbDestination->addItem(s.id());

	if (ui.comboAlgSource) ui.comboAlgSource->addItem(s.id());
	if (ui.comboAlgTarget) ui.comboAlgTarget->addItem(s.id());

	refreshStationsTable();

	placingStation_ = false;
	pendingId_.clear();
	pendingName_.clear();
	ui.txtStationId->clear();
	ui.txtStationName->clear();
	saveToFiles();
}

void SecondStructuresProjectMoisesCalderon::onAddStationClicked() {
	QString id = ui.txtStationId->text().trimmed();
	QString name = ui.txtStationName->text().trimmed();

	if (id.isEmpty() || name.isEmpty()) {
		QMessageBox::warning(this, "Add Station", "Please fill Station ID and Name, then click on the map.");
		return;
	}
	if (model_->existsStation(id)) {
		QMessageBox::warning(this, "Add Station", "Station ID already exists.");
		return;
	}

	pendingId_ = id;
	pendingName_ = name;
	placingStation_ = true;

	QMessageBox::information(this, "Add Station",
		QString("Click on the map to place the station \"%1\".").arg(name));
}

void SecondStructuresProjectMoisesCalderon::onAddConnectionClicked() {
	QString originId = ui.cbOrigin->currentText().trimmed();
	QString destId = ui.cbDestination->currentText().trimmed();

	if (originId.isEmpty() || destId.isEmpty()) {
		QMessageBox::warning(this, "Add Connection", "Origin and Destination are required.");
		return;
	}
	if (originId == destId) {
		QMessageBox::warning(this, "Add Connection", "Origin and Destination must be different.");
		return;
	}
	if (!model_->existsStation(originId) || !model_->existsStation(destId)) {
		QMessageBox::warning(this, "Add Connection", "Both stations must exist.");
		return;
	}

	bool okInt = false;
	int minutes = 0;

	QVariant v = ui.cbTime->currentData();
	if (v.isValid()) {
		minutes = v.toInt(&okInt);
	}
	else {
		QString timeText = ui.cbTime->currentText().trimmed();
		if (!timeText.isEmpty()) {
			minutes = timeText.toInt(&okInt);
		}
	}

	if (!okInt || minutes <= 0) {
		QMessageBox::warning(this, "Add Connection", "Time must be a positive integer.");
		return;
	}

	Connection c(originId, destId, minutes);
	bool okAdd = model_->addConnection(c);
	if (!okAdd) {
		QMessageBox::warning(this, "Add Connection", "Could not add connection (validation failed).");
		return;
	}

	const Station* a = model_->getStation(originId);
	const Station* b = model_->getStation(destId);
	if (a != NULL && b != NULL) {
		gfx_->drawConnection(c, *a, *b);
	}

	refreshConnectionsTable();
	saveToFiles();
}

void SecondStructuresProjectMoisesCalderon::clearHighlights() {
	if (gfx_ != NULL) {
		gfx_->clearHighlights();
	}
}

void SecondStructuresProjectMoisesCalderon::onSearchStationClicked() {
	QString id = ui.txtStationId->text().trimmed();
	clearHighlights();

	if (id.isEmpty()) {
		QMessageBox::information(this, "Search Station", "Enter a Station ID to search.");
		return;
	}
	if (!model_->existsStation(id)) {
		QMessageBox::information(this, "Search Station", "Station not found.");
		return;
	}

	gfx_->highlightStation(id, QColor(255, 215, 0));
}

void SecondStructuresProjectMoisesCalderon::onDeleteStationClicked() {
	QString id;
	int row = ui.tblStations->currentRow();
	if (row >= 0) {
		QTableWidgetItem* it = ui.tblStations->item(row, 0);
		if (it != NULL) id = it->text();
	}
	if (id.isEmpty()) id = ui.txtStationId->text().trimmed();

	if (id.isEmpty()) {
		QMessageBox::information(this, "Delete Station", "Select or enter a Station ID.");
		return;
	}
	if (!model_->existsStation(id)) {
		QMessageBox::information(this, "Delete Station", "Station not found.");
		return;
	}

	QList<Connection> inc = model_->connectionsFor(id);
	for (int i = 0; i < inc.size(); i++) {
		const Connection& c = inc[i];
		model_->removeConnection(c.originId(), c.destId());
		gfx_->removeConnectionGfx(c.originId(), c.destId());
	}

	model_->removeStation(id);
	gfx_->removeStationGfx(id);
	ui.cbOrigin->clear();
	ui.cbDestination->clear();
	if (ui.comboAlgSource) ui.comboAlgSource->clear();
	if (ui.comboAlgTarget) ui.comboAlgTarget->clear();

	QList<QString> keys = model_->stations().keys();
	for (int i = 0; i < keys.size(); i++) {
		ui.cbOrigin->addItem(keys[i]);
		ui.cbDestination->addItem(keys[i]);
		if (ui.comboAlgSource) ui.comboAlgSource->addItem(keys[i]);
		if (ui.comboAlgTarget) ui.comboAlgTarget->addItem(keys[i]);
	}

	refreshStationsTable();
	refreshConnectionsTable();
	saveToFiles();
}

void SecondStructuresProjectMoisesCalderon::onSearchConnectionClicked() {
	QString originId = ui.cbOrigin->currentText().trimmed();
	QString destId = ui.cbDestination->currentText().trimmed();

	clearHighlights();

	if (originId.isEmpty() || destId.isEmpty()) {
		QMessageBox::information(this, "Search Connection", "Choose origin and destination.");
		return;
	}
	if (!model_->existsStation(originId) || !model_->existsStation(destId)) {
		QMessageBox::information(this, "Search Connection", "Both stations must exist.");
		return;
	}
	if (!model_->hasConnection(originId, destId)) {
		QMessageBox::information(this, "Search Connection", "Connection not found.");
		gfx_->highlightStation(originId, QColor(100, 149, 237));
		gfx_->highlightStation(destId, QColor(100, 149, 237));
		return;
	}

	gfx_->highlightConnection(originId, destId, QColor(30, 144, 255));
	gfx_->highlightStation(originId, QColor(135, 206, 250));
	gfx_->highlightStation(destId, QColor(135, 206, 250));
}

void SecondStructuresProjectMoisesCalderon::onDeleteConnectionClicked() {
	QString originId = ui.cbOrigin->currentText().trimmed();
	QString destId = ui.cbDestination->currentText().trimmed();

	if (originId.isEmpty() || destId.isEmpty()) {
		QMessageBox::information(this, "Delete Connection", "Choose origin and destination.");
		return;
	}
	if (!model_->hasConnection(originId, destId)) {
		QMessageBox::information(this, "Delete Connection", "Connection not found.");
		return;
	}

	model_->removeConnection(originId, destId);
	gfx_->removeConnectionGfx(originId, destId);
	refreshConnectionsTable();
	saveToFiles();
}

void SecondStructuresProjectMoisesCalderon::onStationsRowClicked(int row) {
	if (row < 0) return;
	QTableWidgetItem* it = ui.tblStations->item(row, 0);
	if (it == NULL) return;

	QString id = it->text().trimmed();
	clearHighlights();
	if (model_->existsStation(id)) {
		gfx_->highlightStation(id, QColor(255, 215, 0));
	}
}

void SecondStructuresProjectMoisesCalderon::onConnectionsRowClicked(int row) {
	if (row < 0) return;
	QTableWidgetItem* itA = ui.tblConnections->item(row, 0);
	QTableWidgetItem* itB = ui.tblConnections->item(row, 1);
	if (itA == NULL || itB == NULL) return;

	QString originId = itA->text().trimmed();
	QString destId = itB->text().trimmed();

	clearHighlights();
	if (model_->hasConnection(originId, destId)) {
		gfx_->highlightConnection(originId, destId, QColor(30, 144, 255));
		gfx_->highlightStation(originId, QColor(135, 206, 250));
		gfx_->highlightStation(destId, QColor(135, 206, 250));
	}
	else {
		if (model_->existsStation(originId)) gfx_->highlightStation(originId, QColor(255, 215, 0));
		if (model_->existsStation(destId))   gfx_->highlightStation(destId, QColor(255, 215, 0));
	}
}

void SecondStructuresProjectMoisesCalderon::onRunAlgorithmClicked() {
	if (!ui.comboAlgorithmSelection) return;

	const QString alg = ui.comboAlgorithmSelection->currentText();

	const QString src = (ui.comboAlgSource ? ui.comboAlgSource->currentText().trimmed()
		: (ui.cbOrigin ? ui.cbOrigin->currentText().trimmed() : QString()));
	const QString dst = (ui.comboAlgTarget ? ui.comboAlgTarget->currentText().trimmed()
		: (ui.cbDestination ? ui.cbDestination->currentText().trimmed() : QString()));

	if (ui.txtAlgorithmOutput) ui.txtAlgorithmOutput->clear();

	if (alg.contains("BFS", Qt::CaseInsensitive)) {
		if (ui.txtAlgorithmOutput) ui.txtAlgorithmOutput->append("=== BFS (amplitud) ===");
		if (src.isEmpty()) {
			if (ui.txtAlgorithmOutput) {
				ui.txtAlgorithmOutput->append("Seleccione un origen (Source).");
				return;
			}
		}

		QList<QString> order = GraphAlgorithms::bfsOrder(model_, src);
		if (ui.txtAlgorithmOutput)
			ui.txtAlgorithmOutput->append(QString("Orden desde %1: %2").arg(src, order.join(" -> ")));

		gfx_->clearHighlights();
		for (int i = 0; i < order.size(); i++) {
			gfx_->highlightStation(order[i], QColor(255, 215, 0));
		}

		if (!dst.isEmpty()) {
			GraphAlgorithms::PathResult pr = GraphAlgorithms::bfsShortestPath(model_, src, dst);
			if (pr.reachable) {
				if (ui.txtAlgorithmOutput) {
					ui.txtAlgorithmOutput->append(
						QString("Camino (min aristas) %1 -> %2: %3").arg(src, dst, pr.path.join(" -> ")));
					ui.txtAlgorithmOutput->append(QString("Aristas: %1").arg(pr.cost));
				}
				for (int i = 0; i + 1 < pr.path.size(); i++) {
					gfx_->highlightConnection(pr.path[i], pr.path[i + 1], QColor(30, 144, 255)); // azul
				}
			}
			else {
				if (ui.txtAlgorithmOutput)
					ui.txtAlgorithmOutput->append(QString("No existe camino (direccional) de %1 a %2.").arg(src, dst));
			}
		}
		return;
	}

	if (alg.contains("DFS", Qt::CaseInsensitive)) {
		if (ui.txtAlgorithmOutput) {
			ui.txtAlgorithmOutput->append("=== DFS (profundidad) ===");
		}
		if (src.isEmpty()) {
			if (ui.txtAlgorithmOutput) {
				ui.txtAlgorithmOutput->append("Seleccione un origen (Source).");
				return;
			}
		}

		QList<QString> order = GraphAlgorithms::dfsOrder(model_, src);
		if (ui.txtAlgorithmOutput)
			ui.txtAlgorithmOutput->append(QString("Orden desde %1: %2").arg(src, order.join(" -> ")));

		gfx_->clearHighlights();
		for (int i = 0; i < order.size(); i++) gfx_->highlightStation(order[i], QColor(255, 215, 0));
		return;
	}

	if (alg.contains("Prim", Qt::CaseInsensitive)) {
		if (ui.txtAlgorithmOutput) ui.txtAlgorithmOutput->append("=== Prim (MST) ===");
		int total = 0;
		QList<GraphAlgorithms::Edge> mst = GraphAlgorithms::prim(model_, &total);

		if (mst.isEmpty()) {
			if (ui.txtAlgorithmOutput) {
				ui.txtAlgorithmOutput->append("No hay MST (grafo vacío o desconectado).");
				return;
			}
		}

		gfx_->clearHighlights();
		if (ui.txtAlgorithmOutput) {
			ui.txtAlgorithmOutput->append("Aristas del MST:");
		}
		for (int i = 0; i < mst.size(); i++) {
			const GraphAlgorithms::Edge& e = mst[i];
			if (ui.txtAlgorithmOutput)
				ui.txtAlgorithmOutput->append(QString("%1 - %2  (w=%3)").arg(e.u, e.v).arg(e.w));
			gfx_->highlightStation(e.u, QColor(255, 215, 0));
			gfx_->highlightStation(e.v, QColor(255, 215, 0));
			gfx_->highlightConnection(e.u, e.v, QColor(30, 144, 255));
			gfx_->highlightConnection(e.v, e.u, QColor(30, 144, 255));
		}
		if (ui.txtAlgorithmOutput) ui.txtAlgorithmOutput->append(QString("Peso total = %1").arg(total));
		return;
	}

	if (alg.contains("Kruskal", Qt::CaseInsensitive)) {
		if (ui.txtAlgorithmOutput) ui.txtAlgorithmOutput->append("=== Kruskal (MST) ===");
		int total = 0;
		QList<GraphAlgorithms::Edge> mst = GraphAlgorithms::kruskal(model_, &total);

		if (mst.isEmpty()) {
			if (ui.txtAlgorithmOutput) {
				ui.txtAlgorithmOutput->append("No hay MST (grafo vacío o desconectado).");
				return;
			}
		}

		gfx_->clearHighlights();
		if (ui.txtAlgorithmOutput) {
			ui.txtAlgorithmOutput->append("Aristas del MST:");
		}
		for (int i = 0; i < mst.size(); i++) {
			const GraphAlgorithms::Edge& e = mst[i];
			if (ui.txtAlgorithmOutput)
				ui.txtAlgorithmOutput->append(QString("%1 - %2  (w=%3)").arg(e.u, e.v).arg(e.w));
			gfx_->highlightStation(e.u, QColor(255, 215, 0));
			gfx_->highlightStation(e.v, QColor(255, 215, 0));
			gfx_->highlightConnection(e.u, e.v, QColor(30, 144, 255));
			gfx_->highlightConnection(e.v, e.u, QColor(30, 144, 255));
		}
		if (ui.txtAlgorithmOutput) {
			ui.txtAlgorithmOutput->append(QString("Peso total = %1").arg(total));
		}
		return;
	}

	if (alg.contains("Dijkstra", Qt::CaseInsensitive)) {
		if (ui.txtAlgorithmOutput) {
			ui.txtAlgorithmOutput->append("=== Dijkstra (camino más corto) ===");
		}
		if (src.isEmpty() || dst.isEmpty()) {
			if (ui.txtAlgorithmOutput) {
				ui.txtAlgorithmOutput->append("Seleccione origen y destino.");
				return;
			}
		}

		GraphAlgorithms::PathResult pr = GraphAlgorithms::dijkstra(model_, src, dst);
		if (!pr.reachable) { 
			if (ui.txtAlgorithmOutput) {
				ui.txtAlgorithmOutput->append(QString("No existe camino (direccional) de %1 a %2.").arg(src, dst));
				return;
			}
		}

		if (ui.txtAlgorithmOutput) {
			ui.txtAlgorithmOutput->append(QString("Camino: %1").arg(pr.path.join(" -> ")));
			ui.txtAlgorithmOutput->append(QString("Costo total = %1").arg(pr.cost));
		}
		highlightPath(gfx_, pr.path);
		return;
	}

	if (alg.contains("Floyd", Qt::CaseInsensitive)) {
		if (ui.txtAlgorithmOutput) {
			ui.txtAlgorithmOutput->append("=== Floyd-Warshall (all-pairs) ===");
		}
		if (src.isEmpty() || dst.isEmpty()) { 
			if (ui.txtAlgorithmOutput) {
				ui.txtAlgorithmOutput->append("Seleccione origen y destino."); 
				return;
			}
		}

		GraphAlgorithms::PathResult pr = GraphAlgorithms::floydWarshall(model_, src, dst);
		if (!pr.reachable) {
			if (ui.txtAlgorithmOutput) {
				ui.txtAlgorithmOutput->append(QString("No existe camino (direccional) de %1 a %2.").arg(src, dst));
				return;
			}
		}

		if (ui.txtAlgorithmOutput) {
			ui.txtAlgorithmOutput->append(QString("Camino: %1").arg(pr.path.join(" -> ")));
			ui.txtAlgorithmOutput->append(QString("Costo total = %1").arg(pr.cost));
		}
		highlightPath(gfx_, pr.path);
		return;
	}

	if (ui.txtAlgorithmOutput) ui.txtAlgorithmOutput->append("Algoritmo no reconocido.");
}



void SecondStructuresProjectMoisesCalderon::syncAlgorithmCombos() {
	if (ui.cbOrigin)        ui.cbOrigin->clear();
	if (ui.cbDestination)   ui.cbDestination->clear();
	if (ui.comboAlgSource)  ui.comboAlgSource->clear();
	if (ui.comboAlgTarget)  ui.comboAlgTarget->clear();
	if (model_ != NULL) {
		QList<QString> keys = model_->stations().keys();
		for (int i = 0; i < keys.size(); i++) {
			const QString& id = keys[i];
			if (ui.cbOrigin)      ui.cbOrigin->addItem(id);
			if (ui.cbDestination) ui.cbDestination->addItem(id);
			if (ui.comboAlgSource) ui.comboAlgSource->addItem(id);
			if (ui.comboAlgTarget) ui.comboAlgTarget->addItem(id);
		}
	}
	if (ui.cbOrigin && ui.cbOrigin->count() > 0) ui.cbOrigin->setCurrentIndex(0);
	if (ui.cbDestination && ui.cbDestination->count() > 0) ui.cbDestination->setCurrentIndex(0);
	if (ui.comboAlgSource && ui.comboAlgSource->count() > 0) ui.comboAlgSource->setCurrentIndex(0);
	if (ui.comboAlgTarget && ui.comboAlgTarget->count() > 0) ui.comboAlgTarget->setCurrentIndex(0);
}

void SecondStructuresProjectMoisesCalderon::loadFromFiles() {
	if (model_ == NULL) {
		return;
	}

	QString projectRoot = "C:/Users/Moise/source/repos/SecondStructuresProject-MoisesCalderon";

	QString stationsPath = projectRoot + "/estaciones.txt";
	QString routesPath = projectRoot + "/rutas.txt";
	QString reportPath = projectRoot + "/reportes.txt";

	auto ensureFile = [](const QString& path) {
		QFile f(path);
		if (!f.exists()) {
			if (f.open(QIODevice::WriteOnly | QIODevice::Text)) {
				f.write("# auto-created file\n");
				f.close();
			}
		}
		};
	ensureFile(stationsPath);
	ensureFile(routesPath);
	ensureFile(reportPath);

	QString msgStations, msgRoutes;
	bool okS = GraphFileIO::loadStations(stationsPath, model_, &msgStations);
	bool okR = GraphFileIO::loadRoutes(routesPath, model_, &msgRoutes);

	redrawAllFromModel();
	refreshStationsTable();
	refreshConnectionsTable();
	syncAlgorithmCombos();

	if (!okS || !okR) {
		QMessageBox::warning(this, "Load Files",
			"Error al cargar algunos datos:\n" + msgStations + "\n" + msgRoutes);
	}
}

void SecondStructuresProjectMoisesCalderon::saveToFiles() {
	if (model_ == NULL) {
		return;
	}

	QString projectRoot = "C:/Users/Moise/source/repos/SecondStructuresProject-MoisesCalderon";

	QString stationsPath = projectRoot + "/estaciones.txt";
	QString routesPath = projectRoot + "/rutas.txt";
	QString reportPath = projectRoot + "/reportes.txt";

	auto ensureFile = [](const QString& path) {
		QFile f(path);
		if (!f.exists()) {
			if (f.open(QIODevice::WriteOnly | QIODevice::Text)) {
				f.write("# auto-created file\n");
				f.close();
			}
		}
		};
	ensureFile(stationsPath);
	ensureFile(routesPath);
	ensureFile(reportPath);

	QString msgS, msgR, msgP;
	bool okS = GraphFileIO::saveStations(stationsPath, model_, &msgS);
	bool okR = GraphFileIO::saveRoutes(routesPath, model_, &msgR);
	bool okP = GraphFileIO::exportReport(reportPath, model_, &msgP);

	if (!okS || !okR || !okP) {
		QMessageBox::warning(this, "Save Files",
			"Error guardando datos en:\n" + projectRoot +
			"\n\nDetalles:\n" + msgS + "\n" + msgR + "\n" + msgP);
	}
}




void SecondStructuresProjectMoisesCalderon::redrawAllFromModel() {
	if (gfx_ == NULL || model_ == NULL) {
		return;
	}

	gfx_->clearHighlights();

	QList<QString> keys = model_->stations().keys();
	for (int i = 0; i < keys.size(); i++) {
		const Station* s = model_->getStation(keys[i]);
		if (s != NULL) {
			gfx_->drawStation(*s);
		}
	}

	const QList<Connection>& conns = model_->connections();
	for (int i = 0; i < conns.size(); i++) {
		const Connection& c = conns[i];
		const Station* a = model_->getStation(c.originId());
		const Station* b = model_->getStation(c.destId());
		if (a != NULL && b != NULL) {
			gfx_->drawConnection(c, *a, *b);
		}
	}

	for (int i = 0; i < conns.size(); i++) {
		const Connection& c = conns[i];

		if (c.isClosed()) {
			gfx_->highlightConnection(c.originId(), c.destId(), QColor(255, 0, 0));
		}
		else if (c.incidentExtra() > 0) {
			gfx_->highlightConnection(c.originId(), c.destId(), QColor(255, 165, 0));
		}
	}
}

void SecondStructuresProjectMoisesCalderon::closeEvent(QCloseEvent* event) {
	saveToFiles();
	event->accept();
}

void SecondStructuresProjectMoisesCalderon::populateCIConnectionsTable() {
	if (!ui.tblCIConnections || !model_) return;

	QTableWidget* tbl = ui.tblCIConnections;
	QSignalBlocker blocker(tbl);

	tbl->clear();
	tbl->setColumnCount(5);
	QStringList headers; headers << "From" << "To" << "BaseWeight" << "Closed" << "IncidentDelay";
	tbl->setHorizontalHeaderLabels(headers);
	tbl->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
	tbl->setSelectionBehavior(QAbstractItemView::SelectRows);
	tbl->setSelectionMode(QAbstractItemView::ExtendedSelection);
	tbl->setEditTriggers(QAbstractItemView::NoEditTriggers);
	tbl->verticalHeader()->setVisible(false);

	const QList<Connection>& edges = model_->connections();
	tbl->setRowCount(edges.size());

	for (int r = 0; r < edges.size(); r++) {
		const Connection& e = edges[r];

		QTableWidgetItem* itFrom = new QTableWidgetItem(e.originId());
		itFrom->setData(Qt::UserRole, QVariant(e.originId() + "|" + e.destId()));
		tbl->setItem(r, 0, itFrom);

		QTableWidgetItem* itTo = new QTableWidgetItem(e.destId());
		tbl->setItem(r, 1, itTo);

		QTableWidgetItem* itW = new QTableWidgetItem(QString::number(e.minutes()));
		itW->setTextAlignment(Qt::AlignCenter);
		tbl->setItem(r, 2, itW);

		QTableWidgetItem* itClosed = new QTableWidgetItem();
		Qt::ItemFlags flags = itClosed->flags();
		flags |= Qt::ItemIsUserCheckable;
		flags |= Qt::ItemIsEnabled | Qt::ItemIsSelectable;
		itClosed->setFlags(flags);
		itClosed->setCheckState(e.isClosed() ? Qt::Checked : Qt::Unchecked);
		itClosed->setTextAlignment(Qt::AlignCenter);
		tbl->setItem(r, 3, itClosed);

		QTableWidgetItem* itDelay = new QTableWidgetItem(QString::number(e.incidentExtra()));
		itDelay->setTextAlignment(Qt::AlignCenter);
		tbl->setItem(r, 4, itDelay);

		const int eff = e.minutes() + e.incidentExtra();
		const QString tip = QString("Base: %1 min\nExtra incidente: %2 min\nEfectivo: %3 min\nCerrada: %4")
			.arg(e.minutes()).arg(e.incidentExtra()).arg(eff)
			.arg(e.isClosed() ? QStringLiteral("Si") : QStringLiteral("No"));
		for (int c = 0; c < tbl->columnCount(); c++) {
			if (QTableWidgetItem* it = tbl->item(r, c)) it->setToolTip(tip);
		}

		QColor bg; bool paint = false;
		if (e.isClosed()) { 
			bg = QColor(255, 200, 200); paint = true; 
		}
		else if (e.incidentExtra() > 0) { 
			bg = QColor(255, 230, 150); paint = true;
		}

		for (int c = 0; c < tbl->columnCount(); c++) {
			if (QTableWidgetItem* it = tbl->item(r, c)) {
				it->setBackground(paint ? QBrush(bg) : QBrush());
			}
		}
	}
}

QList<QPair<QString, QString>> SecondStructuresProjectMoisesCalderon::selectedEdgesFromCITable() const {
	QList<QPair<QString, QString>> out;
	const QTableWidget* tbl = ui.tblCIConnections;
	if (!tbl) return out;

	const auto ranges = tbl->selectedRanges();
	for (const QTableWidgetSelectionRange& rg : ranges) {
		for (int r = rg.topRow(); r <= rg.bottomRow(); r++) {
			QTableWidgetItem* it = tbl->item(r, 0);
			if (!it) continue;
			const QString key = it->data(Qt::UserRole).toString();
			const int p = key.indexOf('|');
			if (p > 0) {
				out.append(qMakePair(key.left(p), key.mid(p + 1)));
			}
		}
	}
	return out;
}


void SecondStructuresProjectMoisesCalderon::setupClosuresIncidentsTab() {
	if (ui.btnCloseSelected)
		connect(ui.btnCloseSelected, &QPushButton::clicked,
			this, &SecondStructuresProjectMoisesCalderon::on_btnCloseSelected_clicked);
	if (ui.btnOpenSelected)
		connect(ui.btnOpenSelected, &QPushButton::clicked,
			this, &SecondStructuresProjectMoisesCalderon::on_btnOpenSelected_clicked);
	if (ui.btnApplyIncident)
		connect(ui.btnApplyIncident, &QPushButton::clicked,
			this, &SecondStructuresProjectMoisesCalderon::on_btnApplyIncident_clicked);
	if (ui.btnClearIncident)
		connect(ui.btnClearIncident, &QPushButton::clicked,
			this, &SecondStructuresProjectMoisesCalderon::on_btnClearIncident_clicked);

	if (ui.cbIncidentMode && ui.cbIncidentMode->count() == 0) {
		ui.cbIncidentMode->addItem("+Minutes");
		ui.cbIncidentMode->addItem("+Percent");
		ui.cbIncidentMode->addItem("Multiplier");
	}

	populateCIConnectionsTable();

	if (ui.tblCIConnections) {
		disconnect(ui.tblCIConnections, &QTableWidget::itemChanged, nullptr, nullptr);

		connect(ui.tblCIConnections, &QTableWidget::itemChanged, this,
			[this](QTableWidgetItem* item) {
				if (!item || !model_ || !gfx_ || !ui.tblCIConnections) return;

				if (item->column() != 3) return;

				if (ui.tblCIConnections->signalsBlocked()) return;

				const int row = item->row();
				if (row < 0) return;

				QTableWidgetItem* itFrom = ui.tblCIConnections->item(row, 0);
				if (!itFrom) return;

				const QString key = itFrom->data(Qt::UserRole).toString();
				const int p = key.indexOf('|');
				if (p <= 0) return;

				const QString from = key.left(p);
				const QString to = key.mid(p + 1);
				const bool closed = (item->checkState() == Qt::Checked);

				bool ok = model_->setEdgeClosed(from, to, closed);
				if (!ok) return;
				{
					QSignalBlocker block(ui.tblCIConnections);
					populateCIConnectionsTable();
				}

				refreshConnectionsTable();

				redrawAllFromModel();

				saveToFiles();
			});
	}
}



void SecondStructuresProjectMoisesCalderon::on_btnCloseSelected_clicked() {
	if (!model_ || !ui.tblCIConnections) return;

	QList<QPair<QString, QString>> keys = selectedEdgesFromCITable();

	QTableWidget* tbl = ui.tblCIConnections;
	for (int r = 0; r < tbl->rowCount(); r++) {
		if (QTableWidgetItem* itClosed = tbl->item(r, 3)) {
			if (itClosed->checkState() == Qt::Checked) {
				if (QTableWidgetItem* itFrom = tbl->item(r, 0)) {
					const QString key = itFrom->data(Qt::UserRole).toString();
					const int p = key.indexOf('|');
					if (p > 0) keys.append(qMakePair(key.left(p), key.mid(p + 1)));
				}
			}
		}
	}

	if (keys.isEmpty()) {
		QMessageBox::information(this, "Info", "Selecciona rutas o marca el check.");
		return;
	}

	int ok = 0;
	for (const auto& k : keys)
		if (model_->setEdgeClosed(k.first, k.second, true)) ok++;

	if (ok) {
		populateCIConnectionsTable();
		refreshConnectionsTable();
		if (gfx_) gfx_->refreshAllFromModel(model_);
		saveToFiles();
	}
}


void SecondStructuresProjectMoisesCalderon::on_btnOpenSelected_clicked() {
	if (!model_ || !ui.tblCIConnections) return;

	QList<QPair<QString, QString>> keys = selectedEdgesFromCITable();

	QTableWidget* tbl = ui.tblCIConnections;
	for (int r = 0; r < tbl->rowCount(); r++) {
		if (QTableWidgetItem* itClosed = tbl->item(r, 3)) {
			if (itClosed->checkState() == Qt::Unchecked) {
				if (QTableWidgetItem* itFrom = tbl->item(r, 0)) {
					const QString key = itFrom->data(Qt::UserRole).toString();
					const int p = key.indexOf('|');
					if (p > 0) keys.append(qMakePair(key.left(p), key.mid(p + 1)));
				}
			}
		}
	}

	if (keys.isEmpty()) {
		QMessageBox::information(this, "Info", "Selecciona rutas o marca/desmarca el check.");
		return;
	}

	int ok = 0;
	for (const auto& k : keys)
		if (model_->setEdgeClosed(k.first, k.second, false)) ok++;

	if (ok) {
		populateCIConnectionsTable();
		refreshConnectionsTable();
		if (gfx_) gfx_->refreshAllFromModel(model_);
		saveToFiles();
	}
}

void SecondStructuresProjectMoisesCalderon::on_btnApplyIncident_clicked() {
	if (!model_) return;
	const auto keys = selectedEdgesFromCITable();
	if (keys.isEmpty()) { 
		QMessageBox::information(this, "Info", "Selecciona rutas en la tabla."); 
		return; 
	}

	const QString mode = ui.cbIncidentMode ? ui.cbIncidentMode->currentText() : "+Minutes";
	const double val = ui.sbIncidentValue ? ui.sbIncidentValue->value() : 0.0;

	int ok = 0;
	for (const auto& k : keys) {
		const int base = model_->effectiveMinutes(k.first, k.second);
		if (base < 0) {
			continue;
		}

		int extra = 0;
		if (mode == "+Minutes") extra = static_cast<int>(val + 0.5);
		else if (mode == "+Percent") extra = static_cast<int>(base * (val / 100.0) + 0.5);
		else  extra = static_cast<int>(base * (val - 1.0) + 0.5);

		if (extra < 0) extra = 0;
		if (model_->setEdgeIncidentExtra(k.first, k.second, extra)) ok++;
	}
	if (ok) {
		populateCIConnectionsTable();
		refreshConnectionsTable();
		if (gfx_) gfx_->refreshAllFromModel(model_);
		saveToFiles();
	}
}

void SecondStructuresProjectMoisesCalderon::on_btnClearIncident_clicked() {
	if (!model_) return;
	const auto keys = selectedEdgesFromCITable();
	if (keys.isEmpty()) { QMessageBox::information(this, "Info", "Selecciona rutas en la tabla."); return; }

	int ok = 0;
	for (const auto& k : keys)
		if (model_->setEdgeIncidentExtra(k.first, k.second, 0)) ok++;

	if (ok) {
		populateCIConnectionsTable();
		refreshConnectionsTable();
		if (gfx_) gfx_->refreshAllFromModel(model_);
		saveToFiles();
	}
}

void SecondStructuresProjectMoisesCalderon::onCleanClicked() {
	if (gfx_) gfx_->clearHighlights();
	if (ui.txtAlgorithmOutput) ui.txtAlgorithmOutput->clear();

	loadFromFiles();
	redrawAllFromModel();
	refreshStationsTable();
	refreshConnectionsTable();
	syncAlgorithmCombos();
	populateCIConnectionsTable();
}