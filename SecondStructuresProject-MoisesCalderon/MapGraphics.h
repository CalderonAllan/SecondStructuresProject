#pragma once
#include <QGraphicsScene>
#include <QMap>
#include <QList>
#include <QGraphicsEllipseItem>
#include <QGraphicsPathItem>
#include <QGraphicsTextItem>
#include <QColor>
#include "Station.h"
#include "Connection.h"

class GraphModel;

class MapGraphics {
private:
	struct StationGfx {
		QGraphicsEllipseItem* node;
		QGraphicsTextItem* label;
	};
	struct EdgeGfx {
		QGraphicsPathItem* path;
		QGraphicsTextItem* tag;
	};

	QGraphicsScene* scene_;
	QMap<QString, StationGfx> nodes_;
	QList<EdgeGfx> edges_;
	QMap<QString, EdgeGfx> edgesByKey_;
	qreal nodeRadius() const;
	QPen nodePen() const;
	QBrush nodeBrush() const;
	QPen edgePen() const;

public:
	explicit MapGraphics(QGraphicsScene* scene);
	bool drawStation(const Station& s);
	bool drawConnection(const Connection& c, const Station& a, const Station& b);
	void clearHighlights();
	bool highlightStation(const QString& id, const QColor& color);
	bool highlightConnection(const QString& originId, const QString& destId, const QColor& color);
	bool removeStationGfx(const QString& id);
	bool removeConnectionGfx(const QString& originId, const QString& destId);
	bool setConnectionStyle(const QString& u, const QString& v,
		const QColor& penColor, const QString& label, const QColor& textColor);
	void refreshAllFromModel(const GraphModel* model);
};
