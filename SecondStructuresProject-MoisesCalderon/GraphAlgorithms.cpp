#include "GraphAlgorithms.h"
#include "GraphModel.h"
#include "Connection.h"
#include "Station.h"

#include <QQueue>
#include <QStack>
#include <QHash>
#include <QSet>
#include <QVector>
#include <QtGlobal>
#include <algorithm>
#include <queue>
#include <limits>

QMap<QString, QList<QPair<QString, int>>> GraphAlgorithms::buildAdj(
    const GraphModel* g,
    bool undirected,
    bool skipClosed,
    bool useIncidents) {

    QMap<QString, QList<QPair<QString, int>>> adj;
    const QMap<QString, Station>& st = g->stations();

    QMap<QString, Station>::const_iterator it = st.constBegin();
    while (it != st.constEnd()) {
        adj.insert(it.key(), QList<QPair<QString, int>>());
        it++;
    }

    const QList<Connection>& edges = g->connections();
    for (int i = 0; i < edges.size(); i++) {
        const Connection& c = edges[i];

        if (skipClosed && c.isClosed()) continue;

        int w = c.minutes();
        if (useIncidents) w += qMax(0, c.incidentExtra());
        if (w <= 0) continue;

        adj[c.originId()].append(qMakePair(c.destId(), w));
        if (undirected) {
            adj[c.destId()].append(qMakePair(c.originId(), w));
        }
    }
    return adj;
}

QList<GraphAlgorithms::Edge> GraphAlgorithms::buildUndirectedEdgeList(const GraphModel* g) {
    QHash<QString, Edge> uniq;
    const QList<Connection>& edges = g->connections();

    for (int i = 0; i < edges.size(); i++) {
        const Connection& c = edges[i];
        if (c.originId() == c.destId()) continue;
        if (c.isClosed()) continue;

        int w = c.minutes() + qMax(0, c.incidentExtra());
        if (w <= 0) continue;

        QString a = c.originId();
        QString b = c.destId();
        QString u = (a < b) ? a : b;
        QString v = (a < b) ? b : a;
        QString key = u + "|" + v;

        QHash<QString, Edge>::iterator found = uniq.find(key);
        if (found == uniq.end()) {
            Edge e; e.u = u; e.v = v; e.w = w;
            uniq.insert(key, e);
        }
        else {
            if (w < found->w) {
                found->w = w;
            }
        }
    }
    return uniq.values();
}

QList<QString> GraphAlgorithms::bfsOrder(const GraphModel* g, const QString& source) {
    QList<QString> order;
    if (source.isEmpty()) return order;

    QMap<QString, QList<QPair<QString, int>>> adj =
        buildAdj(g, false, true, false);
    if (!adj.contains(source)) return order;

    QSet<QString> visited;
    QQueue<QString> q;
    visited.insert(source);
    q.enqueue(source);

    while (!q.isEmpty()) {
        QString u = q.dequeue();
        order.append(u);

        const QList<QPair<QString, int>>& neigh = adj[u];
        for (int i = 0; i < neigh.size(); i++) {
            const QString& v = neigh[i].first;
            if (!visited.contains(v)) {
                visited.insert(v);
                q.enqueue(v);
            }
        }
    }
    return order;
}

QList<QString> GraphAlgorithms::dfsOrder(const GraphModel* g, const QString& source) {
    QList<QString> order;
    if (source.isEmpty()) return order;

    QMap<QString, QList<QPair<QString, int>>> adj =
        buildAdj(g, false, true, false);
    if (!adj.contains(source)) return order;

    QSet<QString> visited;
    QStack<QString> st;
    st.push(source);

    while (!st.isEmpty()) {
        QString u = st.pop();
        if (visited.contains(u)) continue;
        visited.insert(u);
        order.append(u);

        const QList<QPair<QString, int>>& neigh = adj[u];
        for (int i = neigh.size() - 1; i >= 0; --i) {
            const QString& v = neigh[i].first;
            if (!visited.contains(v)) st.push(v);
        }
    }
    return order;
}

GraphAlgorithms::PathResult GraphAlgorithms::bfsShortestPath(const GraphModel* g, const QString& source, const QString& target) {
    PathResult r;
    if (source.isEmpty() || target.isEmpty()) return r;

    QMap<QString, QList<QPair<QString, int>>> adj =
        buildAdj(g, false, true, false);
    if (!adj.contains(source) || !adj.contains(target)) return r;

    QSet<QString> visited;
    QQueue<QString> q;
    QMap<QString, QString> parent;

    visited.insert(source);
    q.enqueue(source);

    bool found = false;
    while (!q.isEmpty()) {
        QString u = q.dequeue();
        if (u == target) { found = true; break; }

        const QList<QPair<QString, int>>& neigh = adj[u];
        for (int i = 0; i < neigh.size(); i++) {
            const QString& v = neigh[i].first;
            if (!visited.contains(v)) {
                visited.insert(v);
                parent[v] = u;
                q.enqueue(v);
            }
        }
    }

    if (!found) return r;

    QList<QString> path;
    QString cur = target;
    while (true) {
        path.prepend(cur);
        if (cur == source) break;
        cur = parent[cur];
    }
    r.path = path;
    r.cost = path.size() - 1;
    r.reachable = true;
    return r;
}

GraphAlgorithms::PathResult GraphAlgorithms::dijkstra(const GraphModel* g, const QString& source, const QString& target) {
    PathResult r;
    if (source.isEmpty() || target.isEmpty()) return r;

    QMap<QString, QList<QPair<QString, int>>> adj =
        buildAdj(g, false, true, true);
    if (!adj.contains(source) || !adj.contains(target)) return r;

    const int INF = numeric_limits<int>::max() / 4;
    QMap<QString, int> dist;
    QMap<QString, QString> parent;

    QMap<QString, QList<QPair<QString, int>>>::const_iterator it = adj.constBegin();
    while (it != adj.constEnd()) {
        dist[it.key()] = INF;
        it++;
    }
    dist[source] = 0;

    typedef QPair<int, QString> Item;
    struct Cmp {
        bool operator()(const Item& a, const Item& b) const { return a.first > b.first; }
    };
    priority_queue<Item, vector<Item>, Cmp> pq;
    pq.push(Item(0, source));

    while (!pq.empty()) {
        Item top = pq.top(); pq.pop();
        int du = top.first;
        QString u = top.second;

        if (du != dist[u]) continue;
        if (u == target) break;

        const QList<QPair<QString, int>>& neigh = adj[u];
        for (int i = 0; i < neigh.size(); i++) {
            const QString& v = neigh[i].first;
            int w = neigh[i].second;
            if (du + w < dist[v]) {
                dist[v] = du + w;
                parent[v] = u;
                pq.push(Item(dist[v], v));
            }
        }
    }

    if (dist[target] >= INF) return r;

    QList<QString> path;
    QString cur = target;
    while (cur != source) {
        path.prepend(cur);
        cur = parent[cur];
    }
    path.prepend(source);

    r.path = path;
    r.cost = dist[target];
    r.reachable = true;
    return r;
}

GraphAlgorithms::PathResult GraphAlgorithms::floydWarshall(const GraphModel* g, const QString& a, const QString& b) {
    PathResult r;
    if (a.isEmpty() || b.isEmpty()) return r;

    QList<QString> ids = g->stations().keys();
    sort(ids.begin(), ids.end());
    int n = ids.size();
    if (n == 0) return r;

    QMap<QString, int> idx;
    for (int i = 0; i < n; i++) idx[ids[i]] = i;

    const int INF = numeric_limits<int>::max() / 4;
    QVector<QVector<int>> dist(n, QVector<int>(n, INF));
    QVector<QVector<int>> nxt(n, QVector<int>(n, -1));

    for (int i = 0; i < n; i++) { 
        dist[i][i] = 0; 
        nxt[i][i] = i; 
    }

    const QList<Connection>& es = g->connections();
    for (int i = 0; i < es.size(); i++) {
        const Connection& c = es[i];
        if (!idx.contains(c.originId()) || !idx.contains(c.destId())) continue;
        if (c.isClosed()) continue;

        int w = c.minutes() + qMax(0, c.incidentExtra());
        int u = idx[c.originId()], v = idx[c.destId()];
        if (w < dist[u][v]) {
            dist[u][v] = w;
            nxt[u][v] = v;
        }
    }

    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            if (dist[i][k] >= INF) continue;
            for (int j = 0; j < n; j++) {
                if (dist[k][j] >= INF) continue;
                int nd = dist[i][k] + dist[k][j];
                if (nd < dist[i][j]) {
                    dist[i][j] = nd;
                    nxt[i][j] = nxt[i][k];
                }
            }
        }
    }

    if (!idx.contains(a) || !idx.contains(b)) return r;
    int s = idx[a], t = idx[b];
    if (nxt[s][t] == -1) return r;

    QList<QString> path;
    int u = s;
    while (u != t) {
        path.append(ids[u]);
        u = nxt[u][t];
        if (u == -1) break;
    }
    path.append(ids[t]);

    r.path = path;
    r.cost = dist[s][t];
    r.reachable = (dist[s][t] < INF);
    return r;
}

QList<GraphAlgorithms::Edge> GraphAlgorithms::prim(const GraphModel* g, int* outTotalWeight) {
    QList<Edge> mst;
    if (outTotalWeight != NULL) *outTotalWeight = 0;

    QList<QString> ids = g->stations().keys();
    sort(ids.begin(), ids.end());
    int n = ids.size();
    if (n == 0) return mst;

    QMap<QString, int> pos;
    for (int i = 0; i < n; i++) {
        pos[ids[i]] = i;
    }

    QMap<QString, QList<QPair<QString, int>>> adj =
        buildAdj(g, true, true, true);

    QVector<bool> in(n, false);
    QVector<int> bestW(n, numeric_limits<int>::max() / 4);
    QVector<int> parent(n, -1);
    bestW[0] = 0;

    for (int itSel = 0; itSel < n; itSel++) {
        int u = -1;
        int best = numeric_limits<int>::max() / 4;
        for (int i = 0; i < n; i++) {
            if (!in[i] && bestW[i] < best) { best = bestW[i]; u = i; }
        }
        if (u == -1) break;
        in[u] = true;

        if (parent[u] != -1) {
            QString a = ids[parent[u]];
            QString b = ids[u];
            int w = bestW[u];
            Edge e; e.u = a; e.v = b; e.w = w;
            mst.append(e);
            if (outTotalWeight != NULL) *outTotalWeight += w;
        }

        QString uid = ids[u];
        const QList<QPair<QString, int>>& neigh = adj[uid];
        for (int i = 0; i < neigh.size(); i++) {
            const QString& vid = neigh[i].first;
            int w = neigh[i].second;
            int v = pos[vid];
            if (!in[v] && w < bestW[v]) {
                bestW[v] = w;
                parent[v] = u;
            }
        }
    }
    return mst;
}

struct DSU {
    QHash<QString, QString> parent;
    QHash<QString, int> rank;
    void make(const QList<QString>& nodes) {
        for (int i = 0; i < nodes.size(); i++) {
            parent[nodes[i]] = nodes[i];
            rank[nodes[i]] = 0;
        }
    }
    QString find(const QString& x) {
        if (parent[x] == x) return x;
        parent[x] = find(parent[x]);
        return parent[x];
    }
    bool unite(const QString& a, const QString& b) {
        QString ra = find(a), rb = find(b);
        if (ra == rb) return false;
        if (rank[ra] < rank[rb]) { QString tmp = ra; ra = rb; rb = tmp; }
        parent[rb] = ra;
        if (rank[ra] == rank[rb]) rank[ra]++;
        return true;
    }
};

QList<GraphAlgorithms::Edge> GraphAlgorithms::kruskal(const GraphModel* g, int* outTotalWeight) {
    QList<Edge> result;
    if (outTotalWeight != NULL) *outTotalWeight = 0;

    QList<Edge> edges = buildUndirectedEdgeList(g);
    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        if (a.w != b.w) return a.w < b.w;
        if (a.u != b.u) return a.u < b.u;
        return a.v < b.v;
        });

    QList<QString> ids = g->stations().keys();
    DSU dsu;
    dsu.make(ids);

    for (int i = 0; i < edges.size(); i++) {
        const Edge& e = edges[i];
        if (dsu.unite(e.u, e.v)) {
            result.append(e);
            if (outTotalWeight != NULL) *outTotalWeight += e.w;
        }
    }
    return result;
}
