#pragma once
#include <QString>

class Connection {
private:
    QString originId_;
    QString destId_;
    int minutes_;
    bool closed_;
    int  incidentExtra_;

public:
    Connection() : minutes_(0), closed_(false), incidentExtra_(0) {}
    Connection(const QString& originId, const QString& destId, int minutes)
        : originId_(originId), destId_(destId), minutes_(minutes),
        closed_(false), incidentExtra_(0) {
    }

    const QString& originId() const { 
        return originId_; 
    }
    const QString& destId() const {
        return destId_; 
    }
    int minutes() const { 
        return minutes_; 
    }
    void setMinutes(int m) {
        minutes_ = m;
    }

    bool isClosed() const { 
        return closed_; 
    }
    void setClosed(bool v) {
        closed_ = v; 
    }

    int incidentExtra() const {
        return incidentExtra_; 
    }
    void setIncidentExtra(int extra) { 
        incidentExtra_ = (extra < 0 ? 0 : extra);
    }

    int effectiveMinutes() const { 
        return minutes_ + incidentExtra_; 
    }
};
