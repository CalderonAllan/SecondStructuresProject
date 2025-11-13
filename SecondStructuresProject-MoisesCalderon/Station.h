#pragma once
#include <QString>
#include <QPointF>

class Station {
private:
    QString id_;
    QString name_;
    QPointF pos_;

public:
    Station() {}
    Station(const QString& id, const QString& name, const QPointF& pos)
        : id_(id), name_(name), pos_(pos) {
    }

    const QString& id() const { return id_; }
    const QString& name() const { return name_; }
    const QPointF& pos() const { return pos_; }

    void setName(const QString& n) { name_ = n; }
    void setPos(const QPointF& p) { pos_ = p; }
};
