#include "MapGraphics.h"
#include <QPainterPath>
#include <QPen>
#include <QBrush>
#include <QColor>
#include "GraphModel.h"

static QString edgeKey(const QString& a, const QString& b) {
    return a + "|" + b;
}

static const qreal Z_EDGE_BASE = 5.0;
static const qreal Z_EDGE_TAG_BASE = 6.0;
static const qreal Z_NODE_BASE = 10.0;
static const qreal Z_NODE_LABEL_BASE = 11.0;
static const qreal Z_HIGHLIGHT_BOOST = 100.0;

MapGraphics::MapGraphics(QGraphicsScene* scene)
    : scene_(scene) {
}

qreal MapGraphics::nodeRadius() const { return 16.0; }

QPen MapGraphics::nodePen() const {
    QColor edge(33, 37, 41);
    return QPen(edge, 2.0);
}

QBrush MapGraphics::nodeBrush() const {
    QColor fill(230, 57, 70);
    return QBrush(fill);
}

QPen MapGraphics::edgePen() const {
    QColor c(100, 181, 246);
    QPen p(c);
    p.setWidthF(6.0);
    p.setCosmetic(true);
    return p;
}


bool MapGraphics::drawStation(const Station& s) {
    if (scene_ == NULL) {
        return false;
    }
    if (nodes_.contains(s.id())) {
        return false;
    }

    qreal r = nodeRadius();
    QGraphicsEllipseItem* circle = scene_->addEllipse(
        s.pos().x() - r, s.pos().y() - r,
        2.0 * r, 2.0 * r,
        nodePen(), nodeBrush()
    );
    circle->setZValue(Z_NODE_BASE);

    QGraphicsTextItem* label = scene_->addText(s.name());
    QRectF rect = label->boundingRect();
    label->setPos(s.pos().x() - rect.width() / 2.0,
        s.pos().y() - r - rect.height() - 2.0);
    label->setZValue(Z_NODE_LABEL_BASE);

    StationGfx gfx;
    gfx.node = circle;
    gfx.label = label;
    nodes_.insert(s.id(), gfx);
    return true;
}


bool MapGraphics::drawConnection(const Connection& c, const Station& a, const Station& b) {
    if (scene_ == NULL) return false;

    QPainterPath path;
    path.moveTo(a.pos());
    QPointF mid((a.pos().x() + b.pos().x()) / 2.0,
        (a.pos().y() + b.pos().y()) / 2.0 - 30.0);
    path.quadTo(mid, b.pos());

    QGraphicsPathItem* line = scene_->addPath(path, edgePen());
    line->setZValue(Z_EDGE_BASE);

    QGraphicsTextItem* tag = scene_->addText(QString::number(c.minutes()) + " min");
    tag->setDefaultTextColor(QColor(25, 25, 112));
    QRectF rect = tag->boundingRect();
    QPointF at = path.pointAtPercent(0.5);
    tag->setPos(at.x() - rect.width() / 2.0, at.y() - rect.height() / 2.0);
    tag->setZValue(Z_EDGE_TAG_BASE);

    EdgeGfx e;
    e.path = line;
    e.tag = tag;
    edges_.append(e);
    edgesByKey_.insert(edgeKey(c.originId(), c.destId()), e);
    return true;
}

void MapGraphics::clearHighlights() {
    QMap<QString, StationGfx>::const_iterator it = nodes_.constBegin();
    while (it != nodes_.constEnd()) {
        const StationGfx& g = it.value();
        if (g.node != NULL) {
            g.node->setPen(nodePen());
            g.node->setBrush(nodeBrush());
            g.node->setZValue(Z_NODE_BASE);
        }
        if (g.label != NULL) {
            g.label->setZValue(Z_NODE_LABEL_BASE);
        }
        ++it;
    }

    QMap<QString, EdgeGfx>::const_iterator eit = edgesByKey_.constBegin();
    while (eit != edgesByKey_.constEnd()) {
        const EdgeGfx& e = eit.value();
        if (e.path != NULL) {
            e.path->setPen(edgePen());
            e.path->setZValue(Z_EDGE_BASE);
        }
        if (e.tag != NULL) {
            e.tag->setZValue(Z_EDGE_TAG_BASE);
        }
        ++eit;
    }
}


bool MapGraphics::highlightStation(const QString& id, const QColor& color) {
    if (!nodes_.contains(id)) return false;
    StationGfx g = nodes_.value(id);

    if (g.node != NULL) {
        QPen p = nodePen();
        p.setColor(color.darker(150));
        g.node->setPen(p);

        QBrush b = nodeBrush();
        b.setColor(color);
        g.node->setBrush(b);

        g.node->setZValue(Z_NODE_BASE + Z_HIGHLIGHT_BOOST);
    }

    if (g.label != NULL) {
        g.label->setZValue(Z_NODE_LABEL_BASE + Z_HIGHLIGHT_BOOST);
    }

    return true;
}


bool MapGraphics::highlightConnection(const QString& originId, const QString& destId, const QColor& color) {
    QString k = edgeKey(originId, destId);
    if (!edgesByKey_.contains(k)) {
        return false;
    }
    EdgeGfx e = edgesByKey_.value(k);
    if (e.path != NULL) {
        QPen p = edgePen();
        p.setColor(color);
        p.setWidthF(6.0);  // un poco más grueso al resaltar
        e.path->setPen(p);

        //  traer la línea al frente
        e.path->setZValue(Z_EDGE_BASE + Z_HIGHLIGHT_BOOST);
    }
    if (e.tag != NULL) {
        e.tag->setZValue(Z_EDGE_TAG_BASE + Z_HIGHLIGHT_BOOST);
    }
    return true;
}


bool MapGraphics::removeStationGfx(const QString& id) {
    if (!nodes_.contains(id)) {
        return false;
    }
    StationGfx g = nodes_.take(id);
    if (g.node != NULL) { 
        scene_->removeItem(g.node); 
        delete g.node; 
    }
    if (g.label != NULL) { 
        scene_->removeItem(g.label); 
        delete g.label; 
    }
    return true;
}

bool MapGraphics::removeConnectionGfx(const QString& originId, const QString& destId) {
    QString k = edgeKey(originId, destId);
    if (!edgesByKey_.contains(k)) {
        return false;
    }
    EdgeGfx e = edgesByKey_.take(k);
    if (e.path != NULL) { 
        scene_->removeItem(e.path); 
        delete e.path; 
    }
    if (e.tag != NULL) { 
        scene_->removeItem(e.tag);  
        delete e.tag; 
    }
    QList<EdgeGfx> tmp;
    for (int i = 0; i < edges_.size(); i++) {
        if (edges_[i].path == e.path && edges_[i].tag == e.tag) {
            continue;
        }
        tmp.append(edges_[i]);
    }
    edges_ = tmp;
    return true;
}

// MapGraphics.cpp
bool MapGraphics::setConnectionStyle(const QString& u, const QString& v,
    const QColor& penColor,
    const QString& label,
    const QColor& textColor)
{
    const QString k = edgeKey(u, v);
    if (!edgesByKey_.contains(k)) {
        return false;
    }

    EdgeGfx& e = edgesByKey_[k];
    qreal zEdge = 5.0;
    if (label.contains("CLOSED", Qt::CaseInsensitive)) {
        zEdge = 60.0;
    }
    else if (label.contains('+')) {
        zEdge = 50.0;
    }

    if (e.path) {
        QPen p = edgePen();
        p.setColor(penColor);
        p.setWidthF(6.0);
        e.path->setPen(p);
        e.path->setZValue(zEdge);   //  traer al frente según estado
        e.path->update();
    }
    if (e.tag) {
        e.tag->setPlainText(label);
        e.tag->setDefaultTextColor(textColor);
        e.tag->setZValue(zEdge + 1.0);  // etiqueta por encima de la línea
        e.tag->update();
    }
    return true;
}

void MapGraphics::refreshAllFromModel(const GraphModel* model) {
    if (!model) {
        return;
    }

    const QList<Connection>& es = model->connections();
    for (int i = 0; i < es.size(); i++) {
        const Connection& c = es[i];
        const int base = c.minutes();
        const int extra = c.incidentExtra();
        const bool closed = c.isClosed();

        QColor penC = edgePen().color();
        QColor txtC(25, 25, 112);
        QString label = QString("%1 min").arg(base);

        if (closed) {
            penC = QColor(200, 0, 0);
            txtC = QColor(200, 0, 0);
            label = QString("%1 min (CLOSED)").arg(base);
        }
        else if (extra > 0) {
            const int eff = base + extra;
            penC = QColor(255, 140, 0);
            txtC = QColor(255, 140, 0);
            label = QString("%1 + %2 = %3 min").arg(base).arg(extra).arg(eff);
        }
        setConnectionStyle(c.originId(), c.destId(), penC, label, txtC);
    }
}



