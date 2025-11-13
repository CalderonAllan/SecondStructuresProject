#pragma once
#include <QString>

class GraphModel;


class GraphFileIO {

private:
	static QString cleaned(const QString& s);
	static bool parseBoolLoose(const QString& s, bool* ok);
	static bool isSkippableLine(const QString& line);

public:
	static bool loadStations(const QString& path, GraphModel* model, QString* errorMessage);
	static bool loadRoutes(const QString& path, GraphModel* model, QString* errorMessage);
	static bool saveStations(const QString& path, const GraphModel* model, QString* errorMessage);
	static bool saveRoutes(const QString& path, const GraphModel* model, QString* errorMessage);
	static bool exportReport(const QString& path, const GraphModel* model, QString* errorMessage);
};
