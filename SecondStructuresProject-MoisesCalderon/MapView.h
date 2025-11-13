#pragma once
#include <QGraphicsView>
#include <QMouseEvent>
#include <QWheelEvent>

class MapView : public QGraphicsView {
    Q_OBJECT
public:
    explicit MapView(QWidget* parent = nullptr)
        : QGraphicsView(parent) {
        setRenderHint(QPainter::Antialiasing, true);
        setDragMode(QGraphicsView::ScrollHandDrag);
        setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    }

signals:
    void mapClicked(const QPointF& scenePos);

protected:
    void mousePressEvent(QMouseEvent* e) override {
        if (e->button() == Qt::LeftButton) {
            emit mapClicked(mapToScene(e->pos()));
        }
        QGraphicsView::mousePressEvent(e);
    }

    void wheelEvent(QWheelEvent* e) override {
        const double scaleFactor = 1.15;
        if (e->angleDelta().y() > 0) {
            scale(scaleFactor, scaleFactor);
        }
        else {
            scale(1.0 / scaleFactor, 1.0 / scaleFactor);
        }
    }
};
