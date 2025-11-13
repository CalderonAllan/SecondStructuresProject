#pragma once
#include <QMap>
#include <QList>
#include <QSet>
#include <QString>
#include <QPair>
#include <QVector>
#include <limits>

using namespace std;

class GraphModel;

class GraphAlgorithms {
public:
    struct Edge {
        QString u;
        QString v;
        int w;
    };

    struct PathResult {
        QList<QString> path;
        int cost;
        bool reachable;
        PathResult() : cost(std::numeric_limits<int>::max()), reachable(false) {}
    };

    static QList<QString> bfsOrder(const GraphModel* g, const QString& source);
    static QList<QString> dfsOrder(const GraphModel* g, const QString& source);
    static PathResult bfsShortestPath(const GraphModel* g, const QString& source, const QString& target);
    static PathResult dijkstra(const GraphModel* g, const QString& source, const QString& target);
    static PathResult floydWarshall(const GraphModel* g, const QString& a, const QString& b);
    static QList<Edge> prim(const GraphModel* g, int* outTotalWeight);
    static QList<Edge> kruskal(const GraphModel* g, int* outTotalWeight);

private:
    static QMap<QString, QList<QPair<QString, int>>> buildAdj(
        const GraphModel* g,
        bool undirected,
        bool skipClosed, 
        bool useIncidents
    );
    static QList<Edge> buildUndirectedEdgeList(const GraphModel* g);
};
