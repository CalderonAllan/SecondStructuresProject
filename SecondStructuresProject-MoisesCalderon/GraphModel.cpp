#include "GraphModel.h"

bool GraphModel::addStation(const Station& s) {
    if (s.id().isEmpty() || s.name().isEmpty()) {
        return false;
    }
    if (stations_.contains(s.id())) {
        return false;
    }
    stations_.insert(s.id(), s);
    return true;
}

bool GraphModel::existsStation(const QString& id) const {
    return stations_.contains(id);
}

const Station* GraphModel::getStation(const QString& id) const {
    QMap<QString, Station>::const_iterator it = stations_.constFind(id);
    if (it == stations_.cend()) {
        return NULL;
    }
    return &(*it);
}

const QMap<QString, Station>& GraphModel::stations() const {
    return stations_;
}

bool GraphModel::addConnection(const Connection& c) {
    if (c.originId().isEmpty() || c.destId().isEmpty()) { 
        return false; 
    }
    if (c.originId() == c.destId()) {
        return false;
    }
    if (c.minutes() <= 0) {
        return false;
    }
    if (!stations_.contains(c.originId())) {
        return false;
    }
    if (!stations_.contains(c.destId())) {
        return false;
    }
    connections_.append(c);
    return true;
}

const QList<Connection>& GraphModel::connections() const {
    return connections_;
}

bool GraphModel::removeStation(const QString& id) {
    if (!stations_.contains(id)) {
        return false;
    }
    QList<Connection> filtered;
    for (int i = 0; i < connections_.size(); i++) {
        const Connection& c = connections_[i];
        if (c.originId() != id && c.destId() != id) {
            filtered.append(c);
        }
    }
    connections_ = filtered;
    stations_.remove(id);
    return true;
}

bool GraphModel::removeConnection(const QString& originId, const QString& destId) {
    bool removed = false;
    QList<Connection> out;
    for (int i = 0; i < connections_.size(); i++) {
        const Connection& c = connections_[i];
        if (!removed && c.originId() == originId && c.destId() == destId) {
            removed = true;
        }
        else {
            out.append(c);
        }
    }
    connections_ = out;
    return removed;
}

QList<Connection> GraphModel::connectionsFor(const QString& stationId) const {
    QList<Connection> result;
    for (int i = 0; i < connections_.size(); i++) {
        const Connection& c = connections_[i];
        if (c.originId() == stationId || c.destId() == stationId) {
            result.append(c);
        }
    }
    return result;
}

bool GraphModel::hasConnection(const QString& originId, const QString& destId) const {
    for (int i = 0; i < connections_.size(); i++) {
        const Connection& c = connections_[i];
        if (c.originId() == originId && c.destId() == destId) return true;
    }
    return false;
}

bool GraphModel::setEdgeClosed(const QString& originId, const QString& destId, bool closed) {
    for (int i = 0; i < connections_.size(); i++) {
        Connection& c = connections_[i];
        if (c.originId() == originId && c.destId() == destId) {
            c.setClosed(closed);
            return true;
        }
    }
    return false;
}

bool GraphModel::setEdgeIncidentExtra(const QString& originId, const QString& destId, int extraMinutes) {
    if (extraMinutes < 0) extraMinutes = 0;
    for (int i = 0; i < connections_.size(); i++) {
        Connection& c = connections_[i];
        if (c.originId() == originId && c.destId() == destId) {
            c.setIncidentExtra(extraMinutes);
            return true;
        }
    }
    return false;
}

int GraphModel::effectiveMinutes(const QString& originId, const QString& destId) const {
    for (int i = 0; i < connections_.size(); i++) {
        const Connection& c = connections_[i];
        if (c.originId() == originId && c.destId() == destId) {
            return c.effectiveMinutes();
        }
    }
    return -1;
}


