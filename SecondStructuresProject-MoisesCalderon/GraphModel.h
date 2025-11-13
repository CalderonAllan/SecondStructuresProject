#pragma once
#include <QMap>
#include <QList>
#include "Station.h"
#include "Connection.h"

class GraphModel {
private:
	QMap<QString, Station> stations_;
	QList<Connection> connections_;

public:
	bool addStation(const Station& s);
	bool existsStation(const QString& id) const;
	const Station* getStation(const QString& id) const;
	const QMap<QString, Station>& stations() const;

	bool addConnection(const Connection& c);
	const QList<Connection>& connections() const;
	bool removeStation(const QString& id);
	bool removeConnection(const QString& originId, const QString& destId);
	QList<Connection> connectionsFor(const QString& stationId) const;
	bool hasConnection(const QString& originId, const QString& destId) const;
	bool setEdgeClosed(const QString& originId, const QString& destId, bool closed);
	bool setEdgeIncidentExtra(const QString& originId, const QString& destId, int extraMinutes);
	int effectiveMinutes(const QString& originId, const QString& destId) const;
};
