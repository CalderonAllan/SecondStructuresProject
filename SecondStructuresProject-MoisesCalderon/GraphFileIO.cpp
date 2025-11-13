#include "GraphFileIO.h"
#include "GraphModel.h"
#include "Station.h"
#include "Connection.h"

#include <QFile>
#include <QTextStream>
#include <QStringList>
#include <QPointF>

QString GraphFileIO::cleaned(const QString& s) {
	return s.trimmed();
}

bool GraphFileIO::parseBoolLoose(const QString& s, bool* ok) {
	const QString t = cleaned(s).toLower();
	if (t == "1" || t == "true" || t == "yes" || t == "si") {
		if (ok) {
			*ok = true;
			return true;
		}
	}
	if (t == "0" || t == "false" || t == "no") {
		if (ok) {
			*ok = true;
			return false;
		}
	}
	if (ok) {
		*ok = false;
	}
	return false;
}

bool GraphFileIO::isSkippableLine(const QString& line) {
	QString t = line.trimmed();
	return (t.isEmpty() || t.startsWith('#'));
}

static bool ensureFileExists(const QString& path) {
	QFile f(path);
	if (!f.exists()) {
		if (f.open(QIODevice::WriteOnly | QIODevice::Text)) {
			f.write("# Auto-created file\n");
			f.close();
			return true;
		}
		return false;
	}
	return true;
}

bool GraphFileIO::loadStations(const QString& path, GraphModel* model, QString* errorMessage) {
	if (!model) {
		if (errorMessage) {
			*errorMessage = "Model is null.";
		}
		return false;
	}

	ensureFileExists(path);
	QFile f(path);
	if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
		if (errorMessage) {
			*errorMessage = "Cannot open file: " + path;
		}
		return false;
	}

	QTextStream in(&f);
	int inserted = 0;
	while (!in.atEnd()) {
		QString line = in.readLine();
		if (isSkippableLine(line)) {
			continue;
		}

		QStringList parts = line.split('|');
		if (parts.size() != 4) {
			continue;
		}

		QString id = cleaned(parts[0]);
		QString name = cleaned(parts[1]);
		bool okX = false, okY = false;
		double x = cleaned(parts[2]).toDouble(&okX);
		double y = cleaned(parts[3]).toDouble(&okY);
		if (!okX || !okY || id.isEmpty() || name.isEmpty()) {
			continue;
		}

		if (!model->existsStation(id)) {
			if (model->addStation(Station(id, name, QPointF(x, y)))) {
				inserted++;
			}
		}
	}
	return true;
}

bool GraphFileIO::loadRoutes(const QString& path, GraphModel* model, QString* errorMessage) {
	if (!model) {
		if (errorMessage) {
			*errorMessage = "Model is null.";
		}
		return false;
	}

	ensureFileExists(path);
	QFile f(path);
	if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
		if (errorMessage) {
			*errorMessage = "Cannot open file: " + path;
		}
		return false;
	}

	QTextStream in(&f);
	int inserted = 0;
	while (!in.atEnd()) {
		QString line = in.readLine();
		if (isSkippableLine(line)) {
			continue;
		}

		QStringList parts = line.split('|');
		if (parts.size() < 3) {
			continue;
		}

		QString o = cleaned(parts[0]);
		QString d = cleaned(parts[1]);
		bool okM = false;
		int minutes = cleaned(parts[2]).toInt(&okM);
		bool closed = false, okB = true;
		int extra = 0;
		if (parts.size() >= 4) {
			closed = parseBoolLoose(parts[3], &okB);
		}
		if (parts.size() >= 5) {
			extra = cleaned(parts[4]).toInt();
		}

		if (!okM || minutes <= 0 || o.isEmpty() || d.isEmpty()) {
			continue;
		}
		if (!model->existsStation(o) || !model->existsStation(d)) {
			continue;
		}

		Connection c(o, d, minutes);
		c.setClosed(okB ? closed : false);
		c.setIncidentExtra(extra < 0 ? 0 : extra);
		if (model->addConnection(c)) {
			inserted++;
		}
	}
	return true;
}

bool GraphFileIO::saveStations(const QString& path, const GraphModel* model, QString* errorMessage) {
	if (!model) {
		if (errorMessage) {
			*errorMessage = "Model is null.";
		}
		return false;
	}

	ensureFileExists(path);
	QFile f(path);
	if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
		if (errorMessage) {
			*errorMessage = "Cannot write file: " + path;
		}
		return false;
	}

	QTextStream out(&f);
	out << "# id|name|x|y\n";
	const auto& all = model->stations();
	for (const QString& key : all.keys()) {
		const Station* s = model->getStation(key);
		if (s)
			out << s->id() << "|" << s->name() << "|"
			<< s->pos().x() << "|" << s->pos().y() << "\n";
	}
	return true;
}

bool GraphFileIO::saveRoutes(const QString& path, const GraphModel* model, QString* errorMessage) {
	if (!model) {
		if (errorMessage) {
			*errorMessage = "Model is null.";
		}
		return false;
	}

	QFile f(path);
	if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
		if (errorMessage) {
			*errorMessage = "Cannot write file: " + path;
		}
		return false;
	}

	QTextStream out(&f);
	out << "# originId|destId|minutes|closed|incidentExtra\n";
	const QList<Connection>& list = model->connections();
	for (const Connection& c : list) {
		out << c.originId() << "|" << c.destId() << "|" << c.minutes() << "|"
			<< (c.isClosed() ? "1" : "0") << "|" << c.incidentExtra() << "\n";
	}
	return true;
}

bool GraphFileIO::exportReport(const QString& path, const GraphModel* model, QString* errorMessage) {
	if (!model) {
		if (errorMessage) {
			*errorMessage = "Model is null.";
		}
		return false;
	}

	ensureFileExists(path);
	QFile f(path);
	if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
		if (errorMessage) {
			*errorMessage = "Cannot write file: " + path;
		}
		return false;
	}

	QTextStream out(&f);
	const auto& st = model->stations();
	const auto& rs = model->connections();

	out << "===== NETWORK REPORT =====\n";
	out << "Stations: " << st.size() << "\n";
	out << "Routes: " << rs.size() << "\n\n";

	out << "[Stations]\n";
	for (const QString& key : st.keys()) {
		const Station* s = model->getStation(key);
		if (s)
			out << "- " << s->id() << " | " << s->name()
			<< " @ (" << s->pos().x() << ", " << s->pos().y() << ")\n";
	}

	out << "\n[Routes]\n";
	for (const Connection& c : rs) {
		int base = c.minutes();
		int extra = qMax(0, c.incidentExtra());
		int eff = base + extra;
		out << "- " << c.originId() << " -> " << c.destId()
			<< " | base=" << base
			<< " | incidentExtra=" << extra
			<< " | effective=" << eff
			<< " | closed=" << (c.isClosed() ? "yes" : "no") << "\n";
	}
	return true;
}
